// Neon Trainer (NeonHook): a Native Trainer style menu for GTA VI story mode, as a ViceHook plugin.
//
// Two script fibers: scriptMain draws the menu and keeps the toggles applied every frame, actionMain runs the menu's
// actions, which may wait (a spawn takes a few frames, a teleport some seconds). Both run on the game's script thread,
// one at a time, so they share state without locks.
#include "natives.h"  // includes main.h, types.h and nativecaller.h

#include "landmarks.h"
#include "spawnlist.h"
#include "weaponlist.h"

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <functional>
#include <limits>
#include <string>
#include <vector>

namespace {

// ---- Helpers --------------------------------------------------------------
Vector3 vec(float x, float y, float z) {
    Vector3 v;
    v.x = x, v.y = y, v.z = z;
    return v;
}

void notifyf(const char* fmt, ...) {
    char text[256];
    va_list a;
    va_start(a, fmt);
    vsnprintf(text, sizeof(text), fmt, a);
    va_end(a);
    showNotification(text);
}

uint32_t hashOf(const char* s) {  // joaat of the lowercase name
    uint32_t h = 0;
    for (; *s; s++) {
        h += static_cast<uint8_t>(*s >= 'A' && *s <= 'Z' ? *s + 32 : *s);
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    return h + (h << 15);
}

Ped me() { return PLAYER::PLAYER_PED_ID(); }
Vehicle myVehicle() { return PED::GET_VEHICLE_PED_IS_USING(me(), FALSE); }
Entity mover() {  // what moves when the player moves
    Vehicle v = myVehicle();
    return v.valid() ? v : me();
}

// ---- State ----------------------------------------------------------------
struct {
    bool god, neverWanted, noRagdoll, invisible, stamina, fastRun, superJump;
    bool infAmmo;
    bool vehGod, boostKeys;
    bool enterSpawned = true;
    int savedMaxWanted;
} S;

// ---- Player ---------------------------------------------------------------
void heal() {
    Ped p = me();
    ENTITY::SET_ENTITY_HEALTH(p, ENTITY::GET_ENTITY_MAX_HEALTH(p, FALSE), Entity{}, FALSE, FALSE);
    for (int i = 0; i < 6; i++) {
        const float max = PED::VI_GET_PED_VITAL_MAX(p, i);
        if (max > 0) PED::VI_SET_PED_VITAL(p, max, i);
    }
    notifyf("Healed");
}

void setGod(Ped p, bool on) {
    ENTITY::SET_ENTITY_INVINCIBLE(p, on);
    ENTITY::SET_ENTITY_CAN_BE_DAMAGED(p, !on);
}

constexpr int kMaxStars = 6;  // the game's own maximum

void setNeverWanted(bool on) {
    if (on) {
        S.savedMaxWanted = PLAYER::GET_MAX_WANTED_LEVEL();
        PLAYER::CLEAR_PLAYER_WANTED_LEVEL(me());
        PLAYER::SET_MAX_WANTED_LEVEL(0);
    } else {
        PLAYER::_SET_DISABLE_PLAYER_WANTED_LEVEL(me(), FALSE);
        PLAYER::SET_MAX_WANTED_LEVEL(S.savedMaxWanted > 0 ? S.savedMaxWanted : kMaxStars);
    }
}

// The raise native ignores the level it is asked for: in ViceHook's game runs every request gave the maximum in force
// (docs/compat/larp-20261221-b38-heat.txt there). So the maximum is LEVEL during the raise, and the result is read back.
void setWanted(int level) {
    if (level > 0 && S.neverWanted) return notifyf("Turn off Never wanted first");
    PLAYER::CLEAR_PLAYER_WANTED_LEVEL(me());
    if (level == 0) return notifyf("Wanted level cleared");
    WAIT(500);
    const int before = PLAYER::GET_MAX_WANTED_LEVEL();
    PLAYER::SET_MAX_WANTED_LEVEL(level);
    PLAYER::VI_RAISE_PLAYER_WANTED_LEVEL(me(), level);
    int now = 0;
    for (int i = 0; i < 30 && now < level; i++) WAIT(100), now = PLAYER::GET_PLAYER_WANTED_LEVEL(me());
    if (!S.neverWanted) PLAYER::SET_MAX_WANTED_LEVEL(before > 0 ? before : kMaxStars);
    if (now == level) notifyf("Wanted level: %d", now);
    else if (now == 0) notifyf("No stars: the game allows no police here or now");
    else notifyf("Asked for %d stars, the game gave %d", level, now);
}

// The wallet stops at $20,000 and the game drops the rest of a pay-in, so the rest goes to the bank as the game's own
// deposit. The bank has a limit too, $15,000 at first, and the game keeps what is over it as pending until there is room.
// ViceHook can't read the pending money, so whatever the bank took but doesn't show yet is reported as sent, and never
// paid a second time elsewhere. The stash is only for a save with no bank account yet.
constexpr int64_t kCashStep = 50000, kWalletMax = 20000;
struct Paid {
    bool taken;      // the game accepted the pay-in
    int64_t landed;  // what the balance grew by
};
Paid payIn(int which, int64_t amount) {
    const int64_t before = moneyGet(which);
    if (amount <= 0 || before < 0) return {false, 0};
    bool taken = false;  // in some frames the game refuses, and takes it on the next
    for (int i = 0; i < 5 && !taken; i++) if (!(taken = moneyAdd(which, amount) != FALSE)) WAIT(0);
    int64_t landed = 0;
    for (int i = 0; taken && i < 20 && landed < amount; i++) WAIT(50), landed = moneyGet(which) - before;
    return {taken, std::clamp<int64_t>(landed, 0, amount)};
}
void addCash() {
    const auto dollars = [](int64_t n) { return static_cast<long long>(n); };
    const int64_t has = moneyGet(VH_MONEY_WALLET);
    if (has < 0) return notifyf("Money can't be read now, nothing was added");
    const int64_t wallet = payIn(VH_MONEY_WALLET, std::min(kCashStep, kWalletMax - has)).landed;
    const int64_t rest = kCashStep - wallet;
    const Paid bank = payIn(VH_MONEY_CHECKING, rest);
    if (bank.taken) {
        notifyf("Wallet +$%lld, bank +$%lld", dollars(wallet), dollars(bank.landed));
        if (bank.landed < rest) notifyf("$%lld is over the bank limit: see Pending in BuckMe", dollars(rest - bank.landed));
        return;
    }
    const int64_t stash = payIn(VH_MONEY_STASH, rest).landed;
    notifyf("Wallet +$%lld, stash +$%lld (no bank account yet)", dollars(wallet), dollars(stash));
    if (stash < rest) notifyf("$%lld did not fit", dollars(rest - stash));
}

// Per-ped toggles are undone on P: when one is switched off, and on the old character after a character switch.
void undoPedToggles(Ped p) {
    if (!p.valid() || !ENTITY::DOES_ENTITY_EXIST(p)) return;
    if (S.god) setGod(p, false);
    if (S.noRagdoll) PED::SET_PED_CAN_RAGDOLL(p, TRUE);
    if (S.invisible) ENTITY::SET_ENTITY_VISIBLE(p, TRUE);
    if (S.fastRun) PED::SET_PED_MOVE_RATE_OVERRIDE(p, 1.0f);
    if (S.infAmmo) WEAPON::SET_PED_INFINITE_AMMO_CLIP(p, FALSE);
}

void undoVehicleGod(Vehicle v) {
    if (!v.valid() || !ENTITY::DOES_ENTITY_EXIST(v)) return;
    ENTITY::SET_ENTITY_INVINCIBLE(v, FALSE);
    VEHICLE::SET_VEHICLE_CAN_BE_VISIBLY_DAMAGED(v, TRUE);
    VEHICLE::SET_VEHICLE_TYRES_CAN_BURST(v, TRUE);
}

// ---- Weapons --------------------------------------------------------------
void giveGroup(const WeaponGroup& g) {
    int gave = 0;
    for (int i = 0; i < g.count; i++) gave += giveWeapon(me(), g.weapons[i].key) != FALSE;
    notifyf("%s: %d of %d given", g.title, gave, g.count);
}

void giveAll() {
    notifyf("Giving weapons, this takes a moment");
    int gave = 0, all = 0;
    for (const WeaponGroup& g : kWeapons) {
        if (!g.every) continue;
        for (int i = 0; i < g.count; i++, all++) gave += giveWeapon(me(), g.weapons[i].key) != FALSE;
    }
    notifyf("%d of %d weapons given", gave, all);
}

// ---- Vehicles -------------------------------------------------------------
void spawnCar(const SpawnModel& m) {
    const Entity from = mover();
    const Vector3 at = ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(from, vec(0, 6.f, 0.5f));
    Vehicle v{};
    if (!spawnVehicle(m.key, at, ENTITY::GET_ENTITY_HEADING(from), &v))
        return notifyf("The game refused %s (see ViceHook.log)", m.label());
    if (S.enterSpawned) PED::SET_PED_INTO_VEHICLE(me(), v, -1);
    notifyf("Spawned %s", m.label());
}

// Runs F on the player's vehicle, or says there is none.
template <class F> std::function<void()> onVehicle(F f) {
    return [f] {
        Vehicle v = myVehicle();
        if (!v.valid()) return notifyf("Not in a vehicle");
        f(v);
    };
}

void repair(Vehicle v) {
    VEHICLE::SET_VEHICLE_FIXED(v);
    VEHICLE::SET_VEHICLE_ENGINE_HEALTH(v, 1000.f);
    VEHICLE::SET_VEHICLE_BODY_HEALTH(v, 1000.f);
    VEHICLE::SET_VEHICLE_PETROL_TANK_HEALTH(v, 1000.f);
    VEHICLE::SET_VEHICLE_DIRT_LEVEL(v, 0.f);
    notifyf("Vehicle repaired");
}

void flip(Vehicle v) {
    const Vector3 r = ENTITY::GET_ENTITY_ROTATION(v, 2);
    ENTITY::SET_ENTITY_ROTATION(v, vec(0, 0, r.z), 2, TRUE);
}

// ---- Teleport -------------------------------------------------------------
bool g_hasBack;
Vector3 g_back;

// The game writes through these with aligned stores. A height still NaN on failure means the native faulted.
bool groundZ(Vector3 at, float* z, bool* faulted) {
    alignas(16) float normal[4] = {};
    alignas(16) float found = std::numeric_limits<float>::quiet_NaN();
    at.z = 1000.f;
    const bool ok = MISC::GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD(at, reinterpret_cast<Any>(&found),
                                                              reinterpret_cast<Any>(normal)) != FALSE;
    *faulted = !ok && std::isnan(found);
    if (ok) *z = found;
    return ok;
}

void put(Entity e, Vector3 p) { ENTITY::SET_ENTITY_COORDS_NO_OFFSET(e, p, FALSE, FALSE, FALSE, 0.f); }

// Holds the player frozen above D while the area loads, then sets them down. KNOWNZ: D has a real height. Otherwise the
// ground is looked up, and with none found the player goes back to where they were.
void travel(Vector3 d, bool knownZ, const char* name) {
    const Entity e = mover();
    const Vector3 from = ENTITY::GET_ENTITY_COORDS(e, FALSE);
    const Vector3 hold = vec(d.x, d.y, std::max(150.f, d.z + 50.f));
    ENTITY::FREEZE_ENTITY_POSITION(e, TRUE);
    bool ready = false;
    int faults = 0;
    for (ULONGLONG end = GetTickCount64() + 10000; !ready && faults < 2 && GetTickCount64() < end;) {
        put(e, hold);
        WAIT(100);
        if (!ENTITY::DOES_ENTITY_EXIST(e)) return;
        if (!ENTITY::HAS_COLLISION_LOADED_AROUND_ENTITY(e)) continue;
        bool faulted = false;
        ready = knownZ || groundZ(d, &d.z, &faulted);
        faults += faulted;
    }
    const bool landed = ready || knownZ;
    put(e, landed ? vec(d.x, d.y, d.z + 1.f) : from);
    // Not let go before the ground is there, or the player falls through the map
    int steady = 0;
    for (ULONGLONG end = GetTickCount64() + 15000; steady < 10 && GetTickCount64() < end;) {
        WAIT(100);
        if (!ENTITY::DOES_ENTITY_EXIST(e)) return;
        steady = ENTITY::HAS_COLLISION_LOADED_AROUND_ENTITY(e) ? steady + 1 : 0;
    }
    ENTITY::FREEZE_ENTITY_POSITION(e, FALSE);
    if (!landed) return notifyf("No ground found there: brought you back");
    g_back = from, g_hasBack = true;
    notifyf("Teleported: %s", name);
}

void toWaypoint() {
    if (!HUD::IS_WAYPOINT_ACTIVE()) return notifyf("Set a waypoint on the map first");
    travel(MAP::_GET_WAYPOINT_COORDS(), false, "waypoint");
}

void goBack() {
    if (!g_hasBack) return notifyf("No teleport to undo yet");
    travel(g_back, true, "previous place");
}

// ---- World ----------------------------------------------------------------
void addHours(int n) {
    const int h = (CLOCK::GET_CLOCK_HOURS() + n + 24) % 24;
    CLOCK::SET_CLOCK_TIME(h, 0, 0, FALSE);
    notifyf("Time: %02d:00", h);
}

struct Weather {
    const char *label, *type;  // TYPE is the game's own name
};
const Weather kWeathers[] = {
    {"Sunny", "SUNNY"}, {"Clear and hot", "HIGHPRESSURE"}, {"Cloudy", "CLOUDS"}, {"Overcast", "OVERCAST"},
    {"Dark overcast", "OVERCASTDARK"}, {"Mist", "MISTY"}, {"Fog", "FOG"}, {"Drizzle", "DRIZZLE"}, {"Rain", "RAIN"},
    {"Shower", "SHOWER"}, {"Thunder", "THUNDER"}, {"Thunderstorm", "THUNDERSTORM"}, {"Hurricane", "HURRICANE"},
    {"Sandstorm", "SandStorm"},
};

// ---- Menu -----------------------------------------------------------------
struct Item {
    std::string label;
    std::function<void()> action;       // runs in the action fiber, may wait
    bool* toggle = nullptr;
    std::function<void(bool)> changed;  // after a toggle flips
    int page = -1;                      // opens this page
    int* stars = nullptr;               // left and right change it, select runs the action with it
    const char* help = "";              // one line at the foot of the menu while selected
};
struct Page {
    std::string title;
    std::vector<Item> items;
    int selected = 0;
};
std::vector<Page> g_pages;
std::vector<int> g_path;  // open pages, the shown one last; empty = closed
std::function<void()> g_job;
bool g_busy;

Item action(std::string label, std::function<void()> f) {
    Item i;
    i.label = std::move(label), i.action = std::move(f);
    return i;
}
Item toggle(std::string label, bool* b, std::function<void(bool)> f = {}) {
    Item i;
    i.label = std::move(label), i.toggle = b, i.changed = std::move(f);
    return i;
}
Item link(std::string label, int page) {
    Item i;
    i.label = std::move(label), i.page = page;
    return i;
}
Item with(const char* help, Item i) {
    i.help = help;
    return i;
}
int addPage(std::string title, std::vector<Item> items) {
    g_pages.push_back({std::move(title), std::move(items)});
    return static_cast<int>(g_pages.size()) - 1;
}

int buildPlayer() {
    static int stars = 0;
    Item wanted = action("Wanted level", [] { setWanted(stars); });
    wanted.stars = &stars;
    return addPage("Player", {
        with("Nothing can hurt you", toggle("God mode", &S.god, [](bool on) { setGod(me(), on); })),
        with("Full health and energy", action("Heal", heal)),
        with("The police ignore you", toggle("Never wanted", &S.neverWanted, setNeverWanted)),
        with("Pick 0 to 6 stars, then press Enter", wanted),
        with("Wallet first, then the bank", action("Add $50,000", addCash)),
        with("Jump much higher", toggle("Super jump", &S.superJump)),
        with("Run twice as fast", toggle("Fast run", &S.fastRun, [](bool on) { if (!on) PED::SET_PED_MOVE_RATE_OVERRIDE(me(), 1.0f); })),
        with("Sprint and swim without getting tired", toggle("Unlimited stamina", &S.stamina)),
        with("Stay on your feet when hit", toggle("No ragdoll", &S.noRagdoll, [](bool on) { PED::SET_PED_CAN_RAGDOLL(me(), !on); })),
        with("Your character is not drawn", toggle("Invisible", &S.invisible, [](bool on) { ENTITY::SET_ENTITY_VISIBLE(me(), !on); })),
    });
}

int buildWeapons() {
    std::vector<Item> items{
        with("Every weapon in the list below", action("Give all weapons", giveAll)),
        with("The clip never runs out", toggle("No reload", &S.infAmmo, [](bool on) { WEAPON::SET_PED_INFINITE_AMMO_CLIP(me(), on); })),
    };
    for (const WeaponGroup& g : kWeapons) {
        std::vector<Item> guns{action("Give all of these", [&g] { giveGroup(g); })};
        for (int i = 0; i < g.count; i++) {
            const GiveWeapon& w = g.weapons[i];
            guns.push_back(action(w.name, [&w] { notifyf(giveWeapon(me(), w.key) ? "Gave %s" : "The game refused %s", w.name); }));
        }
        items.push_back(link(g.title, addPage(g.title, guns)));
    }
    return addPage("Weapons", items);
}

int buildVehicles() {
    std::vector<Item> groups{with("Sit in it as soon as it appears", toggle("Enter spawned vehicle", &S.enterSpawned))};
    for (int g = 0; g < kVehicles.count; g++) {
        const SpawnGroup& group = kVehicles.groups[g];
        std::vector<Item> cars;
        for (int i = 0; i < group.count; i++) {
            const SpawnModel& m = group.models[i];
            cars.push_back(action(m.label(), [&m] { spawnCar(m); }));
        }
        groups.push_back(link(group.title, addPage(group.title, cars)));
    }
    const int spawnPage = addPage("Spawn vehicle", groups);
    return addPage("Vehicle", {
        with("Every vehicle, by type", link("Spawn vehicle", spawnPage)),
        with("Like new, inside and out", action("Repair and clean", onVehicle(repair))),
        with("Back on its wheels", action("Flip upright", onVehicle(flip))),
        with("No dents, no flat tyres", toggle("Indestructible vehicle", &S.vehGod, [](bool on) { if (!on) undoVehicleGod(myVehicle()); })),
        with("Hold Num 9 to speed up, Num 3 stops", toggle("Boost keys (Num 9 / Num 3)", &S.boostKeys)),
    });
}

int buildTeleport() {
    std::vector<Item> places;
    for (const Landmark& l : kLandmarks)
        places.push_back(action(l.name, [&l] { travel(vec(l.x, l.y, l.z), true, l.name); }));
    const int placesPage = addPage("Story places", places);
    return addPage("Teleport", {
        with("Set a waypoint on the map first", action("To waypoint", toWaypoint)),
        with("Undo the last teleport", action("Back to where I was", goBack)),
        with("Careful: the names may spoil the story", link("Story places", placesPage)),
    });
}

int buildWorld() {
    std::vector<Item> weather{with("Back to the normal weather", action("Let the game choose", [] { MISC::CLEAR_WEATHER_TYPE_PERSIST(); notifyf("Weather released"); }))};
    for (const Weather& w : kWeathers)
        weather.push_back(action(w.label, [&w] {
            MISC::SET_WEATHER_TYPE(hashOf(w.type), TRUE, TRUE, TRUE, 0.0f, TRUE, FALSE);
            notifyf("Weather: %s", w.label);
        }));
    const int weatherPage = addPage("Weather", weather);
    return addPage("World", {
        with("Sun, rain, fog, hurricane", link("Weather", weatherPage)),
        action("One hour later", [] { addHours(1); }),
        action("One hour earlier", [] { addHours(-1); }),
        action("Normal speed", [] { MISC::SET_TIME_SCALE(1.0f); }),
        action("Slow motion", [] { MISC::SET_TIME_SCALE(0.4f); }),
    });
}

int g_root;
void buildMenu() {
    const int player = buildPlayer(), weapons = buildWeapons(), vehicles = buildVehicles(), teleport = buildTeleport(),
              world = buildWorld();
    g_root = addPage("Neon Trainer", {
        with("Health, police, money and movement", link("Player", player)),
        with("Get weapons, never reload", link("Weapons", weapons)),
        with("Spawn, repair and boost", link("Vehicle", vehicles)),
        with("Waypoint and story places", link("Teleport", teleport)),
        with("Weather, time and speed", link("World", world)),
    });
}

// ---- Input ----------------------------------------------------------------
enum Nav { NONE, UP, DOWN, SELECT, BACK, PAGE_UP, PAGE_DOWN };
const int kMenuKeys[] = {VK_UP, VK_DOWN, VK_LEFT, VK_RIGHT, VK_RETURN, VK_BACK, VK_NUMPAD8, VK_NUMPAD2,
                         VK_NUMPAD4, VK_NUMPAD6, VK_NUMPAD5, VK_NUMPAD0};
Nav navOf(DWORD key) {
    switch (key) {
    case VK_UP: case VK_NUMPAD8: return UP;
    case VK_DOWN: case VK_NUMPAD2: return DOWN;
    case VK_LEFT: case VK_NUMPAD4: return PAGE_UP;
    case VK_RIGHT: case VK_NUMPAD6: return PAGE_DOWN;
    case VK_RETURN: case VK_NUMPAD5: return SELECT;
    case VK_BACK: case VK_NUMPAD0: return BACK;
    }
    return NONE;
}

std::vector<DWORD> g_keys;  // presses since the last frame
DWORD g_heldKey;            // a movement key being held, for auto-repeat
ULONGLONG g_repeatAt;

void onKey(DWORD key, WORD, BYTE, BOOL, BOOL, BOOL wasDown, BOOL isUp) {
    if (!isUp && !wasDown) g_keys.push_back(key);
}

constexpr int kRows = 8;  // shown at once

void navigate(Nav n) {
    if (g_path.empty()) return;
    Page& p = g_pages[g_path.back()];
    const int count = static_cast<int>(p.items.size());
    if (int* stars = p.items[p.selected].stars; stars && (n == PAGE_UP || n == PAGE_DOWN)) {
        *stars = std::clamp(*stars + (n == PAGE_DOWN ? 1 : -1), 0, kMaxStars);
        return;
    }
    switch (n) {
    case UP: p.selected = (p.selected + count - 1) % count; break;
    case DOWN: p.selected = (p.selected + 1) % count; break;
    case PAGE_UP: p.selected = std::max(0, p.selected - kRows); break;
    case PAGE_DOWN: p.selected = std::min(count - 1, p.selected + kRows); break;
    case BACK: g_path.pop_back(); break;
    case SELECT: {
        Item& i = p.items[p.selected];
        if (i.page >= 0) {
            g_path.push_back(i.page);
        } else if (i.toggle) {
            *i.toggle = !*i.toggle;
            if (i.changed) i.changed(*i.toggle);
        } else if (g_busy || g_job) {
            notifyf("Still working on the last action");
        } else {
            g_job = i.action;
        }
        break;
    }
    case NONE: break;
    }
}

void handleInput() {
    std::vector<DWORD> keys;
    keys.swap(g_keys);
    for (DWORD k : keys) {
        if (k == VK_F4) {
            if (g_path.empty()) g_path = {g_root};
            else g_path.clear();
            continue;
        }
        const Nav n = navOf(k);
        navigate(n);
        if (n == UP || n == DOWN || n == PAGE_UP || n == PAGE_DOWN) g_heldKey = k, g_repeatAt = GetTickCount64() + 400;
    }
    if (g_heldKey && !keyIsDown(static_cast<int>(g_heldKey))) g_heldKey = 0;
    if (g_heldKey && GetTickCount64() >= g_repeatAt) navigate(navOf(g_heldKey)), g_repeatAt = GetTickCount64() + 90;
    if (!g_path.empty())
        for (int k : kMenuKeys) blockGameKey(k);  // the arrows are the game's phone keys
}

// ---- Drawing --------------------------------------------------------------
// Sizes are pixels of a 1080-high window; scripts/preview.py draws the same ones.
float g_aspect = 16.f / 9.f;
float X(float px) { return px / 1080.f / g_aspect; }
float Y(float px) { return px / 1080.f; }

void readAspect() {
    HWND w = GetForegroundWindow();
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    RECT r;
    if (pid == GetCurrentProcessId() && GetClientRect(w, &r) && r.right > 0 && r.bottom > 0)
        g_aspect = static_cast<float>(r.right) / static_cast<float>(r.bottom);
}

void rounded(float x, float y, float w, float h, float radius, uint32_t c) {
    drawGradient(X(x), Y(y), X(w), Y(h), c, c, 0, Y(radius), 0.f);
}

void star(float cx, float cy, float radius, uint32_t c) {
    float xy[20];
    for (int i = 0; i < 10; i++) {
        const float a = static_cast<float>(i) * 0.62831853f, d = i % 2 ? radius * 0.45f : radius;
        xy[i * 2] = X(cx + std::sin(a) * d);
        xy[i * 2 + 1] = Y(cy - std::cos(a) * d);
    }
    drawPoly(xy, 10, c);
}

// The look, 0xRRGGBBAA
constexpr uint32_t kPink = 0xE8307FFF, kViolet = 0x6D3BF0FF, kPanel = 0x0F0C1AE6, kWhite = 0xFFFFFFFF, kText = 0xECE8F6FF,
                   kDim = 0xA9A2C0FF, kInk = 0x1A1328FF, kPicked = 0xF6F2FFFF, kOff = 0x4A4560FF, kOn = 0x1FC2B0FF;

void drawToggle(float right, float mid, bool on) {
    rounded(right - 32, mid - 9, 32, 18, 9, on ? kOn : kOff);
    rounded(right - (on ? 16.f : 30.f), mid - 7, 14, 14, 7, kWhite);
}

void drawStars(float right, float mid, int stars, bool picked) {
    for (int n = 0; n < kMaxStars; n++)
        star(right - 8 - 19 * static_cast<float>(kMaxStars - 1 - n), mid, 8,
             n < stars ? (picked ? kPink : kWhite) : (picked ? 0x1A132830 : kOff));
}

void paint(const Page& p) {
    const int count = static_cast<int>(p.items.size()), rows = std::min(count, kRows);
    const int first = std::clamp(p.selected - kRows / 2, 0, count - rows);
    const float left = 40, top = 48, width = 320, banner = 46, gap = 6, rowH = 34, foot = 32, pad = 18, round = 10;
    const float right = left + width - pad, list = top + banner + gap, listH = rowH * static_cast<float>(rows);

    rounded(left, top, width, banner + gap + listH + gap + foot, round, kPanel);
    drawGradient(X(left), Y(top), X(width), Y(banner), kPink, kViolet, 1, Y(round), 0.f);
    drawGradient(X(left), Y(top + banner - round), X(width), Y(round), kPink, kViolet, 1, 0.f, 0.f);  // square at the bottom
    drawText(p.title.c_str(), X(left + pad), Y(top + 8), Y(23), kWhite, 0);
    char pos[32];
    snprintf(pos, sizeof(pos), "%d / %d", p.selected + 1, count);
    drawText(pos, X(right), Y(top + 15), Y(14), kWhite, 2);

    for (int i = first; i < first + rows; i++) {
        const Item& it = p.items[i];
        const bool picked = i == p.selected;
        const float y = list + rowH * static_cast<float>(i - first), mid = y + rowH / 2;
        if (picked) rounded(left + gap, y, width - 2 * gap, rowH, 7, kPicked);
        drawText(it.label.c_str(), X(left + pad), Y(mid - 12), Y(17), picked ? kInk : kText, 0);
        if (it.toggle) drawToggle(right, mid, *it.toggle);
        else if (it.stars) drawStars(right, mid, *it.stars, picked);
        else if (it.page >= 0) drawText(">", X(right), Y(mid - 12), Y(17), picked ? kInk : kDim, 2);
    }
    if (count > rows) {  // where the shown rows are in the list
        const float part = std::max(18.f, listH * static_cast<float>(rows) / static_cast<float>(count));
        const float at = (listH - part) * static_cast<float>(first) / static_cast<float>(count - rows);
        rounded(left + width - 5, list + at, 3, part, 1.5f, kDim);
    }

    const float y = list + listH + gap;
    drawRect(X(left + pad), Y(y), X(width - 2 * pad), Y(1), 0xFFFFFF26);
    drawText(g_busy ? "Working..." : p.items[p.selected].help, X(left + pad), Y(y + 7), Y(14), kDim, 0);
}

// The menu is painted into a layer only when something on it changes; every other frame costs one call.
void draw() {
    static int layer = 0;
    static std::vector<int> shown;
    if (g_path.empty()) return;
    readAspect();
    const Page& p = g_pages[g_path.back()];
    std::vector<int> now{g_path.back(), p.selected, g_busy, static_cast<int>(g_aspect * 10000)};
    for (const Item& i : p.items)
        if (i.toggle || i.stars) now.push_back(i.toggle ? *i.toggle : *i.stars);
    if (layer <= 0 || now != shown) {
        layer = layerBegin(std::max(layer, 0));
        paint(p);  // straight to the frame when there is no layer
        if (layer <= 0) return;
        layerEnd();
        shown = std::move(now);
    }
    layerDraw(layer, 0.f, 0.f);
}

// ---- Every frame ----------------------------------------------------------
void applyToggles() {
    static Ped lastPed;
    static Vehicle lastVehicle;
    static bool wasJumping;
    static ULONGLONG lastSlow;
    const Ped p = me();
    if (!p.valid()) return;
    if (p != lastPed) undoPedToggles(lastPed), lastPed = p;  // the player switched characters

    if (S.fastRun) PED::SET_PED_MOVE_RATE_OVERRIDE(p, 2.0f);
    if (S.neverWanted) {
        PLAYER::CLEAR_PLAYER_WANTED_LEVEL(p);
        PLAYER::_SET_DISABLE_PLAYER_WANTED_LEVEL(p, TRUE);
    }
    if (S.superJump) {
        const bool jumping = PED::IS_PED_JUMPING(p) != FALSE;
        if (jumping && !wasJumping) {
            const Vector3 f = ENTITY::GET_ENTITY_FORWARD_VECTOR(p);
            ENTITY::SET_ENTITY_VELOCITY(p, vec(f.x * 8.f, f.y * 8.f, 16.f));
        }
        wasJumping = jumping;
    }
    const Vehicle v = S.vehGod || S.boostKeys ? myVehicle() : Vehicle{};
    if (v != lastVehicle) {
        if (S.vehGod) undoVehicleGod(lastVehicle);
        lastVehicle = v;
    }
    if (S.boostKeys && v.valid()) {
        if (keyIsDown(VK_NUMPAD9)) VEHICLE::SET_VEHICLE_FORWARD_SPEED(v, std::min(ENTITY::GET_ENTITY_SPEED(v) + 0.6f, 90.f), FALSE);
        if (keyIsDown(VK_NUMPAD3)) VEHICLE::SET_VEHICLE_FORWARD_SPEED(v, 0.f, FALSE);
    }

    // The game's scripts set these back now and then
    if (GetTickCount64() - lastSlow < 500) return;
    lastSlow = GetTickCount64();
    if (S.god) setGod(p, true);
    if (S.neverWanted) PLAYER::SET_MAX_WANTED_LEVEL(0);
    if (S.noRagdoll) PED::SET_PED_CAN_RAGDOLL(p, FALSE);
    if (S.invisible) ENTITY::SET_ENTITY_VISIBLE(p, FALSE);
    if (S.stamina) PED::_RESTORE_PED_STAMINA(p, 100.f);
    if (S.infAmmo) WEAPON::SET_PED_INFINITE_AMMO_CLIP(p, TRUE);
    if (S.vehGod && v.valid()) {
        ENTITY::SET_ENTITY_INVINCIBLE(v, TRUE);
        VEHICLE::SET_VEHICLE_CAN_BE_VISIBLY_DAMAGED(v, FALSE);
        VEHICLE::SET_VEHICLE_TYRES_CAN_BURST(v, FALSE);
    }
}

void scriptMain() {
    buildMenu();
    keyboardHandlerRegister(onKey);
    showNotification("Neon Trainer loaded: F4");
    for (;;) {
        handleInput();
        applyToggles();
        draw();
        WAIT(0);
    }
}

void actionMain() {
    for (;;) {
        if (g_job) {
            const std::function<void()> job = std::move(g_job);
            g_job = nullptr;
            g_busy = true;
            job();
            g_busy = false;
        }
        WAIT(0);
    }
}

}  // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        scriptRegister(module, scriptMain);
        scriptRegisterAdditionalThread(module, actionMain);
    } else if (reason == DLL_PROCESS_DETACH) {
        keyboardHandlerUnregister(onKey);
        scriptUnregister(module);
    }
    return TRUE;
}
