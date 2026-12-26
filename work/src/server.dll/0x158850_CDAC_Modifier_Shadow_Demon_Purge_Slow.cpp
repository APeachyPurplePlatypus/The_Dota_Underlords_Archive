// src: RTTI (.?AVCDAC_Modifier_Shadow_Demon_Purge_Slow@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_modifier_shadow_demon_purge.h);
//      str ("Hero_ShadowDemon.DemonicPurge.Damage");
//      reads server_dac_modifier_lc_duel_ally.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Shadow_Demon_Purge_Slow methods (2 RVAs / 824 B):
//   OnIntervalThink (0x158850, 361 B)
//   OnDestroy       (0x1589c0, 463 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_shadow_demon_purge.h"

// server.dll:0x158850 (361 B)
void CDAC_Modifier_Shadow_Demon_Purge_Slow::OnIntervalThink() {
    CBaseEntity* pAbEnt = DACJullHappyHourDetail::LookupModifierEntity(m_hAbility);
    if (pAbEnt) {
        (void)dynamic_cast<CDAC_Ability*>(pAbEnt);
    }
    CDAC_NPC* pParent = DACJullHappyHourDetail::LookupModifierDACNPC(m_hParent);
    DACShadowDemonPurgeDetail::CModifierManagerListView* pMgrInit =
        static_cast<DACShadowDemonPurgeDetail::CModifierManagerListView*>(static_cast<void*>(pParent->m_pModifierManager));
    for (int32_t i = pMgrInit->m_vecModifiers.m_Size - 1; i >= 0; --i) {
        DACShadowDemonPurgeDetail::CModifierManagerListView* pMgr =
            static_cast<DACShadowDemonPurgeDetail::CModifierManagerListView*>(static_cast<void*>(pParent->m_pModifierManager));
        if (i >= pMgr->m_vecModifiers.m_Size) {
            continue;
        }
        CDAC_Modifier* pMod = pMgr->m_vecModifiers.m_Memory.m_pMemory[i];
        if (!pMod) {
            continue;
        }
        if (pMod->m_bMarkedForDeletion) {
            continue;
        }
        if (pMod->IsPermanent()) {
            continue;
        }
        if (!pMod->DestroyOnExpire()) {
            continue;
        }
        pMod->IsDebuff();
        if (pMod->IsDebuff()) {
            continue;
        }
        if (pMod->IsStunDebuff()) {
            continue;
        }
        DACLCDuelAllyDetail::ModifierDestroy(pMod, true);
    }
}

// server.dll:0x1589c0 (463 B)
void CDAC_Modifier_Shadow_Demon_Purge_Slow::OnDestroy() {
    float flDamage = static_cast<float>(m_nDamage);
    CBaseEntity* pAbEnt = DACJullHappyHourDetail::LookupModifierEntity(m_hAbility);
    CDAC_Ability* pAbility = pAbEnt ? dynamic_cast<CDAC_Ability*>(pAbEnt) : nullptr;
    CDAC_NPC* pParent = DACJullHappyHourDetail::LookupModifierDACNPC(m_hParent);
    CDAC_NPC* pCaster = DACJullHappyHourDetail::LookupModifierDACNPC(m_hCaster);
    DACJullHappyHourDetail::ApplyModifierDamage(pCaster, pParent, pAbility, flDamage, 2, 0, 0);
    CDAC_NPC* pParent2 = DACJullHappyHourDetail::LookupModifierDACNPC(m_hParent);
    DACShadowDemonPurgeDetail::PlayUnitSound(
        DACShadowDemonPurgeDetail::g_pDACGameRulesPurge,
        pParent2,
        true,
        "Hero_ShadowDemon.DemonicPurge.Damage",
        nullptr,
        false);
}
