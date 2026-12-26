#pragma once
// src: RTTI (.?AVCDAC_Modifier_WildRumpus@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("keywordBuff", "attackSpeed");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Modifier_WildRumpus header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

// ---- CDAC_Modifier_WildRumpus (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_WildRumpus : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // server.dll:0x34fc70 (99 B)
    bool FUN_34fce0();              // server.dll:0x34fce0 (111 B + chunk): parent not PASSIVES_DISABLED and ...; gates every handler
    // Modifier-function handlers (registered by DeclareFunctions server.dll:0x350340); result / parameter types are
    // defined by work/src/server.dll/include/dac_modifier_events.h.
    CModifierFunctionResult GetModifierAttackSpeedBonus_Constant(const CModifierParams& params); // server.dll:0x34fe70
    CModifierFunctionResult OnStateChanged(const CModifierParams& params);                       // server.dll:0x3502d0

    int32_t m_nKeywordBuff;         // +0x840
    int32_t m_nField844;            // +0x844
    int32_t m_nAttackSpeed;         // +0x848
    int32_t m_nParticleIndex;       // +0x84c guess: buff particle index (-1 = none); passed to CGameParticleManager::SetParticleShouldDraw by the ON_STATE_CHANGED handler 0x3502d0
    bool m_bParticleDrawn;          // +0x850 guess: last should-draw state sent for that particle (compared with FUN_34fce0() in 0x3502d0)
};
static_assert(offsetof(CDAC_Modifier_WildRumpus, m_nKeywordBuff) == 0x840, "m_nKeywordBuff");
static_assert(offsetof(CDAC_Modifier_WildRumpus, m_nAttackSpeed) == 0x848, "m_nAttackSpeed");
static_assert(offsetof(CDAC_Modifier_WildRumpus, m_bParticleDrawn) == 0x850, "m_bParticleDrawn");
