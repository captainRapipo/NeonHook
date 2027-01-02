// Neon Trainer (NeonHook): a Native Trainer style menu for GTA VI story mode, as a ViceHook plugin.
//
// Two script fibers: scriptMain draws the menu and keeps the toggles applied every frame, actionMain runs the menu's
// actions, which may wait (a spawn takes a few frames, a teleport some seconds). Both run on the game's script thread,
// one at a time, so they share state without locks.
#include "natives.h"  // includes main.h, types.h and nativecaller.h

#include "barber.h"
#include "clothes.h"
#include "hair.h"
#include "items.h"
#include "landmarks.h"
#include "outfits.h"
#include "spawnlist.h"
#include "weaponlist.h"

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <functional>
#include <limits>
#include <map>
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
    bool god, neverWanted, noHeat, noRagdoll, invisible, stamina, focus, fastRun, superJump;
    bool infAmmo;
    bool vehGod, boostKeys;
    bool enterSpawned = true, trackSpawned = true;
    int savedMaxWanted;
} S;

// ---- Player ---------------------------------------------------------------
void restoreHealth() {
    Ped p = me();
    ENTITY::SET_ENTITY_HEALTH(p, ENTITY::GET_ENTITY_MAX_HEALTH(p, FALSE), Entity{}, FALSE, FALSE);
    for (int i = 0; i < 6; i++) {
        const float max = PED::VI_GET_PED_VITAL_MAX(p, i);
        if (max > 0) PED::VI_SET_PED_VITAL(p, max, i);
    }
}
void heal() {
    restoreHealth();
    notifyf("Healed");
}

void setGod(Ped p, bool on) {
    ENTITY::SET_ENTITY_INVINCIBLE(p, on);
    ENTITY::SET_ENTITY_CAN_BE_DAMAGED(p, !on);
}

// The search that goes on after the stars are gone: the red area on the map and the hollow stars. The game can bring it
// back, so this runs again and again while it is on. With stars it is left alone.
void clearHeat() {
    double tier = 0;
    if (PLAYER::GET_PLAYER_WANTED_LEVEL(me()) == 0 && gameFieldGet(Entity{}, "police.heat_tier", &tier) && tier > 0)
        gameFieldSet(Entity{}, "police.heat_tier", 0);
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
    if (level == kMaxStars) PLAYER::_SET_MAX_WANTED_LEVEL_2(20000);  // the limit of the wanted score: 6 stars need 17011
    PLAYER::VI_RAISE_PLAYER_WANTED_LEVEL(me(), level);
    int now = 0;
    for (int i = 0; i < 30 && now < level; i++) WAIT(100), now = PLAYER::GET_PLAYER_WANTED_LEVEL(me());
    if (!S.neverWanted) PLAYER::SET_MAX_WANTED_LEVEL(before > level ? before : std::max(level, 5));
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

// Only from the wallet: the game has no way to take money out of the bank but spending or moving it, and ViceHook has none.
void removeCash() {
    const int64_t has = moneyGet(VH_MONEY_WALLET);
    if (has < 0) return notifyf("Money can't be read now, nothing was taken");
    if (has == 0) return notifyf("Your wallet is empty. The bank can't be lowered from here");
    const int64_t take = std::min(kCashStep, has);
    bool taken = false;
    for (int i = 0; i < 5 && !taken; i++) if (!(taken = moneyAdd(VH_MONEY_WALLET, -take) != FALSE)) WAIT(0);
    if (!taken) return notifyf("The game refused, nothing was taken");
    int64_t gone = 0;
    for (int i = 0; i < 20 && gone < take; i++) WAIT(50), gone = has - moneyGet(VH_MONEY_WALLET);
    notifyf("Wallet -$%lld", static_cast<long long>(std::clamp<int64_t>(gone, 0, take)));
    if (take < kCashStep) notifyf("That was all of it. The bank stays as it is");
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
        WAIT(0);  // one type a frame, so the game doesn't stutter
    }
    notifyf("%d of %d weapons given", gave, all);
}

// ---- Fill up --------------------------------------------------------------
constexpr uint32_t kZombix = 0x2D06662E, kAdrenaline = 0x11B52F05;  // CONSUMABLE_POCKET_PILLS_001, _BULLSHARK_001
constexpr int kArmour = 1;  // the vital that is the armour; it has a maximum only with body armor on

struct Filled {
    bool full;
    std::string text;
};

Filled fillItem(const std::string& name, uint32_t item, int most) {
    const int before = itemCount(me(), item);
    if (before < 0) return {false, name + ": can't be read now"};
    if (before >= most) return {true, name + ": already full"};
    switch (items::add(me(), item, most - before)) {
        case items::Result::Unsupported: return {false, name + ": needs game version 1.0.2.1"};
        case items::Result::NotReady: return {false, name + ": not ready, try again in a moment"};
        case items::Result::Refused: return {false, name + ": the game refused"};
        case items::Result::Faulted: return {false, name + ": off until the game restarts"};
        case items::Result::Added: break;
    }
    int now = before;
    for (int i = 0; i < 20 && now < most; i++) WAIT(50), now = itemCount(me(), item);  // booked a little later
    return {now >= most, name + ": " + std::to_string(now) + " of " + std::to_string(most)};
}
Filled fillZombix() { return fillItem("Zombix", kZombix, 5); }
Filled fillAdrenaline() { return fillItem("Adrenaline", kAdrenaline, 3); }

Filled fillAmmo() {
    const Ped p = me();
    int guns = 0;
    for (const WeaponGroup& g : kWeapons) {
        for (int i = 0; i < g.count; i++) {
            const uint32_t gun = g.weapons[i].key;
            if (!WEAPON::HAS_PED_GOT_WEAPON(p, gun, 0, FALSE)) continue;
            const Hash kind = WEAPON::GET_PED_AMMO_TYPE_FROM_WEAPON(p, gun);
            alignas(8) int most[2] = {};
            vh::invoke<uint64_t>(0x85DF36CC23E9EDD3ull, p, &most[0], gun);  // GET_MAX_AMMO
            if (!kind || most[0] <= 0) continue;
            WEAPON::SET_PED_AMMO_BY_TYPE(p, kind, most[0], 0);
            guns++;
        }
        WAIT(0);  // one type of weapon a frame, so the game doesn't stutter
    }
    WEAPON::_REFILL_AMMO_IN_CURRENT_PED_WEAPON(me());
    return guns ? Filled{true, "Ammo: full"} : Filled{false, "Ammo: no gun to fill"};
}

Filled fillArmor() {
    const Ped p = me();
    PED::_0x3A50383585BB93AA(p, static_cast<int>(hashOf("standard_player_armour")));  // the player's armour profile
    float most = PED::VI_GET_PED_VITAL_MAX(p, kArmour);
    for (int i = 0; i < 15 && !(most > 0); i++) WAIT(50), most = PED::VI_GET_PED_VITAL_MAX(p, kArmour);
    if (!(most > 0)) return {false, "Armor: put on body armor first"};
    PED::VI_SET_PED_VITAL(p, most, kArmour);
    return {true, "Armor: full"};
}

bool chargeFocus(Ped p) {
    if (!PLAYER::IS_SPECIAL_ABILITY_ENABLED(p, 0)) return false;  // the story hasn't given it yet
    float before = PLAYER::VI_GET_PLAYER_SPECIAL_ABILITY_AMOUNT(p, 0);
    for (int i = 0; i < 8; i++) {  // the game limits how much one charge adds
        PLAYER::VI_CHARGE_SPECIAL_ABILITY(p, 0, 100.0f, TRUE, FALSE);
        const float now = PLAYER::VI_GET_PLAYER_SPECIAL_ABILITY_AMOUNT(p, 0);
        if (!(now > before + 0.01f)) break;
        before = now;
    }
    return true;
}
Filled fillFocus() {
    return chargeFocus(me()) ? Filled{true, "Focus: full"} : Filled{false, "Focus: not unlocked yet"};
}

void fillEverything() {  // says only what could not be filled
    restoreHealth();
    bool all = true;
    for (auto fill : {fillZombix, fillAdrenaline, fillAmmo, fillArmor, fillFocus})
        if (const Filled f = fill(); !f.full) all = false, notifyf("%s", f.text.c_str());
    notifyf(all ? "Everything is full" : "The rest is full");
}

// ---- Clothes --------------------------------------------------------------
// Pieces go on the character you see, not into the wardrobe, so nothing here is saved: the game's own clothes come back
// with a load. Each new piece goes on before the old one in its place comes off, so nobody stands there undressed.
using outfits::Place;

struct Dressed {
    Ped ped;
    uint32_t own;                    // the look before the first change, kept by the game
    std::vector<uint32_t> ownItems;  // its pieces
    std::vector<outfits::Piece> put;  // the pieces put on here
};
std::vector<Dressed> g_dressed;

bool has(const std::vector<uint32_t>& v, uint32_t x) { return std::find(v.begin(), v.end(), x) != v.end(); }
const outfits::Piece* pieceIn(const std::vector<outfits::Piece>& v, uint32_t item) {
    for (const outfits::Piece& x : v) if (x.item == item) return &x;
    return nullptr;
}

std::vector<VhWornKey> wornBy(Ped p) {
    std::vector<VhWornKey> v(96);
    v.resize(static_cast<size_t>(std::clamp(pedWornKeys(p, v.data(), static_cast<int>(v.size())), 0, 96)));
    return v;
}

// The game's clothing categories in PLACE, each with its alt and proxy form
bool inPlace(uint32_t category, Place place) {
    static const std::vector<const char*> names[] = {
        {"tshirts", "tanktops", "shirts", "sweatshirts", "hoodies"}, {"pants", "shorts", "skirts", "cycling"},
        {"jackets", "coats", "vests", "gilets"}, {"shoes", "boots"}, {"socks"}, {"hats", "haircaps", "helmets"},
        {"shades", "goggles"}, {"necklaces", "neckwear"}, {"watches", "bracelets"}, {"rings"}, {"dress", "costume"},
        {"masks", "bandanas"}, {"armortorso", "armorarm", "armorleg"}, {"hair"}, {"haircolor"},
        {"beard", "mustache", "chin", "chops", "stubble"}, {}};
    if (place == Place::BeardColor) return category == 0x104DDB0A;  // its name isn't known
    for (const char* name : names[static_cast<int>(place)])
        for (const char* form : {"", "alt", "proxy"})
            if (hashOf((std::string(form) + name).c_str()) == category) return true;
    return false;
}
// 1 a man's body, 0 a woman's, -1 unknown. SHAPE gets the last four bytes of a clothing key for this body: the gender
// with the key's version, two flags and the end mark.
int bodyOf(const std::vector<VhWornKey>& worn, uint8_t shape[4]) {
    for (const VhWornKey& w : worn)
        if (w.hasKey && w.key[11] == 0xFF) {
            memcpy(shape, w.key + 8, 4);
            return w.key[8] >> 4 ? 1 : 0;
        }
    return -1;
}

Dressed* dressedNow(Ped p, const std::vector<VhWornKey>& worn) {
    for (size_t i = g_dressed.size(); i-- > 0;) {
        Dressed& d = g_dressed[i];
        const bool mine = d.ped == p;
        // Gone, or the game has dressed this character again since: what was kept is out of date
        const bool stale = !ENTITY::DOES_ENTITY_EXIST(d.ped) ||
                           (mine && !d.put.empty() && std::none_of(worn.begin(), worn.end(), [&](const VhWornKey& w) { return pieceIn(d.put, w.item) != nullptr; }));
        if (stale) outfitRelease(d.own), g_dressed.erase(g_dressed.begin() + static_cast<std::ptrdiff_t>(i));
        else if (mine) return &d;
    }
    return nullptr;
}

// Ready to change P: its own look is kept before the first change. Null, and the player told, when it can't be.
Dressed* startChange(Ped p, const std::vector<VhWornKey>& before, uint8_t shape[4]) {
    if (bodyOf(before, shape) < 0) return notifyf("Your look can't be changed now"), nullptr;
    if (Dressed* d = dressedNow(p, before)) return d;
    const uint32_t own = outfitSave(p);
    if (!own) return notifyf("Your own look can't be kept, so nothing was changed"), nullptr;
    g_dressed.push_back({p, own, {}, {}});
    for (const VhWornKey& w : before) g_dressed.back().ownItems.push_back(w.item);
    return &g_dressed.back();
}

bool equip(Ped p, Dressed& d, const outfits::Piece& piece, const uint8_t shape[4]) {
    constexpr uint32_t kPack = 0x44E21C90;  // the game's default pack
    uint8_t key[12];
    memcpy(key, &piece.item, 4), memcpy(key + 4, &kPack, 4), memcpy(key + 8, shape, 4);
    if (!pedWornEquip(p, key)) return false;
    if (!pieceIn(d.put, piece.item)) d.put.push_back(piece);
    return true;
}

// Forgets the pieces that are off again: taken off here, or by the game as another went on in their place
void forgetGone(Dressed& d) {
    const std::vector<VhWornKey> now = wornBy(d.ped);
    const auto gone = [&](const outfits::Piece& x) { return std::none_of(now.begin(), now.end(), [&](const VhWornKey& w) { return w.item == x.item; }); };
    d.put.erase(std::remove_if(d.put.begin(), d.put.end(), gone), d.put.end());
}

void wear(const std::vector<outfits::Piece>& pieces, const char* name) {
    const Ped p = me();
    const std::vector<VhWornKey> before = wornBy(p);
    uint8_t shape[4];
    Dressed* d = startChange(p, before, shape);
    if (!d) return;

    bool filled[static_cast<int>(Place::Count)] = {};
    std::vector<uint32_t> on;
    int failed = 0;
    for (const outfits::Piece& piece : pieces) {
        if (!on.empty() || failed < 2) {  // after two misses the game isn't loading clothes: don't wait for each one
            if (equip(p, *d, piece, shape)) {
                on.push_back(piece.item), filled[static_cast<int>(piece.place)] = true;
                continue;
            }
        }
        failed++;
        if (!ENTITY::DOES_ENTITY_EXIST(p)) return;
    }
    if (on.empty()) return notifyf("The game didn't load these clothes");

    const auto isFilled = [&](Place place) { return filled[static_cast<int>(place)]; };
    std::vector<uint32_t> old;
    for (const VhWornKey& w : before) old.push_back(w.item);
    for (const VhWornKey& w : wornBy(p)) {  // read again: the game has taken some of the old pieces off itself
        if (has(on, w.item) || !has(old, w.item)) continue;
        const outfits::Piece* ours = has(d->ownItems, w.item) ? nullptr : pieceIn(d->put, w.item);
        const bool twoPiece = isFilled(Place::Top) && isFilled(Place::Legs), dress = isFilled(Place::Dress);
        bool off = false;
        if (ours) {  // from the last outfit: also what this one has nothing for, but never the only top, trousers or shoes
            const Place at = ours->place;
            if (at >= Place::Hair) continue;  // an outfit leaves the hair alone
            if (at == Place::Top || at == Place::Legs) off = isFilled(at) || dress;
            else if (at == Place::Dress) off = twoPiece || dress;
            else off = isFilled(at) || at != Place::Feet;
        } else {
            off = twoPiece && inPlace(w.category, Place::Dress);
            for (const Place under : {Place::Top, Place::Legs, Place::Outer}) off = off || (dress && inPlace(w.category, under));
            for (int i = 0; i < static_cast<int>(Place::Count) && !off; i++) off = filled[i] && inPlace(w.category, static_cast<Place>(i));
            off = off || (isFilled(Place::Top) && inPlace(w.category, Place::Outer));  // an old jacket would hide the new top
        }
        if (off) pedWornRemove(p, w.item);
    }
    forgetGone(*d);
    if (failed) notifyf("%s: %d of %d pieces on", name, static_cast<int>(on.size()), static_cast<int>(pieces.size()));
    else notifyf("Wearing: %s", name);
}

void ownClothes() {
    const Ped p = me();
    const Dressed* d = dressedNow(p, wornBy(p));
    if (!d) return notifyf("This is your own look");
    if (!outfitApply(p, d->own)) return notifyf("The game didn't take it, try again in a moment");
    for (const VhWornKey& w : wornBy(p))  // what the game left of the outfit
        if (pieceIn(d->put, w.item) && !has(d->ownItems, w.item)) pedWornRemove(p, w.item);
    outfitRelease(d->own);
    g_dressed.erase(g_dressed.begin() + (d - g_dressed.data()));
    notifyf("Your own look is back");
}

struct Closet {
    const outfits::Outfit* list;
    int count;
};
Closet closetOf(bool man) {
    return man ? Closet{outfits::kJason, static_cast<int>(std::size(outfits::kJason))} : Closet{outfits::kLucia, static_cast<int>(std::size(outfits::kLucia))};
}
bool myCloset(Closet* out) {
    uint8_t shape[4];
    const int body = bodyOf(wornBy(me()), shape);
    if (body < 0) return notifyf("Your look can't be changed now"), false;
    *out = closetOf(body == 1);
    return true;
}

int randomBelow(int n) {
    static uint64_t seed = GetTickCount64() * 2654435761u | 1;
    seed ^= seed << 13, seed ^= seed >> 7, seed ^= seed << 17;
    return static_cast<int>(seed % static_cast<uint64_t>(n));
}

void wearOutfit(const outfits::Outfit& o, bool man) {
    uint8_t shape[4];
    const int body = bodyOf(wornBy(me()), shape);
    if (body >= 0 && (body == 1) != man) return notifyf(man ? "This one only fits Jason" : "This one only fits Lucia");
    wear({o.pieces, o.pieces + o.count}, o.name);
}

// Any outfit for this character, or one of a style; not the same one twice in a row
void randomOutfit(int styles) {
    Closet c;
    if (!myCloset(&c)) return;
    static const outfits::Outfit* last;
    std::vector<const outfits::Outfit*> from;
    for (int i = 0; i < c.count; i++)
        if ((c.list[i].styles & styles) && &c.list[i] != last) from.push_back(&c.list[i]);
    if (from.empty()) return notifyf("No outfit in this style");
    last = from[static_cast<size_t>(randomBelow(static_cast<int>(from.size())))];
    wear({last->pieces, last->pieces + last->count}, last->name);
}

// The top, the trousers, the shoes and the extras, each from any outfit that has them
void mixAndMatch() {
    Closet c;
    if (!myCloset(&c)) return;
    std::vector<outfits::Piece> mix;
    for (const std::vector<Place>& part : std::vector<std::vector<Place>>{{Place::Top, Place::Outer}, {Place::Legs}, {Place::Feet, Place::Socks},
                                                                          {Place::Hat}, {Place::Glasses}, {Place::Neck, Place::Wrist, Place::Ring}}) {
        std::vector<const outfits::Outfit*> from;
        for (int i = 0; i < c.count; i++)
            if (std::any_of(c.list[i].pieces, c.list[i].pieces + c.list[i].count, [&](const outfits::Piece& x) { return x.place == part[0]; }))
                from.push_back(&c.list[i]);
        if (from.empty()) continue;
        const outfits::Outfit& o = *from[static_cast<size_t>(randomBelow(static_cast<int>(from.size())))];
        for (int i = 0; i < o.count; i++)
            if (std::find(part.begin(), part.end(), o.pieces[i].place) != part.end()) mix.push_back(o.pieces[i]);
    }
    wear(mix, "a new mix");
}

// Anything from the game's whole catalogue. The basics always, the rest now and then, so it still looks like an outfit.
void randomFromAll() {
    uint8_t shape[4];
    const int body = bodyOf(wornBy(me()), shape);
    if (body < 0) return notifyf("Your look can't be changed now");
    const outfits::Rail* rails = body == 1 ? outfits::kJasonRails : outfits::kLuciaRails;
    const size_t count = body == 1 ? std::size(outfits::kJasonRails) : std::size(outfits::kLuciaRails);
    const bool dress = body == 0 && randomBelow(6) == 0;
    std::vector<outfits::Piece> look;
    for (size_t i = 0; i < count; i++) {
        const outfits::Rail& r = rails[i];
        int percent = 35;
        switch (r.place) {
        case Place::Top: case Place::Legs: percent = dress ? 0 : 100; break;
        case Place::Outer: percent = dress ? 0 : 25; break;
        case Place::Dress: percent = dress ? 100 : 0; break;
        case Place::Feet: percent = 100; break;
        default: break;
        }
        if (randomBelow(100) < percent) look.push_back({r.place, r.items[randomBelow(r.count)]});
    }
    wear(look, "a random look");
}

// ---- Hair and beard -------------------------------------------------------
// A color only shows in a look that is built as a whole, so the look is kept and put on again; what that drops goes back on.
void rebuildLook(Ped p) {
    const std::vector<VhWornKey> before = wornBy(p);
    const uint32_t look = outfitSave(p);
    if (!look) return;
    const bool built = outfitApply(p, look) != FALSE;
    outfitRelease(look);
    if (!built) return;
    WAIT(300);
    const std::vector<VhWornKey> after = wornBy(p);
    for (const VhWornKey& w : before)
        if (w.hasKey && std::none_of(after.begin(), after.end(), [&](const VhWornKey& x) { return x.item == w.item; })) pedWornEquip(p, w.key);
}

// Puts ITEMS on as the one thing in PLACE. The old one comes off after, so nobody is bald when a piece doesn't load.
bool groom(Place place, const std::vector<uint32_t>& items) {
    const Ped p = me();
    const std::vector<VhWornKey> before = wornBy(p);
    uint8_t shape[4];
    Dressed* d = startChange(p, before, shape);
    if (!d) return false;
    std::vector<uint32_t> old, added;
    for (const VhWornKey& w : before) old.push_back(w.item);
    for (const uint32_t item : items) {
        if (equip(p, *d, {place, item}, shape)) {
            if (!has(old, item)) added.push_back(item);
            continue;
        }
        for (const uint32_t x : added) pedWornRemove(p, x);  // half a beard is another beard
        forgetGone(*d);
        return notifyf("The game didn't load it, try again"), false;
    }
    for (const VhWornKey& w : wornBy(p))
        if (!has(items, w.item) && has(old, w.item) && inPlace(w.category, place)) pedWornRemove(p, w.item);
    forgetGone(*d);
    return true;
}

bool isMan(bool man) {
    uint8_t shape[4];
    const int body = bodyOf(wornBy(me()), shape);
    if (body < 0) return notifyf("Your look can't be changed now"), false;
    if ((body == 1) != man) return notifyf(man ? "This one only fits Jason" : "This one only fits Lucia"), false;
    return true;
}
bool wearsIn(Place place) {
    const std::vector<VhWornKey> worn = wornBy(me());
    return std::any_of(worn.begin(), worn.end(), [&](const VhWornKey& w) { return inPlace(w.category, place); });
}

void wearHair(const hair::Style& h, bool man) {
    if (!isMan(man) || !groom(Place::Hair, {h.item})) return;
    if (wearsIn(Place::HairColor)) rebuildLook(me());
    notifyf("Hair: %s", h.name);
}

// Colors are made for the hairstyles in the lists; the one the story gave may keep its own
void wearHairColor(const hair::Style& c) {
    const std::vector<VhWornKey> worn = wornBy(me());
    const auto listed = [](uint32_t item) {
        const auto is = [&](const hair::Style& h) { return h.item == item; };
        return std::any_of(std::begin(hair::kJasonHair), std::end(hair::kJasonHair), is) ||
               std::any_of(std::begin(hair::kLuciaHair), std::end(hair::kLuciaHair), is);
    };
    const bool shows = std::any_of(worn.begin(), worn.end(), [&](const VhWornKey& w) { return listed(w.item); });
    if (!groom(Place::HairColor, {c.item})) return;
    rebuildLook(me());
    notifyf(shows ? "Hair color: %s" : "%s is on. If it doesn't show, pick a hairstyle first", c.name);
}

void randomHair() {
    uint8_t shape[4];
    const int body = bodyOf(wornBy(me()), shape);
    if (body < 0) return notifyf("Your look can't be changed now");
    const hair::Style& h = body == 1 ? hair::kJasonHair[randomBelow(static_cast<int>(std::size(hair::kJasonHair)))]
                                     : hair::kLuciaHair[randomBelow(static_cast<int>(std::size(hair::kLuciaHair)))];
    const hair::Style& c = hair::kHairColors[randomBelow(static_cast<int>(std::size(hair::kHairColors)))];
    if (!groom(Place::Hair, {h.item})) return;
    const bool colored = groom(Place::HairColor, {c.item});
    rebuildLook(me());
    notifyf(colored ? "Hair: %s, %s" : "Hair: %s", h.name, c.name);
}

std::vector<uint32_t> beardOn(Ped p) {
    std::vector<uint32_t> v;
    for (const VhWornKey& w : wornBy(p))
        if (inPlace(w.category, Place::Beard)) v.push_back(w.item);
    std::sort(v.begin(), v.end());
    return v;
}

// The pieces the game makes ITEM of, read off a hidden person of the player's model (see barber.h). Empty when it can't.
std::vector<uint32_t> beardPieces(uint32_t item) {
    static std::map<std::pair<uint64_t, uint32_t>, std::vector<uint32_t>> known;
    const Ped p = me();
    const uint64_t model = vh::invoke<uint64_t>(0x6DEF2C9A2589560Cull, p);  // GET_ENTITY_MODEL
    if (const auto k = known.find({model, item}); k != known.end()) return k->second;
    Vector3 at = ENTITY::GET_ENTITY_COORDS(p, FALSE);
    at.z -= 25;
    Ped h;
    if (!spawnPed(model, at, ENTITY::GET_ENTITY_HEADING(p), &h) || !ENTITY::DOES_ENTITY_EXIST(h)) return {};
    ENTITY::SET_ENTITY_AS_MISSION_ENTITY(h, TRUE, TRUE);
    ENTITY::SET_ENTITY_VISIBLE(h, FALSE);
    ENTITY::SET_ENTITY_COLLISION(h, FALSE, FALSE, FALSE);
    ENTITY::SET_ENTITY_INVINCIBLE(h, TRUE);
    ENTITY::FREEZE_ENTITY_POSITION(h, TRUE);

    std::vector<uint32_t> found;
    const auto dressed = [&](const std::vector<uint32_t>& from) {  // done when it has changed and then stayed the same
        if (!barber::dress(h, item)) return;
        std::vector<uint32_t> last;
        int still = 0;
        for (int i = 0; i < 40 && ENTITY::DOES_ENTITY_EXIST(h); i++) {
            WAIT(100);
            ENTITY::SET_ENTITY_VISIBLE(h, FALSE);
            const std::vector<uint32_t> now = beardOn(h);
            still = !now.empty() && now != from && now == last ? still + 1 : 0;
            last = now;
            if (still >= 4) return void(found = now);
        }
    };
    const std::vector<uint32_t> own = beardOn(h);
    dressed(own);
    if (found.empty() && !own.empty() && ENTITY::DOES_ENTITY_EXIST(h)) {  // or it is the beard this model already has
        for (const uint32_t x : own) pedWornRemove(h, x);
        if (beardOn(h).empty()) dressed({});
    }
    if (ENTITY::DOES_ENTITY_EXIST(h)) {
        Ped ref = h;  // the native clears it
        PED::DELETE_PED(reinterpret_cast<Any>(&ref));
    }
    if (!found.empty()) known[{model, item}] = found;
    return found;
}

void wearBeard(const hair::Style& b) {
    if (!isMan(true)) return;
    if (!barber::supported()) return notifyf("Beards need game version 1.0.2.1");
    notifyf("One moment, the barber is at work");
    const std::vector<uint32_t> pieces = beardPieces(b.item);
    if (pieces.empty()) return notifyf("The game didn't make this beard, try again");
    if (!groom(Place::Beard, pieces)) return;
    if (wearsIn(Place::BeardColor)) rebuildLook(me());
    notifyf("Beard: %s", b.name);
}
void shave() {
    if (isMan(true) && groom(Place::Beard, {})) notifyf("Clean shaven");
}
void wearBeardColor(const hair::Style& c) {
    if (!isMan(true) || !groom(Place::BeardColor, {c.item})) return;
    rebuildLook(me());
    notifyf("Beard color: %s", c.name);
}

// ---- Vehicles -------------------------------------------------------------
// Cars with an icon on the map that goes where they go
struct Tracked {
    Vehicle car;
    int marker;
};
std::vector<Tracked> g_tracked;
constexpr size_t kMaxTracked = 10;

bool track(Vehicle v) {
    const int id = mapMarkerAddForEntity(v, VH_MARKER_SAFEHOUSE);  // the style that shows its icon on the minimap too
    if (!id) return false;
    mapMarkerSprite(id, 0x682549AA);  // blip_car
    mapMarkerColour(id, VH_MARKER_COLOUR_LIGHT_BLUE);
    if (g_tracked.size() >= kMaxTracked) mapMarkerRemove(g_tracked.front().marker), g_tracked.erase(g_tracked.begin());
    g_tracked.push_back({v, id});
    return true;
}

void trackOrStop(Vehicle v) {
    for (size_t i = 0; i < g_tracked.size(); i++)
        if (g_tracked[i].car == v) {
            mapMarkerRemove(g_tracked[i].marker);
            g_tracked.erase(g_tracked.begin() + static_cast<std::ptrdiff_t>(i));
            return notifyf("Tracker removed");
        }
    notifyf(track(v) ? "Tracker on the map" : "The game made no tracker");
}

void untrackAll() {
    for (const Tracked& t : g_tracked) mapMarkerRemove(t.marker);
    g_tracked.clear();
    notifyf("All trackers removed");
}

void dropLostTrackers() {  // a marker stays behind when its car is gone
    for (size_t i = g_tracked.size(); i-- > 0;)
        if (!ENTITY::DOES_ENTITY_EXIST(g_tracked[i].car)) {
            mapMarkerRemove(g_tracked[i].marker);
            g_tracked.erase(g_tracked.begin() + static_cast<std::ptrdiff_t>(i));
        }
}

// The list has the game's model names ("bison1800"): "Bison 1800" reads better
std::string vehicleName(const SpawnModel& m) {
    std::string s = m.label();
    const size_t digit = s.find_first_of("0123456789");
    const size_t letters = digit == std::string::npos ? s.size() : digit;
    const auto upper = [&s](size_t i) { if (s[i] >= 'a' && s[i] <= 'z') s[i] -= 'a' - 'A'; };
    for (const char* abbreviation : {"apc", "bmx", "dzy", "fcr", "fr", "mb"})
        if (s.compare(0, letters, abbreviation) == 0)
            for (size_t i = 0; i < letters; i++) upper(i);
    upper(0);
    if (letters > 0 && letters < s.size()) s.insert(letters, " ");
    return s;
}

std::string groupName(const std::string& title) {
    if (title == "Flyers") return "Planes and helicopters";
    if (title == "Bicycles-scooters-mobility") return "Bicycles and scooters";
    for (const char* kind : {"Cars ", "Boats "})
        if (const size_t n = strlen(kind); title.compare(0, n, kind) == 0) return title.substr(0, n - 1) + ": " + title.substr(n);
    return title;
}

// The cars people in the story ask for. MODEL is the name in the spawn list.
struct Wanted {
    const char *name, *model;
};
constexpr Wanted kRandy[] = {
    {"Granforma Zorrusso", "zorrusso"}, {"Pegassi Vitello", "vitello"}, {"'96 Infernus", "infernus2"}, {"Pegassi Tempesta", "tempesta"},
    {"Gauntlet Hellfire", "gauntlet4"}, {"Coquette D10", "coquette4"}, {"Piccia Furia", "furia"}, {"Ascot Paragon", "paragon"},
    {"Bravado Banshee", "banshee"}, {"Grotti Itali RSX", "italirsx"}, {"Windsor Drop", "windsor2"}, {"Pegassi Toros", "toros"},
    {"Ocelot Jugular", "jugular"}, {"Pfister Growler", "growler"}, {"Baller ST-D", "baller8"}, {"Benefactor Dubsta", "dubsta"},
    {"Buckingham Jubilee", "jubilee"}, {"Grotti Carbonizzare", "carbonizzare"}, {"Pfister Neon", "neon"}, {"Ubermacht Cypher", "cypher"},
    {"Mamba GT", "mambagt"}, {"Truffade Thrax", "thrax"}};
constexpr Wanted kWyman[] = {
    {"'67 Transgressor", "transgressor"}, {"'70 Riata", "riataclassic"}, {"'64 Mamba GT", "mambagt"}, {"Reynolds Kit Car", "wymankitcar"}, {"'72 Deviant", "deviant"}};
constexpr Wanted kMoses[] = {
    {"'82 Canis Crawler", "crawler"}, {"Yosemite 1500", "yosemite1500"}, {"'85 Karin Futo", "futo"}, {"'95 Annis Hellion", "hellion"},
    {"BF '77 Bandito", "bandito"}, {"'74 Declasse Vamos", "vamos"}, {"Western Nightblade", "nightblade2"}};

const SpawnModel* modelNamed(const char* name) {
    for (int g = 0; g < kVehicles.count; g++)
        for (int i = 0; i < kVehicles.groups[g].count; i++)
            if (!strcmp(kVehicles.groups[g].models[i].name, name)) return &kVehicles.groups[g].models[i];
    return nullptr;
}

void spawnCar(const SpawnModel& m, const std::string& name) {
    const Entity from = mover();
    const Vector3 at = ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(from, vec(0, 6.f, 0.5f));
    Vehicle v{};
    if (!spawnVehicle(m.key, at, ENTITY::GET_ENTITY_HEADING(from), &v))
        return notifyf("The game refused %s (see ViceHook.log)", name.c_str());
    if (S.trackSpawned) track(v);
    if (S.enterSpawned) PED::SET_PED_INTO_VEHICLE(me(), v, -1);
    notifyf("Spawned %s", name.c_str());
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
    const char* help = "Enter: select    Backspace: back";  // one line at the foot of the menu while selected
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
    const auto fill = [](Filled (*f)()) { return [f] { notifyf("%s", f().text.c_str()); }; };
    const int fillPage = addPage("Fill up", {
        with("Health and all of the below", action("Fill everything", fillEverything)),
        with("Up to 5, the most you can carry", action("Fill Zombix", fill(fillZombix))),
        with("Up to 3, the most you can carry", action("Fill adrenaline", fill(fillAdrenaline))),
        with("For every gun you have", action("Fill ammo", fill(fillAmmo))),
        with("Wear body armor first", action("Fill armor", fill(fillArmor))),
        with("The bar that slows time down", action("Fill focus", fill(fillFocus))),
    });
    const struct {
        const char *name, *help;
        int style;
    } styles[] = {
        {"Casual", "For every day", outfits::Casual}, {"Sporty", "Jerseys, joggers and sneakers", outfits::Sporty},
        {"Street", "Baggy, racing jackets, hoodies", outfits::Street}, {"Luxury", "Suits, silk and heels", outfits::Luxury},
        {"Night out", "For the clubs of Vice City", outfits::NightOut}, {"Western", "Cowboy hats and boots", outfits::Western},
        {"Tactical", "Body armor, cargos and masks", outfits::Tactical}, {"Rock and biker", "Leather, denim and boots", outfits::Rock},
        {"Summer", "Hawaiian shirts and shorts", outfits::Summer}};
    std::vector<Item> byStyle;
    for (const auto& s : styles) byStyle.push_back(with(s.help, action(s.name, [style = s.style] { randomOutfit(style); })));
    std::vector<Item> clothes{
        with("From the top fits on gtafits.com", action("Random GTA Fits", [] { randomOutfit(~0); })),
        with("Casual, sporty, street, luxury...", link("Random by style", addPage("Random by style", byStyle))),
        with("Top, legs and shoes from all outfits", action("Mix and match", mixAndMatch)),
        with("Anything from the game's clothes", action("Random from all clothes", randomFromAll)),
        with("Your clothes and hair as they were", action("My own look", ownClothes)),
    };
    for (const bool man : {true, false}) {
        const Closet c = closetOf(man);
        std::vector<Item> list;
        for (int i = 0; i < c.count; i++) {
            const outfits::Outfit& o = c.list[i];
            list.push_back(with(o.by, action(o.name, [&o, man] { wearOutfit(o, man); })));
        }
        const char* title = man ? "Jason's outfits" : "Lucia's outfits";
        clothes.push_back(with("Pick one yourself", link(title, addPage(title, list))));
    }
    const int clothesPage = addPage("Clothes", clothes);

    const auto hairList = [](const char* title, const hair::Style* list, size_t count, std::function<void(const hair::Style&)> pick, std::vector<Item> first = {}) {
        for (size_t i = 0; i < count; i++) first.push_back(action(list[i].name, [pick, &h = list[i]] { pick(h); }));
        return link(title, addPage(title, first));
    };
    const int hairPage = addPage("Hair and beard", {
        with("A new hairstyle and color", action("Random hair", randomHair)),
        with("Pick one yourself", hairList("Jason's hairstyles", hair::kJasonHair, std::size(hair::kJasonHair), [](const hair::Style& h) { wearHair(h, true); })),
        with("Pick one yourself", hairList("Lucia's hairstyles", hair::kLuciaHair, std::size(hair::kLuciaHair), [](const hair::Style& h) { wearHair(h, false); })),
        with("Pick a hairstyle first", hairList("Hair color", hair::kHairColors, std::size(hair::kHairColors), wearHairColor)),
        with("Only for Jason", hairList("Beard", hair::kBeards, std::size(hair::kBeards), wearBeard, {action("Clean shaven", shave)})),
        with("Pick a beard first", hairList("Beard color", hair::kBeardColors, std::size(hair::kBeardColors), wearBeardColor)),
        with("Your clothes and hair as they were", action("My own look", ownClothes)),
    });
    return addPage("Player", {
        with("Nothing can hurt you", toggle("God mode", &S.god, [](bool on) { setGod(me(), on); })),
        with("Full health and energy", action("Heal", heal)),
        with("Zombix, adrenaline, ammo, armor", link("Fill up", fillPage)),
        with("Random outfits, or pick one", link("Clothes", clothesPage)),
        with("Hairstyles, beards and their colors", link("Hair and beard", hairPage)),
        with("The police ignore you", toggle("Never wanted", &S.neverWanted, setNeverWanted)),
        with("Pick 0 to 6 stars, then press Enter", wanted),
        with("No search area after the stars", toggle("No police heat", &S.noHeat, [](bool on) { if (on) clearHeat(); })),
        with("Wallet first, then the bank", action("Add $50,000", addCash)),
        with("From the wallet only, not the bank", action("Remove $50,000", removeCash)),
        with("Jump much higher", toggle("Super jump", &S.superJump)),
        with("Run twice as fast", toggle("Fast run", &S.fastRun, [](bool on) { if (!on) PED::SET_PED_MOVE_RATE_OVERRIDE(me(), 1.0f); })),
        with("Sprint and swim without getting tired", toggle("Unlimited stamina", &S.stamina)),
        with("Slow time down for as long as you like", toggle("Unlimited focus", &S.focus, [](bool on) { if (on) chargeFocus(me()); })),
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
    std::vector<Item> groups{with("Sit in it as soon as it appears", toggle("Enter spawned vehicle", &S.enterSpawned)),
                             with("A car icon on the map follows it", toggle("Tracker on spawned cars", &S.trackSpawned))};
    const auto wanted = [](const char* title, const Wanted* list, size_t count) {
        std::vector<Item> cars;
        for (size_t i = 0; i < count; i++)
            if (const SpawnModel* m = modelNamed(list[i].model)) cars.push_back(action(list[i].name, [m, name = list[i].name] { spawnCar(*m, name); }));
        return link(title, addPage(title, cars));
    };
    const int wantedPage = addPage("Wanted cars", {
        with("All 22 cars on his board", wanted("Randy's wish list", kRandy, std::size(kRandy))),
        with("The 5 classics he rebuilds", wanted("Wyman's classics", kWyman, std::size(kWyman))),
        with("All 7 on his list", wanted("Moses's list", kMoses, std::size(kMoses))),
    });
    for (const bool wantCars : {true, false}) {  // the cars first, then the rest
        for (int g = 0; g < kVehicles.count; g++) {
            const SpawnGroup& group = kVehicles.groups[g];
            const std::string title = groupName(group.title);
            if ((title.compare(0, 5, "Cars:") == 0) != wantCars) continue;
            std::vector<Item> models;
            for (int i = 0; i < group.count; i++) {
                const SpawnModel& m = group.models[i];
                models.push_back(action(vehicleName(m), [&m] { spawnCar(m, vehicleName(m)); }));
            }
            groups.push_back(link(title, addPage(title, models)));
        }
    }
    const int spawnPage = addPage("Spawn vehicle", groups);
    return addPage("Vehicle", {
        with("Every vehicle, by type", link("Spawn vehicle", spawnPage)),
        with("Randy's, Wyman's and Moses's lists", link("Wanted cars", wantedPage)),
        with("Your car on the map, on or off", action("Track this car", onVehicle(trackOrStop))),
        with("Take all car icons off the map", action("Remove all trackers", untrackAll)),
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
        with("Move the clock forward", action("One hour later", [] { addHours(1); })),
        with("Move the clock back", action("One hour earlier", [] { addHours(-1); })),
        with("Turn slow motion off", action("Normal speed", [] { MISC::SET_TIME_SCALE(1.0f); notifyf("Normal speed"); })),
        with("Everything moves slower", action("Slow motion", [] { MISC::SET_TIME_SCALE(0.4f); notifyf("Slow motion"); })),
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

// The key that opens the menu: F4, or the one in NeonTrainer.ini beside the plugin, as some launchers use F4 themselves
HMODULE g_module;
DWORD g_openKey = VK_F4;
std::string g_openName = "F4";

void readOpenKey() {
    wchar_t path[1024], text[32];
    const DWORD n = GetModuleFileNameW(g_module, path, 1024);
    wchar_t* dot = n && n < 1020 ? wcsrchr(path, L'.') : nullptr;
    if (!dot) return;
    wcscpy_s(dot, static_cast<size_t>(path + 1024 - dot), L".ini");
    GetPrivateProfileStringW(L"NeonTrainer", L"key", L"F4", text, 32, path);
    const struct {
        const wchar_t* name;
        DWORD key;
    } named[] = {  // not Insert: ViceHook reloads the plugins with it
        {L"Delete", VK_DELETE}, {L"Home", VK_HOME}, {L"End", VK_END}, {L"PageUp", VK_PRIOR}, {L"PageDown", VK_NEXT}};
    DWORD key = 0;
    for (const auto& k : named)
        if (!_wcsicmp(text, k.name)) key = k.key;
    if (const int f = text[0] == L'F' || text[0] == L'f' ? _wtoi(text + 1) : 0; f >= 1 && f <= 12) key = VK_F1 + static_cast<DWORD>(f) - 1;
    if (!key) return notifyf("NeonTrainer.ini: unknown key, using F4");
    g_openKey = key;
    g_openName.clear();
    for (const wchar_t* c = text; *c; c++) g_openName += static_cast<char>(*c);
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
    for (size_t at = 0; at < g_keys.size(); at++) {  // by index: a press can come in meanwhile
        const DWORD k = g_keys[at];
        if (k == g_openKey) {
            if (g_path.empty()) g_path = {g_root};
            else g_path.clear();
            continue;
        }
        const Nav n = navOf(k);
        navigate(n);
        if (n == UP || n == DOWN || n == PAGE_UP || n == PAGE_DOWN) g_heldKey = k, g_repeatAt = GetTickCount64() + 400;
    }
    g_keys.clear();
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
    static uint64_t shown;
    static ULONGLONG nextAspect;
    if (g_path.empty()) return;
    if (const ULONGLONG t = GetTickCount64(); t >= nextAspect) readAspect(), nextAspect = t + 500;
    const Page& p = g_pages[g_path.back()];
    uint64_t now = 14695981039346656037ull;  // FNV-1a of all that the picture depends on
    const auto mix = [&now](int v) { now = (now ^ static_cast<uint32_t>(v)) * 1099511628211ull; };
    mix(g_path.back()), mix(p.selected), mix(g_busy), mix(static_cast<int>(g_aspect * 10000));
    for (const Item& i : p.items)
        if (i.toggle || i.stars) mix(i.toggle ? *i.toggle : *i.stars);
    if (layer <= 0 || now != shown) {
        layer = layerBegin(std::max(layer, 0));
        paint(p);  // straight to the frame when there is no layer
        if (layer <= 0) return;
        layerEnd();
        shown = now;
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
        if (keyIsDown(VK_NUMPAD9)) {  // by time, not by frame: the same push at any frame rate
            const float speed = ENTITY::GET_ENTITY_SPEED(v), gain = 36.f * std::clamp(MISC::GET_FRAME_TIME(), 0.f, 0.1f);
            if (speed < 90.f) VEHICLE::SET_VEHICLE_FORWARD_SPEED(v, std::min(speed + gain, 90.f), FALSE);
        }
        if (keyIsDown(VK_NUMPAD3)) VEHICLE::SET_VEHICLE_FORWARD_SPEED(v, 0.f, FALSE);
    }

    // The game's scripts set these back now and then
    if (GetTickCount64() - lastSlow < 500) return;
    lastSlow = GetTickCount64();
    dropLostTrackers();
    if (S.noHeat || S.neverWanted) clearHeat();
    if (S.god) setGod(p, true);
    if (S.neverWanted) PLAYER::SET_MAX_WANTED_LEVEL(0);
    if (S.noRagdoll) PED::SET_PED_CAN_RAGDOLL(p, FALSE);
    if (S.invisible) ENTITY::SET_ENTITY_VISIBLE(p, FALSE);
    if (S.stamina) PED::_RESTORE_PED_STAMINA(p, 100.f);
    if (S.focus) chargeFocus(p);
    if (S.infAmmo) WEAPON::SET_PED_INFINITE_AMMO_CLIP(p, TRUE);
    if (S.vehGod && v.valid()) {
        ENTITY::SET_ENTITY_INVINCIBLE(v, TRUE);
        VEHICLE::SET_VEHICLE_CAN_BE_VISIBLY_DAMAGED(v, FALSE);
        VEHICLE::SET_VEHICLE_TYRES_CAN_BURST(v, FALSE);
    }
}

void scriptMain() {
    readOpenKey();
    buildMenu();
    keyboardHandlerRegister(onKey);
    notifyf("Neon Trainer loaded: %s", g_openName.c_str());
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
        g_module = module;
        scriptRegister(module, scriptMain);
        scriptRegisterAdditionalThread(module, actionMain);
    } else if (reason == DLL_PROCESS_DETACH) {
        keyboardHandlerUnregister(onKey);
        scriptUnregister(module);
    }
    return TRUE;
}
