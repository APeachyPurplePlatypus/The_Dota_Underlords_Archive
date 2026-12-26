// src: RTTI (CDAC_Modifier_Wisp_Tether, CDAC_Modifier_Viper_ViperStrike_Slow,
//            CDAC_Modifier_Naga_Skin_Debuff, CDAC_Modifier_Synergy_Knight in server.dll).
// Reconstructed Source 2 server DAC modifier combat, OnIntervalThink & OnDestroy methods (4 functions, 1,156 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`).

#include "source2/server_dac_modifier_combat_ops.h"

using DACJullHappyHourDetail::ApplyModifierDamage;
using DACJullHappyHourDetail::LookupModifierDACNPC;
using DACModifierCombatDetail::LookupModifierAbility;

// server.dll:0x152690 (368 B)
void CDAC_Modifier_Wisp_TetherOps::OnDestroy() {
    CDAC_Ability* pAbility = LookupModifierAbility(m_hAbility);
    if (pAbility) {
        Server_WispClearTether(pAbility);
    }
    Server_DACPlayUnitSound(g_pDACGameRulesCombat, LookupModifierDACNPC(m_hParent), true, "Hero_Wisp.Tether.Stop", nullptr, false);
    LookupModifierDACNPC(m_hCaster)->m_pFollowTarget = nullptr;
}

// server.dll:0x0dcd80 (326 B)
void CDAC_Modifier_Viper_ViperStrike_SlowOps::OnIntervalThink() {
    CDAC_Ability* pAbility = LookupModifierAbility(m_hAbility);
    CDAC_NPC* pParent = LookupModifierDACNPC(m_hParent);
    CDAC_NPC* pCaster = LookupModifierDACNPC(m_hCaster);
    ApplyModifierDamage(pCaster, pParent, pAbility, static_cast<float>(m_nDamagePerSec), 2, 0, 0);
}

// server.dll:0x247ce0 (326 B)
void CDAC_Modifier_Naga_Skin_DebuffOps::OnIntervalThink() {
    CDAC_Ability* pAbility = LookupModifierAbility(m_hAbility);
    CDAC_NPC* pParent = LookupModifierDACNPC(m_hParent);
    CDAC_NPC* pCaster = LookupModifierDACNPC(m_hCaster);
    ApplyModifierDamage(pCaster, pParent, pAbility, static_cast<float>(m_nDamagePerSec), 4, 0, 0);
}

// server.dll:0x335ac0 (136 B)
void CDAC_Modifier_Synergy_KnightOps::OnDestroy() {
    CDAC_Modifier* pBuff = Server_DACFindModifierByName(
        LookupModifierDACNPC(m_hParent)->m_pModifierManager,
        "modifier_knight_buff",
        nullptr);
    if (pBuff) {
        Server_DACModifierDestroy(pBuff, false);
    }
}
