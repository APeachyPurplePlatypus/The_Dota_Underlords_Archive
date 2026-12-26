#pragma once
// The battle pass data several panels share (moved out of work/src/client.dll/batch38_115930.cpp).
// src: function-local static client.dll:0x1199540 (guard 0x1199530, atexit destructor 0xc773f0), built by whichever of
//      0x945c0, 0x94680, 0x9e9c0, 0xa8a10 and 0x115930 runs first
#include <stdint.h>

#include "client_panorama_uievent_factories_ext.h" // EventID_t

// src: guess - tree/map inside BattlepassLevel static cache (dtor client.dll:0xc773f0)
struct BattlepassLess_t {
    uint8_t m_bUnused;
    BattlepassLess_t() {}
    bool operator()(const uint64_t& a, const uint64_t& b) const { return a < b; }
};

struct BattlepassCacheTree_t {
    BattlepassLess_t m_LessFunc; // +0x00
    void* m_pMemory;             // +0x08
    uint64_t m_nAllocAndGrow;    // +0x10
    int32_t m_Root;              // +0x18
    int32_t m_NumElements;       // +0x1c
    int32_t m_FirstFree;         // +0x20
    int32_t m_LastAlloc;         // +0x24
    void* m_pElements;           // +0x28

    BattlepassCacheTree_t(const BattlepassLess_t& less = BattlepassLess_t())
        : m_LessFunc(less),
          m_pMemory(nullptr),
          m_nAllocAndGrow(0),
          m_Root(-1),
          m_NumElements(0),
          m_FirstFree(-1),
          m_LastAlloc(-1),
          m_pElements(nullptr) {
        m_pElements = m_pMemory;
    }
    ~BattlepassCacheTree_t();
};
static_assert(sizeof(BattlepassCacheTree_t) == 0x30, "BattlepassCacheTree_t size");

struct BattlepassCacheObj_t {
    void* m_pData;                // +0x00
    EventID_t m_nEventID;         // +0x08 guess: name (0xa8a10 compares it with the argument of the event "DACEventDataUpdated")
    BattlepassCacheTree_t m_Tree; // +0x10

    BattlepassCacheObj_t() : m_pData(nullptr), m_nEventID(), m_Tree() {}
    ~BattlepassCacheObj_t();
};
static_assert(sizeof(BattlepassCacheObj_t) == 0x40, "BattlepassCacheObj_t size");

// guess: name
inline BattlepassCacheObj_t& GetBattlepassCache() {
    static BattlepassCacheObj_t s_Cache;
    return s_Cache;
}
