#pragma once
// src: RTTI (.?AVCLogicAuto@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CLogicAuto 0x5d8 [11 fields], base CBaseEntity 0x440);
//      reads server_entities.h read-only.
// Standalone Source 2 server CLogicAuto header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

void Server_LogicAutoBaseActivate(CBaseEntity* pSelf, int32_t nActivateType); // src: server.dll:0x7d06f0

// ---- CLogicAuto (schema server.dll.json: sizeof 0x5d8, 11 fields, base CBaseEntity) ----
class CLogicAuto : public CBaseEntity {
public:
    void Activate(int32_t nActivateType); // server.dll:0x87da50 (104 B)
    void Think() override;                // slot 123, server.dll:0x87dac0 (853 B)

    CEntityOutput m_OnMapSpawn;         // +0x440
    CEntityOutput m_OnDemoMapSpawn;     // +0x468
    CEntityOutput m_OnNewGame;          // +0x490
    CEntityOutput m_OnLoadGame;         // +0x4b8
    CEntityOutput m_OnMapTransition;    // +0x4e0
    CEntityOutput m_OnBackgroundMap;    // +0x508
    CEntityOutput m_OnMultiNewMap;      // +0x530
    CEntityOutput m_OnMultiNewRound;    // +0x558
    CEntityOutput m_OnVREnabled;        // +0x580
    CEntityOutput m_OnVRNotEnabled;     // +0x5a8
    CUtlSymbolLarge m_globalstate;      // +0x5d0
};
static_assert(offsetof(CLogicAuto, m_OnMapSpawn) == 0x440, "CLogicAuto::m_OnMapSpawn");
static_assert(offsetof(CLogicAuto, m_globalstate) == 0x5d0, "CLogicAuto::m_globalstate");
static_assert(sizeof(CLogicAuto) == 0x5d8, "CLogicAuto size");
