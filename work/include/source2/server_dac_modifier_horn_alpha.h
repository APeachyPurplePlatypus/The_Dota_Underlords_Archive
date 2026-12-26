#pragma once
// src: RTTI (.?AVCDAC_Modifier_HornOfTheAlpha@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Modifier_HornOfTheAlpha header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

// ---- CDAC_Modifier_HornOfTheAlpha (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_HornOfTheAlpha : public CDAC_Modifier {
public:
    CBaseHandle SummonUnit(int32_t nUnitID, CDAC_NPC* pCaster, int32_t nRange); // src: server.dll:0x270ba0
    void OnIntervalThink();                                                      // server.dll:0x270a60 (316 B)
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_UNIT_SUMMONED; registered at +0x7a0 by FUN_270880 (DeclareFunctions)
    CModifierFunctionResult FUN_270920(const CModifierParams& params);           // server.dll:0x270920 (319 B)

    int32_t m_nSummonUnitID;     // +0x840
    int32_t m_nSummonRange;      // +0x844
    float m_flSummonCooldown;    // +0x848
    float m_flSummonDuration;    // +0x84c
    int32_t m_nBonusAttackCount; // +0x850
    int32_t m_nBonusMaxHP;       // +0x854
    CBaseHandle m_hSummon;       // +0x858
    uint32_t m_nHornTailPad;     // +0x85c
};
static_assert(offsetof(CDAC_Modifier_HornOfTheAlpha, m_nSummonUnitID) == 0x840, "m_nSummonUnitID");
static_assert(offsetof(CDAC_Modifier_HornOfTheAlpha, m_flSummonCooldown) == 0x848, "m_flSummonCooldown");
static_assert(offsetof(CDAC_Modifier_HornOfTheAlpha, m_hSummon) == 0x858, "m_hSummon");
static_assert(sizeof(CDAC_Modifier_HornOfTheAlpha) == 0x860, "size");
