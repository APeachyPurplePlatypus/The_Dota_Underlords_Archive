#pragma once
// src: RTTI (.?AVCDAC_Modifier_TargetDummy_DisableHealing@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("defensive_hp", "offensive_explosion");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Modifier_TargetDummy_DisableHealing header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

// ---- CDAC_Modifier_TargetDummy_DisableHealing (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_TargetDummy_DisableHealing : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // server.dll:0x291a50 (98 B)
    // Modifier-function handlers (registered by DeclareFunctions server.dll:0x291ac0). CModifierFunctionResult /
    // CModifierParams are defined by work/src/server.dll/include/dac_modifier_events.h (forward-declared in dac_modifier.h).
    CModifierFunctionResult FUN_292010(const CModifierParams& params);             // server.dll:0x292010 MODIFIER_PROPERTY_BYPASSES_HEALING_RESTRICTIONS
    CModifierFunctionResult GetModifierHealthBonus(const CModifierParams& params); // server.dll:0x292050 MODIFIER_PROPERTY_HEALTH_BONUS
    CModifierFunctionResult OnDeath(const CModifierParams& params);                // server.dll:0x291af0 MODIFIER_EVENT_ON_DEATH

    int32_t m_nDefensiveHP;         // +0x840
    int32_t m_nOffensiveExplosion;  // +0x844
};
static_assert(offsetof(CDAC_Modifier_TargetDummy_DisableHealing, m_nDefensiveHP) == 0x840, "m_nDefensiveHP");
static_assert(offsetof(CDAC_Modifier_TargetDummy_DisableHealing, m_nOffensiveExplosion) == 0x844, "m_nOffensiveExplosion");
static_assert(sizeof(CDAC_Modifier_TargetDummy_DisableHealing) == 0x848, "size");
