#pragma once
// src: RTTI (.?AVCFuncNavObstruction@@ in server.dll, COL off=0x0 & MI INavObstacle @ +0x638);
//      schema (work/schemas/server.dll.json: CFuncNavObstruction 0x648 [1 field], base CBaseModelEntity 0x638);
//      str ("Obstructing nav", "Not obstructing nav");
//      reads server_entities.h read-only.
// Standalone Source 2 server CFuncNavObstruction header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

typedef INavObstacle INavObstructionInterface; // older spelling; the interface (10 slots, RTTI .?AVINavObstacle@@) is declared in server_entities.h

extern QAngle vec3_angle;                     // src: server.dll:0x12557b0
extern void* g_pNavObstructionDebugOverlay;   // src: server.dll:0x12b36a0

int32_t Server_NavObstructionBaseDrawDebugText(CBaseEntity* pSelf, uint64_t nFlags, int32_t nDebugBits); // src: server.dll:0x3a6f00
void Server_NavObstructionEntityText(void* pOverlay, CBaseEntity* pEnt, int32_t nOffset, const char* pszText, double flDuration, int32_t r, int32_t g, int32_t b, int32_t a); // src: server.dll:0x711620

// ---- CFuncNavObstruction (schema server.dll.json: sizeof 0x648, 1 field, base CBaseModelEntity 0x638 + INavObstructionInterface 0x08) ----
class CFuncNavObstruction : public CBaseModelEntity, public INavObstacle {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void UpdateOnRemove() override; // server.dll:0xa026c0
    int64_t GetNavObstacleEntIndex() override; // INavObstacle slot 0, server.dll:0xa024c0 (29 B)
    void GetObstacleBounds(Vector* pOrigin, Vector* pMins, Vector* pMaxs, QAngle* pAng) override; // server.dll:0xa02520 (236 B)
    int32_t DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits);                           // server.dll:0xa02610 (166 B)

    bool m_bDisabled; // +0x640 (trailing alignment to 0x648)
};
static_assert(offsetof(CFuncNavObstruction, m_bDisabled) == 0x640, "CFuncNavObstruction::m_bDisabled");
static_assert(sizeof(CFuncNavObstruction) == 0x648, "CFuncNavObstruction size");
