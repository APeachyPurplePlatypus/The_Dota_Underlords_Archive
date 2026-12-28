#pragma once
// src: RTTI (.?AVCNavObstacleEntity@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x717660, 0x7176d0, 0x717750);
//      reads server_entities.h read-only.
// Standalone Source 2 server CNavObstacleEntity engine header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

struct CNavObstacleEntIndex {
    CNavObstacleEntIndex() : m_nIndex(-1) {}
    explicit CNavObstacleEntIndex(int32_t nIndex) : m_nIndex(nIndex) {}

    int32_t m_nIndex; // +0x00
};
static_assert(sizeof(CNavObstacleEntIndex) == 4, "CNavObstacleEntIndex size");

// ---- CNavObstacleEntity (server.dll engine navigation obstacle adapter) ----
class CNavObstacleEntity : public INavObstacle {
public:
    // Expanded in server.dll:0xa01c60.
    CNavObstacleEntity() : m_bInitialized(false), m_bUnknown10(false), m_nObstacleType(0), m_bEnabled(false), m_bUnknown19(false) {}

    int64_t GetNavObstacleEntIndex() override; // slot 0: server.dll:0x717660 (107 B)
    virtual void Init(CBaseEntity* pEntity, int nObstacleType, bool bEnabled, bool bUnknown10); // slot 10: server.dll:0x7175e0; guess: name

    CNavObstacleEntIndex GetObstacleHandle(); // server.dll:0x7176d0 (117 B)
    int32_t GetObstacleEntIndex();            // server.dll:0x717750 (101 B)

    bool m_bInitialized;    // +0x08
    CBaseHandle m_hEntity;  // +0x0c
    bool m_bUnknown10;      // +0x10
    int m_nObstacleType;    // +0x14
    bool m_bEnabled;        // +0x18
    bool m_bUnknown19;      // +0x19
};
static_assert(offsetof(CNavObstacleEntity, m_hEntity) == 0x0c, "CNavObstacleEntity::m_hEntity");
static_assert(sizeof(CNavObstacleEntity) == 0x20, "CNavObstacleEntity size");
