#pragma once
// src: RTTI (.?AVCScenePrecacheSystem@@, .?AVCCombatCharVisCache@@, .?AVIGameSystem@@ in server.dll & client.dll);
//      imp:tier0.dll!g_pMemAlloc; disasm server.dll:0x6eaae0/client.dll:0x5de470 & server.dll:0x7c3d80/client.dll:0x7a61a0 (126 B x4 = 504 B).
// Canonical Source 2 CScenePrecacheSystem & CCombatCharVisCache header (reads frozen entity_common.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "entity_common.h"
#include "tier1/utlrbtree.h"

struct OrderedSetMem_t {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    ~OrderedSetMem_t() {
        if ((m_nGrowSize & 0xc0000000u) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};
static_assert(sizeof(OrderedSetMem_t) == 0x10, "OrderedSetMem_t size");

template <typename T, typename I = uint16_t>
struct OrderedSetStorage_t {
    void* m_LessFunc;              // +0x00
    OrderedSetMem_t m_Elements;    // +0x08..+0x18
    uint8_t m_OpaqueTreeState[0x10]; // +0x18..+0x28 // RULE-EXCEPTION: filler-member, opaque RB-tree root/freelist indices (+0x18..+0x28)

    void Purge();
    ~OrderedSetStorage_t() { Purge(); }
};
static_assert(sizeof(OrderedSetStorage_t<int, uint16_t>) == 0x28, "OrderedSetStorage_t size");

class CScenePrecacheSystem : public CAutoGameSystem {
public:
    CScenePrecacheSystem();
    ~CScenePrecacheSystem() override = default; // src: server.dll:0x6eaae0, client.dll:0x5de470

    // src: RTTI - server.dll vtable 0xee1db0, slots 16, 35 and 37.
    void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override;
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    void v37() override;

    // src: server.dll:0x9a850, signed comparison of two integer keys.
    static bool SceneLess(const int& lhs, const int& rhs) { return lhs < rhs; }
    uint64_t m_unk10; // src: guess - cleared by factory allocation
    CUtlRBTree<int, uint16_t> m_Scenes{SceneLess}; // +0x18
};
static_assert(offsetof(CScenePrecacheSystem, m_Scenes) == 0x18, "CScenePrecacheSystem::m_Scenes offset");
static_assert(sizeof(CScenePrecacheSystem) == 0x40, "CScenePrecacheSystem size");

// src: public Source SDK 2013 game/server/basecombatcharacter.cpp CCombatCharVisCache (VisCacheEntry_t, CVisCacheEntryLess)
struct VisCacheEntry_t {
    CBaseHandle m_hEntity1;          // +0x00
    CBaseHandle m_hEntity2;          // +0x04
    float m_flTime;                  // +0x08
    bool m_bEntity1CanSeeEntity2;    // +0x0c
    bool m_bEntity2CanSeeEntity1;    // +0x0d
};
static_assert(sizeof(VisCacheEntry_t) == 0x10, "VisCacheEntry_t size");

class CVisCacheEntryLess {
public:
    CVisCacheEntryLess(int) {}
    bool operator()(const VisCacheEntry_t& lhs, const VisCacheEntry_t& rhs) const;
};
typedef CUtlRBTree<VisCacheEntry_t, unsigned short, CVisCacheEntryLess> VisCacheTree_t;

class CCombatCharVisCache : public IGameSystem {
public:
    void v24() override; // slot 24: public SDK FrameUpdatePreEntityThink; client.dll:0x7a6030

    CCombatCharVisCache();
    ~CCombatCharVisCache() override = default; // src: server.dll:0x7c3d80, client.dll:0x7a61a0

    uint8_t m_OpaqueBase[0x08];                         // +0x10..+0x18 // RULE-EXCEPTION: filler-member, opaque CBaseGameSystem fields (+0x10..+0x18)
    VisCacheTree_t m_VisCache;                          // +0x18..+0x40
    uint8_t m_OpaqueTail[0x08];                         // +0x40..+0x48 // RULE-EXCEPTION: filler-member, opaque CCombatCharVisCache trailing state (+0x40..+0x48)
};
static_assert(offsetof(CCombatCharVisCache, m_VisCache) == 0x18, "CCombatCharVisCache::m_VisCache offset");
static_assert(sizeof(CCombatCharVisCache) == 0x48, "CCombatCharVisCache size");
