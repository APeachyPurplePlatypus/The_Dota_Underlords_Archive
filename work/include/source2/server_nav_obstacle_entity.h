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
class CNavObstacleEntity {
public:
    virtual ~CNavObstacleEntity();

    int64_t GetObstacleId();                  // server.dll:0x717660 (107 B)
    CNavObstacleEntIndex GetObstacleHandle(); // server.dll:0x7176d0 (117 B)
    int32_t GetObstacleEntIndex();            // server.dll:0x717750 (101 B)

    uint32_t m_nFlags08;    // +0x08
    CBaseHandle m_hEntity;  // +0x0c
};
static_assert(offsetof(CNavObstacleEntity, m_hEntity) == 0x0c, "CNavObstacleEntity::m_hEntity");
