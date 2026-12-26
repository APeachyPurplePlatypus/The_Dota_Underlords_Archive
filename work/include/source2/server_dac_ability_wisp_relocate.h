#pragma once
// src: RTTI (.?AVCDAC_Ability_Wisp_Relocate@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Ability_Wisp_Relocate 0x568 [0 fields], base CDAC_Ability 0x538);
//      reads server_entities.h read-only.
// Standalone Source 2 server CDAC_Ability_Wisp_Relocate header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "server_entities.h"

// ---- CDAC_Ability_Wisp_Relocate (schema server.dll.json: sizeof 0x568, base CDAC_Ability 0x538) ----
class CDAC_Ability_Wisp_Relocate : public CDAC_Ability {
public:
    CDAC_NPC* FindRelocatePartner(); // src: server.dll:0x153370
    void OnAbilityPhaseStart() override; // slot 243, server.dll:0x1535e0
    bool CanCast();                  // server.dll:0x1535c0 (20 B)

    // Lists read by Spawn (server.dll:0x153240) and named after the keys
    CUtlVector<int32_t> m_vecRelocateHealthPct; // +0x538
    CUtlVector<float> m_vecRelocateTimeAway;    // +0x550
};
static_assert(sizeof(CDAC_Ability_Wisp_Relocate) == 0x568, "CDAC_Ability_Wisp_Relocate size");
