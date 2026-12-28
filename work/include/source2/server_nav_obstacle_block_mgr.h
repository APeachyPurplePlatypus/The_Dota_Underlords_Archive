#pragma once
// src: RTTI (.?AVCNavObstacleBlockMgr@@ in server.dll, COL off=0x0);
//      disasm server.dll:0xa1b5c0 (212 B);
//      reads server_entities.h read-only.
// Standalone Source 2 server CNavObstacleBlockMgr header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "server_timers.h"
#include "tier1/utlhashtable.h"

struct NavObstacleBlock_t {
    uint32_t m_nNext;       // +0x00
    CEntityHandle m_hEnt;   // +0x04
    uint32_t m_nBlockFlags; // +0x08
};

struct NavObstacleBlockHashMap_t : CUtlHashtable<uint32_t, NavObstacleBlock_t> {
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
    CNavObstacleBlockMgr() : m_nUnknown38(-1) {} // expanded in server.dll:0xa19f90
    ~CNavObstacleBlockMgr() {}                   // expanded in server.dll:0xa1a4e0

    virtual void SetObstacleEntity(uint32_t nObstacleId, CBaseEntity* pEntity); // slot 0: server.dll:0xa1b5c0 (212 B)
    virtual void Unk_1();                                                       // slot 1: server.dll:0xa1b6b0

    void DebugDraw(); // src: server.dll:0xa1bb10; guess: name

    NavObstacleBlockHashMap_t m_ObstacleMap; // +0x08
    CountdownTimer m_Timer;                  // +0x28: server.dll:0xa1b4f0 starts it
    int m_nUnknown38;                        // +0x38
};
static_assert(offsetof(CNavObstacleBlockMgr, m_ObstacleMap) == 0x08, "CNavObstacleBlockMgr::m_ObstacleMap");
static_assert(sizeof(NavObstacleBlockHashMap_t::Entry_t) == 0x14, "NavObstacleBlockHashMap_t entry size");
static_assert(sizeof(CNavObstacleBlockMgr) == 0x40, "CNavObstacleBlockMgr size");
