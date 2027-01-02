// The pieces a beard is made of.
//
// A beard in the game's list is the barber's item, not something a character can wear: when the game dresses someone in
// it, it puts up to five pieces on instead (beard, mustache, chin, chops, stubble), and only the game knows which. So a
// hidden person of the same model is dressed in the item by the game's own code, and the pieces are read off them.
//
// The method, the addresses and the bytes are from Kerosene's src/wardrobe.cpp and src/metaped.cpp (MIT, Copyright (c)
// 2026 ACDevkit and the Kerosene contributors, https://github.com/ACDevkit/Kerosene): see third_party/kerosene/LICENSE.
// As in items.h they are for one game build, Xbox Series 1.0.2.1: nothing is called unless the bytes are the expected
// ones, and a fault switches this off until the game restarts.
#pragma once
#include "items.h"

namespace barber {

namespace detail {
using items::detail::at;
using items::detail::g_base;
using items::detail::read;

enum Rva : uint64_t {
    kNewLook = 0x01AD8D40,   // (uint32* look, uint8* created, uint8 type 2)
    kAttach = 0x01AD8A60,    // uint8 (ped*, uint32 look)
    kFill = 0x02772770,      // (uint32 look, ped*, const uint32 item[2], 0, 0, 0)
    kBuild = 0x027993D0,     // uint8 (uint32 look, uint8 1, Delegate* built, Delegate* failed)
    kBuilt = 0x0384FD20,     // the game's own end of a build: puts the look on the ped and frees it
    kCopy20 = 0x02FA9450,
    kFailed = 0x02799220,    // frees the look
    kCopy4 = 0x013B41F0,
    kNop = 0x00004380,
    kPedPool = 0x0ABB6918,
};

struct Sig {
    uint64_t rva;
    uint32_t size;
    uint8_t bytes[30];
};
constexpr Sig kSigs[] = {
    {kNewLook, 10, {0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x20, 0x48, 0x89, 0xCE}},
    {kAttach, 8, {0x41, 0xB0, 0x02, 0xE9, 0xA8, 0x03, 0x00, 0x00}},
    {kFill, 16, {0x55, 0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x53, 0x48, 0x81, 0xEC, 0xA8}},
    {kBuild, 14, {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x81, 0xEC, 0x98, 0x00, 0x00, 0x00, 0x89, 0xCE}},
    {kBuilt, 29, {0x56, 0x57, 0x48, 0x83, 0xEC, 0x78, 0x44, 0x8B, 0x01, 0x49, 0x81, 0xF8, 0xFF, 0xFF, 0x01,
                  0x00, 0x0F, 0x84, 0xDA, 0x00, 0x00, 0x00, 0x48, 0x8B, 0x15, 0xDB, 0x6B, 0x36, 0x07}},
    {kCopy20, 9, {0x48, 0x85, 0xC9, 0x74, 0x0E, 0x8B, 0x02, 0x89, 0x01}},
    {kFailed, 7, {0x8B, 0x09, 0xE9, 0x99, 0x92, 0xFD, 0xFF}},
    {kCopy4, 10, {0x48, 0x85, 0xC9, 0x74, 0x04, 0x8B, 0x02, 0x89, 0x01, 0xC3}},
    {kNop, 12, {0xC3, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC}},
    {0x00077C55, 20, {0x4C, 0x8B, 0x05, 0xBC, 0xEC, 0xB3, 0x0A, 0x44, 0x89, 0xCA,  // code that reads the ped pool
                      0x81, 0xE2, 0xFF, 0xFF, 0x01, 0x00, 0x4D, 0x8B, 0x50, 0x28}},
};

struct Delegate {
    const void* context;
    uint64_t invoke, copy, destroy;
};
struct BuiltContext {
    uint32_t ped, look;
    uint8_t flag, pad[3];
    uint32_t item[2];
};
static_assert(sizeof(Delegate) == 32 && sizeof(BuiltContext) == 0x14, "the game copies these");

inline bool g_faulted;

inline bool matches() {
    __try {
        for (const Sig& s : kSigs)
            if (memcmp(reinterpret_cast<const void*>(g_base + s.rva), s.bytes, s.size) != 0) return false;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

// Starts dressing WHO in ITEM; the game puts it on some frames later.
inline bool dress(const Ped& who, uint32_t item) {
    __try {
        alignas(16) Ped ref = who;
        const uint64_t ped = at<uint64_t(__fastcall*)(const Ped*)>(items::detail::kPedEntity)(&ref);
        const uint64_t pool = read<uint64_t>(g_base + kPedPool);
        if (!ped || !pool) return false;
        const uint64_t first = read<uint64_t>(pool), flags = read<uint64_t>(pool + 0x28);
        const uint32_t size = read<uint32_t>(pool + 8);
        if (!first || !size || !flags || ped < first) return false;
        const uint32_t slot = static_cast<uint32_t>((ped - first) / size) & 0x1FFFF;
        const uint32_t handle = (read<uint32_t>(flags + slot * 4ull) & 0xFFFE0000u) | slot;

        uint32_t look = 0xFFFFFFFF;
        uint8_t created = 0;
        at<uint64_t(__fastcall*)(uint32_t*, uint8_t*, uint8_t)>(kNewLook)(&look, &created, 2);
        if ((look & 0xFFFF) == 0xFFFF) return false;
        if (!at<uint8_t(__fastcall*)(uint64_t, uint32_t)>(kAttach)(ped, look)) return false;
        const uint32_t pick[2] = {item, 0};
        at<uint64_t(__fastcall*)(uint32_t, uint64_t, const uint32_t*, uint64_t, uint64_t, uint32_t)>(kFill)(look, ped, pick, 0, 0, 0);

        const BuiltContext done{handle, look, 0, {0, 0, 0}, {0, 0}};
        const Delegate built{&done, g_base + kBuilt, g_base + kCopy20, g_base + kNop};
        const Delegate failed{&look, g_base + kFailed, g_base + kCopy4, g_base + kNop};
        return at<uint8_t(__fastcall*)(uint32_t, uint8_t, const Delegate*, const Delegate*)>(kBuild)(look, 1, &built, &failed) != 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        g_faulted = true;
        return false;
    }
}
}  // namespace detail

inline bool supported() {
    static int state = 0;  // 1 yes, -1 no
    if (!state) state = items::detail::supported() && detail::matches() ? 1 : -1;
    return state > 0 && !detail::g_faulted;
}
inline bool dress(const Ped& who, uint32_t item) { return supported() && detail::dress(who, item); }

}  // namespace barber
