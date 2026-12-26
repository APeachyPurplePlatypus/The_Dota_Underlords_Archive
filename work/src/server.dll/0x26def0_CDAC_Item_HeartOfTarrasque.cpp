// src: RTTI (.?AVCDAC_Item_HeartOfTarrasque@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_item_heart_of_tarrasque.h);
//      str ("health_bonus", "bonus_hp_regen", "bonus_damage_multiplier", "bonus_damage_divisor", "death_health_bonus", "death_health_aoe");
//      reads dac_item_dtors.h and server_entities.h read-only.
// Reconstructed Source 2 server CDAC_Item_HeartOfTarrasque method (1 RVA / 611 B):
//   PopulateIntrinsicModifierKV (0x26def0, 611 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_item_heart_of_tarrasque.h"

template <typename T>
static inline T Heart_GetSpecialForLevel(const CUtlVector<T>& vec, int32_t nLevel) {
    int32_t nIdx = nLevel - 1;
    if (vec.Count() == 0) {
        return static_cast<T>(0);
    }
    int32_t nMax = vec.Count() - 1;
    const int32_t& rIdx = (nIdx >= nMax) ? nMax : nIdx;
    if (rIdx < 0) {
        return vec.Base()[0];
    }
    return vec.Base()[rIdx];
}

// server.dll:0x26def0 (611 B)
void CDAC_Item_HeartOfTarrasque::PopulateIntrinsicModifierKV(KeyValues* pKV) {
    int32_t nBonusDmgMult;
    if (HasOffensiveGem()) {
        int32_t nIdx = m_iLevel - 1;
        if (m_vecOffensiveBonusDamageMultiplier.Count() == 0) {
            nBonusDmgMult = 0;
        } else {
            const int32_t* pData = m_vecOffensiveBonusDamageMultiplier.Base();
            int32_t nMax = m_vecOffensiveBonusDamageMultiplier.Count() - 1;
            const int32_t& rIdx = (nIdx >= nMax) ? nMax : nIdx;
            nBonusDmgMult = (rIdx < 0) ? pData[0] : pData[rIdx];
        }
    } else {
        nBonusDmgMult = 0;
    }

    float flRegen;
    if (HasDefensiveGem()) {
        flRegen = Heart_GetSpecialForLevel(m_vecDefensiveBonusHpRegen, m_iLevel);
    } else {
        flRegen = Heart_GetSpecialForLevel(m_vecBonusHpRegen, m_iLevel);
    }

    int32_t nDeathHealthBonus = HasSupportGem()
        ? Heart_GetSpecialForLevel(m_vecSupportHealthBonus, m_iLevel)
        : 0;

    Server_HeartKVSetInt(pKV, "health_bonus", Heart_GetSpecialForLevel(m_vecHealthBonus, m_iLevel));
    Server_HeartKVSetFloat(pKV, "bonus_hp_regen", flRegen);
    Server_HeartKVSetInt(pKV, "bonus_damage_multiplier", nBonusDmgMult);
    Server_HeartKVSetInt(pKV, "bonus_damage_divisor", Heart_GetSpecialForLevel(m_vecOffensiveBonusDamageDivisor, m_iLevel));
    Server_HeartKVSetInt(pKV, "death_health_bonus", nDeathHealthBonus);
    Server_HeartKVSetInt(pKV, "death_health_aoe", Heart_GetSpecialForLevel(m_vecSupportHealthAoe, m_iLevel));
}
