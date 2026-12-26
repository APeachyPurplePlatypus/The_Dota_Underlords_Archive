#pragma once
// src: RTTI (.?AVCWorldGameSystem@@ in server.dll, COL off=0x0);
//      reads entity_common.h read-only.
// Standalone Source 2 server CWorldGameSystem header.

#include <stddef.h>
#include <stdint.h>

#include "entity_common.h"
#include "gameentitysystem.h"

struct CWorldSpawnGroupManager {
    uint32_t GetDefaultSpawnGroupHandle(); // src: server.dll:0xb27530
};

struct CWorldSpawnGroupEntry {
    uint64_t m_nState00; // +0x00
    uint64_t m_nState08; // +0x08
    uint64_t m_nState10; // +0x10
    uint64_t m_nState18; // +0x18
    uint64_t m_nState20; // +0x20
    bool m_bActive;      // +0x28
};
static_assert(offsetof(CWorldSpawnGroupEntry, m_bActive) == 0x28, "CWorldSpawnGroupEntry::m_bActive");

#pragma pack(push, 4)
struct CWorldSpawnGroupNode {
    int32_t m_nLeft;               // +0x00
    int32_t m_nRight;              // +0x04
    uint32_t m_nKey;               // +0x08
    CWorldSpawnGroupEntry* m_pVal; // +0x0c
};
#pragma pack(pop)
static_assert(sizeof(CWorldSpawnGroupNode) == 0x14, "CWorldSpawnGroupNode size");
static_assert(offsetof(CWorldSpawnGroupNode, m_pVal) == 0x0c, "CWorldSpawnGroupNode::m_pVal");

struct CWorldSpawnGroupMap {
    int32_t Find(uint32_t nHandle) const; // src: server.dll:0x40feb0

    CWorldSpawnGroupNode* m_pNodes; // +0x00
    uint64_t m_nAllocMeta08;        // +0x08
    uint64_t m_nAllocMeta10;        // +0x10
    uint64_t m_nAllocMeta18;        // +0x18
    uint64_t m_nAllocMeta20;        // +0x20
    uint64_t m_nAllocMeta28;        // +0x28
    uint64_t m_nAllocMeta30;        // +0x30
    uint64_t m_nAllocMeta38;        // +0x38
};
static_assert(sizeof(CWorldSpawnGroupMap) == 0x40, "CWorldSpawnGroupMap size");

class IWorldEntitySubSystem {
public:
    virtual void Ws0(); virtual void Ws1(); virtual void Ws2(); virtual void Ws3();
    virtual void Ws4(); virtual void Ws5(); virtual void Ws6(); virtual void Ws7();
    virtual void Ws8(); virtual void Ws9(); virtual void Ws10(); virtual void Ws11();
    virtual void SetWorldActive(bool bActive); // slot 12 (+0x60)
};

extern CWorldSpawnGroupManager* g_pWorldSpawnGroupMgr; // src: server.dll:0x12538a0
extern CGameEntitySystem* g_pWorldEntitySystem;        // src: server.dll:0x12b3880

class CWorldGameSystem : public IGameSystem {
public:
    void OnSpawnGroupActivated(const uint32_t* pHandle); // server.dll:0x40f8a0 (154 B)

    uint64_t m_nSystemState10;          // +0x10
    CWorldSpawnGroupMap m_SpawnGroups;  // +0x18
    CWorldSpawnGroupEntry m_Default;    // +0x58
};
static_assert(offsetof(CWorldGameSystem, m_SpawnGroups) == 0x18, "CWorldGameSystem::m_SpawnGroups");
static_assert(offsetof(CWorldGameSystem, m_Default) == 0x58, "CWorldGameSystem::m_Default");
