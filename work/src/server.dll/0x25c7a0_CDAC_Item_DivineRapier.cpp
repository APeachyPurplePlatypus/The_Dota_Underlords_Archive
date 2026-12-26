// src: RTTI (.?AVCDAC_Item_DivineRapier@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_item_divine_rapier.h);
//      str ("attack_damage", "defensive_unstoppable_duration", "bonus_damage");
//      reads dac_item_dtors.h and server_entities.h read-only.
// Reconstructed Source 2 server CDAC_Item_DivineRapier method (1 RVA / 439 B):
//   PopulateIntrinsicModifierKV (0x25c7a0, 439 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_item_divine_rapier.h"

template <typename T>
// guess: name. The value of the level, clamped to the list
static inline T Rapier_GetSpecialValue(const CUtlVector<T>& vec, int32_t nLevel) {
    int32_t nIdx = nLevel - 1;
    if (vec.Count() == 0) {
        return static_cast<T>(0);
    }
    int32_t nMax = vec.Count() - 1;
    const int32_t& rIdx = (nIdx >= nMax) ? nMax : nIdx;
    if (rIdx < 0) {
        return vec[0];
    }
    return vec[rIdx];
}

// CBaseEntity::GetMoveParent() cast to the CDAC_NPC that holds the item
static inline CDACRapierOwnerNPC* Rapier_GetOwnerNPC(CBaseEntity* pItem) {
    CGameSceneNode* pParent = pItem->m_pGameSceneNode->m_pParent;
    if (pParent && pParent->m_pOwner) {
        CBaseEntity* pEnt = static_cast<CBaseEntity*>(pParent->m_pOwner);
        return pEnt->m_bIsDACNPC ? static_cast<CDACRapierOwnerNPC*>(pEnt) : nullptr;
    }
    return nullptr;
}

// server.dll:0x25c7a0 (439 B)
void CDAC_Item_DivineRapier::PopulateIntrinsicModifierKV(KeyValues* pKV) {
    Server_KVSetInt(pKV, "attack_damage", Rapier_GetSpecialValue(m_vecAttackDamage, m_iLevel));
    Server_KVSetFloat(pKV, "defensive_unstoppable_duration", Rapier_GetSpecialValue(m_vecDefensiveUnstoppableDuration, m_iLevel));
    int32_t nBonusDamage = 0;
    if (HasOffensiveGem()) {
        nBonusDamage = Rapier_GetSpecialValue(m_vecOffensiveBonusDamage, m_iLevel);
    }
    if (HasSupportGem()) {
        CDACRapierOwnerNPC* pOwner = Rapier_GetOwnerNPC(this);
        int32_t nStacks = pOwner->m_pPlayer->m_pBoard->m_nRapierStacks;
        if (nStacks > 0) {
            nBonusDamage += Rapier_GetSpecialValue(m_vecSupportBonusDamagePerWin, m_iLevel) * nStacks;
        }
    }
    Server_KVSetInt(pKV, "bonus_damage", nBonusDamage);
}
