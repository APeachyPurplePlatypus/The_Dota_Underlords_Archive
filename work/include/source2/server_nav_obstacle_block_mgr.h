#pragma once
// src: RTTI (.?AVCNavObstacleBlockMgr@@ in server.dll, COL off=0x0);
//      disasm server.dll:0xa1b5c0 (212 B);
//      reads server_entities.h read-only.
// Standalone Source 2 server CNavObstacleBlockMgr header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

#pragma pack(push, 4)
struct NavObstacleBlockEntry_t {
    uint32_t m_nHash;       // +0x00
    uint32_t m_nKey;        // +0x04
    uint32_t m_nNext;       // +0x08
    CEntityHandle m_hEnt;   // +0x0c
    uint32_t m_nBlockFlags; // +0x10
};
#pragma pack(pop)
static_assert(sizeof(NavObstacleBlockEntry_t) == 20, "NavObstacleBlockEntry_t size");
static_assert(offsetof(NavObstacleBlockEntry_t, m_hEnt) == 0x0c, "NavObstacleBlockEntry_t::m_hEnt");

struct NavObstacleBlockHashMap_t {
    NavObstacleBlockEntry_t* m_pEntries;

    int32_t Find(uint32_t nKey, uint32_t nHash); // src: server.dll:0xa496d0

    static uint32_t HashKey(uint32_t n) {
        n = (n + 0x7ed55d16u) + (n << 12);
        n = (n ^ 0xc761c23cu) ^ (n >> 19);
        n = (n + 0x165667b1u) + (n << 5);
        n = (n + 0xd3a2646cu) ^ (n << 9);
        n = (n + 0xfd7046c5u) + (n << 3);
        n = (n ^ 0xb55a4f09u) ^ (n >> 16);
        return n;
    }
};

// ---- CNavObstacleBlockMgr (server.dll:0xa1b5c0) ----
class CNavObstacleBlockMgr {
public:
    virtual ~CNavObstacleBlockMgr();
    void SetObstacleEntity(uint32_t nObstacleId, CBaseEntity* pEntity); // server.dll:0xa1b5c0 (212 B)

    NavObstacleBlockHashMap_t m_ObstacleMap; // +0x08
};
static_assert(offsetof(CNavObstacleBlockMgr, m_ObstacleMap) == 0x08, "CNavObstacleBlockMgr::m_ObstacleMap");
