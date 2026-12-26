#pragma once
// src: RTTI (.?AVCTonemapTrigger@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CTonemapTrigger 0x7f0 [2 fields], base CBaseTrigger);
//      reads server_trigger.h read-only.
// Standalone Source 2 server CTonemapTrigger header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"

class CTonemapEntityByNameIterator {
public:
    CTonemapEntityByNameIterator(
        const char* const* ppName,
        CBaseEntity* pSearchingEnt,
        CBaseEntity* pActivator,
        CBaseEntity* pCaller,
        void* pExtra,
        int32_t nFlags); // src: server.dll:0xb1cc50
    CBaseEntity* Next(); // src: server.dll:0xb26d30

    uint32_t m_nField00[5]; // +0x00..+0x14
    int32_t m_nIterState;   // +0x14
    uint64_t m_aRest[5];    // +0x18..+0x40
};
static_assert(offsetof(CTonemapEntityByNameIterator, m_nIterState) == 0x14, "CTonemapEntityByNameIterator::m_nIterState");
static_assert(sizeof(CTonemapEntityByNameIterator) == 0x40, "CTonemapEntityByNameIterator size");

void Server_TonemapBaseSpawn(CBaseEntity* pSelf, CEntityKeyValues* pKV);     // src: server.dll:0x96f220
void Server_TonemapInitTrigger(CBaseEntity* pSelf, CEntityKeyValues* pKV);   // src: server.dll:0x96f7c0

// ---- CTonemapTrigger (schema server.dll.json: sizeof 0x7f0, 2 fields, base CBaseTrigger) ----
class CTonemapTrigger : public CBaseTrigger {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x3c0650 (262 B)

    const char* m_tonemapControllerName; // +0x7e0
    CBaseHandle m_hTonemapController;    // +0x7e8
    uint32_t m_nAlign7ec;                // +0x7ec
};
static_assert(offsetof(CTonemapTrigger, m_tonemapControllerName) == 0x7e0, "CTonemapTrigger::m_tonemapControllerName");
static_assert(offsetof(CTonemapTrigger, m_hTonemapController) == 0x7e8, "CTonemapTrigger::m_hTonemapController");
static_assert(sizeof(CTonemapTrigger) == 0x7f0, "CTonemapTrigger size");
