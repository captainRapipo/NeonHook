// Puts items into the player's inventory through the game's own purchase transaction, with no price.
//
// ViceHook's giveItem only takes weapons, so this calls the game's code directly. The method, the addresses and the
// bytes are from Kerosene's src/wallet.cpp (MIT, Copyright (c) 2026 ACDevkit and the Kerosene contributors,
// https://github.com/ACDevkit/Kerosene): see third_party/kerosene/LICENSE.
//
// They are for one game build, Xbox Series 1.0.2.1. Nothing is called unless the game is that build and every function
// starts with the expected bytes, and a fault switches this off until the game restarts.
#pragma once
#include "natives.h"

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace items {

enum class Result { Added, NotReady, Unsupported, Refused, Faulted };

namespace detail {
constexpr uint32_t kBuild = 1794606036;  // the PE timestamp of 1.0.2.1
constexpr uint32_t kReason = 0xBC9403C8;  // what the game files the change under; with this one it shows "+ item"
constexpr uint32_t kSlotSize = 0x38;

enum Rva : uint64_t {
    kPedEntity = 0x0526E340,        // entity (const ped reference*)
    kInventoryOf = 0x050AB0D0,      // inventory (uint32 ped handle)
    kReady = 0x00129270,            // uint32 (uint32 id, uint64 storage)
    kNewTransaction = 0x02EC2410,   // tx (query, uint32 reason, uint8 flags, 0)
    kFindSlots = 0x008F8C70,        // uint8 (query, uint32 item, int64 amount, SlotList*, null, null)
    kMakeChange = 0x02EBA520,
    kAddChange = 0x015A4F20,        // void (tx, change*, uint8 flags)
    kFreeChange = 0x00BFE920,       // void (change*)
    kCommit = 0x00DAABA0,           // void (query, uint32* transaction, tx*): the game owns the tx from here
    kFree = 0x04D9C130,             // void (void*)
    kNoTransaction = 0x0AB3CD80,    // uint32: the id for "none"
    kNewItemId = 0x0ABB6900,        // 16 bytes: the id for "a new one"
};

struct Sig {
    uint64_t rva;
    uint8_t bytes[12];
};
constexpr Sig kSigs[] = {
    {kPedEntity, {0x56, 0x48, 0x83, 0xEC, 0x20, 0xE8, 0x86, 0x8F, 0x1C, 0xFB, 0x48, 0x85}},
    {kInventoryOf, {0x48, 0x83, 0xEC, 0x28, 0xE8, 0x17, 0x00, 0x00, 0x00, 0x48, 0x85, 0xC0}},
    {kReady, {0x48, 0x89, 0xD0, 0x48, 0x85, 0xD2, 0x74, 0x0A, 0x89, 0xCA, 0x48, 0x89}},
    {kNewTransaction, {0x48, 0x83, 0xEC, 0x28, 0x89, 0xD0, 0x48, 0x8D, 0x54, 0x24, 0x27, 0x44}},
    {kFindSlots, {0x41, 0x57, 0x41, 0x56, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53, 0x48, 0x81}},
    {kMakeChange, {0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x55, 0x53, 0x48, 0x81, 0xEC, 0x48}},
    {kAddChange, {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x81, 0xEC, 0x18, 0x02, 0x00, 0x00}},
    {kFreeChange, {0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x20, 0x48}},
    {kCommit, {0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x20, 0x48, 0x89, 0xD6, 0x49, 0x8B}},
    {kFree, {0xE9, 0x1B, 0x00, 0x00, 0x00, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC}},
    {0x011FC939, {0x8B, 0x05, 0x41, 0x04, 0x94, 0x09, 0x89, 0x02, 0xC3, 0xCC, 0xCC, 0xCC}},  // mov eax,[kNoTransaction]
    {0x02EC48AE, {0xC5, 0xF8, 0x28, 0x05, 0x4A, 0x20, 0xCF, 0x07, 0x48, 0x8D, 0x4C, 0x24}},  // vmovaps xmm0,[kNewItemId]
};

// The list the slot search fills: it starts on its own four slots and moves to the game's heap when there are more.
struct alignas(16) SlotList {
    uint32_t capacity, count;
    uint8_t* data;
    uint8_t own[4 * kSlotSize];
};
static_assert(offsetof(SlotList, data) == 0x08 && offsetof(SlotList, own) == 0x10, "slot list layout");

inline uint64_t g_base;
inline bool g_faulted;

template <class F>
F at(uint64_t rva) { return reinterpret_cast<F>(g_base + rva); }
template <class T>
T read(uint64_t address) { return *reinterpret_cast<const T*>(address); }

inline bool matches() {
    __try {
        for (const Sig& s : kSigs)
            if (memcmp(reinterpret_cast<const void*>(g_base + s.rva), s.bytes, sizeof(s.bytes)) != 0) return false;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

inline bool supported() {
    static int state = 0;  // 1 yes, -1 no
    if (!state) {
        g_base = reinterpret_cast<uint64_t>(getGameBase());
        state = g_base && getGameVersion() == kBuild && matches() ? 1 : -1;
    }
    return state > 0;
}

// One transaction with COUNT of ITEM in it, one change each.
inline Result commit(const Ped& who, uint32_t item, int count) {
    __try {
        alignas(16) Ped ref = who;
        const uint64_t entity = at<uint64_t(__fastcall*)(const Ped*)>(kPedEntity)(&ref);
        const uint32_t handle = entity ? read<uint32_t>(entity + 0x9C) : 0;
        const uint64_t inventory = handle ? at<uint64_t(__fastcall*)(uint32_t)>(kInventoryOf)(handle) : 0;
        const uint64_t query = inventory ? read<uint64_t>(inventory + 0x198) : 0;
        if (!query) return Result::NotReady;
        if (!at<uint32_t(__fastcall*)(uint32_t, uint64_t)>(kReady)(read<uint32_t>(inventory + 0x0C), read<uint64_t>(inventory + 0x10)))
            return Result::NotReady;

        const uint32_t none = read<uint32_t>(g_base + kNoTransaction);
        uint32_t transaction = none;
        uint64_t tx = at<uint64_t(__fastcall*)(uint64_t, uint32_t, uint8_t, uint32_t)>(kNewTransaction)(query, kReason, 0, 0);
        if (!tx) return Result::Refused;
        for (int i = 0; i < count; i++) {
            SlotList slots;
            slots.capacity = 4, slots.count = 0, slots.data = slots.own;
            const bool found = at<uint8_t(__fastcall*)(uint64_t, uint32_t, int64_t, SlotList*, void*, void*)>(kFindSlots)(
                                   query, item, 1, &slots, nullptr, nullptr) != 0;
            alignas(16) uint8_t slot[kSlotSize] = {};
            uint32_t slotId = 0;
            for (uint32_t k = 0; found && slots.data && k < slots.count && k < 8 && !slotId; k++) {
                const uint64_t s = reinterpret_cast<uint64_t>(slots.data) + k * kSlotSize;
                if (!read<uint64_t>(s) || !read<uint64_t>(s + 8)) continue;
                slotId = read<uint32_t>(s + 0x30);
                memcpy(slot, reinterpret_cast<const void*>(s), kSlotSize);
            }
            if (slots.data && slots.data != slots.own) at<void(__fastcall*)(void*)>(kFree)(slots.data);
            if (!slotId) break;  // no room for it
            alignas(16) uint8_t change[0x200] = {};
            alignas(16) uint8_t id[16];
            memcpy(id, reinterpret_cast<const void*>(g_base + kNewItemId), sizeof(id));
            at<void(__fastcall*)(void*, uint32_t, int64_t, const uint8_t*, uint32_t, uint8_t, uint32_t, const uint8_t*, uint64_t, uint8_t)>(
                kMakeChange)(change, item, 1, slot, slotId, 0, kReason, id, 0, 1);
            at<void(__fastcall*)(uint64_t, void*, uint8_t)>(kAddChange)(tx, change, 0);
            at<void(__fastcall*)(void*)>(kFreeChange)(change);
        }
        if (read<uint32_t>(tx + 0x16C))  // how many changes it holds
            at<void(__fastcall*)(uint64_t, uint32_t*, uint64_t*)>(kCommit)(query, &transaction, &tx);
        else
            (*reinterpret_cast<void(__fastcall***)(uint64_t, uint32_t)>(tx))[3](tx, 1);
        return transaction != none ? Result::Added : Result::Refused;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        g_faulted = true;
        return Result::Faulted;
    }
}
}  // namespace detail

inline Result add(const Ped& who, uint32_t item, int count) {
    if (detail::g_faulted) return Result::Faulted;
    if (!detail::supported()) return Result::Unsupported;
    return detail::commit(who, item, count);
}

}  // namespace items
