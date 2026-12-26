#pragma once
// src: RTTI (CDAC_Modifier_Wisp_Tether, CDAC_Modifier_Viper_ViperStrike_Slow,
//            CDAC_Modifier_Naga_Skin_Debuff, CDAC_Modifier_Synergy_Knight in server.dll);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840, CDAC_Ability 0x538, CDAC_NPC);
//      str ("Hero_Wisp.Tether.Stop", "modifier_knight_buff");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server DAC modifier combat & interval-think operations header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

namespace DACModifierCombatDetail {

// forceinline: CDAC_Ability* cast check with null guard before MSVC __RTDynamicCast
__forceinline CDAC_Ability* LookupModifierAbility(const CBaseHandle& nHandle) {
    CBaseEntity* pEnt = DACJullHappyHourDetail::LookupModifierEntity(nHandle);
    return pEnt ? dynamic_cast<CDAC_Ability*>(pEnt) : nullptr;
}

} // namespace DACModifierCombatDetail

class CDACGameRulesCombatCtx;
extern CDACGameRulesCombatCtx* g_pDACGameRulesCombat; // src: server.dll:0x12b5fc0

// ---- Shared server modifier combat helpers ----
void Server_WispClearTether(CDAC_Ability* pAbility); // src: server.dll:0x151cb0
void Server_DACPlayUnitSound(CDACGameRulesCombatCtx* pRules, CDAC_NPC* pUnit, bool bBroadcast, const char* pszSound, void* pFilter, bool bLocal); // src: server.dll:0x1b4380
void Server_DACModifierDestroy(CDAC_Modifier* pMod, bool bImmediate); // src: server.dll:0x2a2d00
CDAC_Modifier* Server_DACFindModifierByName(CDAC_ModifierManager* pMgr, const char* pszName, CDAC_NPC* pCaster); // src: server.dll:0x298c50

// ---- CDAC_Modifier_Wisp_TetherOps (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Wisp_TetherOps : public CDAC_Modifier {
public:
    void OnDestroy(); // server.dll:0x152690 (368 B)
};

// ---- CDAC_Modifier_Viper_ViperStrike_SlowOps (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Viper_ViperStrike_SlowOps : public CDAC_Modifier {
public:
    int32_t m_nMoveSlow;     // +0x840
    int32_t m_nAttackSlow;   // +0x844
    int32_t m_nDamagePerSec; // +0x848

    void OnIntervalThink(); // server.dll:0x0dcd80 (326 B)
};
static_assert(offsetof(CDAC_Modifier_Viper_ViperStrike_SlowOps, m_nDamagePerSec) == 0x848, "m_nDamagePerSec");

// ---- CDAC_Modifier_Naga_Skin_DebuffOps (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Naga_Skin_DebuffOps : public CDAC_Modifier {
public:
    int32_t m_nDamagePerSec; // +0x840

    void OnIntervalThink(); // server.dll:0x247ce0 (326 B)
};
static_assert(offsetof(CDAC_Modifier_Naga_Skin_DebuffOps, m_nDamagePerSec) == 0x840, "m_nDamagePerSec");

// ---- CDAC_Modifier_Synergy_KnightOps (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Synergy_KnightOps : public CDAC_Modifier {
public:
    void OnDestroy(); // server.dll:0x335ac0 (136 B)
};
