// src: RTTI (.?AVCDAC_Item_HornOfTheAlpha@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_item_horn_of_the_alpha.h);
//      str ("summon_unit_id", "summon_range", "summon_cooldown", "summon_duration", "bonus_attack_count", "bonus_max_hp");
//      reads dac_item_dtors.h and server_entities.h read-only.
// Reconstructed Source 2 server CDAC_Item_HornOfTheAlpha method (1 RVA / 560 B):
//   PopulateIntrinsicModifierKV (0x2704a0, 560 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_item_horn_of_the_alpha.h"

template <typename T>
static inline T Horn_GetSpecialForLevel(const CUtlVectorRaw& vec, int32_t nLevel) {
    int32_t nIdx = nLevel - 1;
    if (vec.m_Size == 0) {
        return static_cast<T>(0);
    }
    int32_t nMax = vec.m_Size - 1;
    const int32_t& rIdx = (nIdx >= nMax) ? nMax : nIdx;
    if (rIdx < 0) {
        return static_cast<const T*>(vec.m_Memory.m_pMemory)[0];
    }
    return static_cast<const T*>(vec.m_Memory.m_pMemory)[rIdx];
}

// server.dll:0x2704a0 (560 B)
void CDAC_Item_HornOfTheAlpha::PopulateIntrinsicModifierKV(KeyValues* pKV) {
    int32_t nBonusAttackCount;
    if (HasOffensiveGem()) {
        int32_t nIdx = m_iLevel - 1;
        if (m_vecSpecial[4].m_Size == 0) {
            nBonusAttackCount = 0;
        } else {
            const int32_t* pData = static_cast<const int32_t*>(m_vecSpecial[4].m_Memory.m_pMemory);
            int32_t nMax = m_vecSpecial[4].m_Size - 1;
            const int32_t& rIdx = (nIdx >= nMax) ? nMax : nIdx;
            nBonusAttackCount = (rIdx < 0) ? pData[0] : pData[rIdx];
        }
    } else {
        nBonusAttackCount = 0;
    }
    int32_t nBonusMaxHP = HasDefensiveGem() ? Horn_GetSpecialForLevel<int32_t>(m_vecSpecial[5], m_iLevel) : 0;
    Server_HornKVSetInt(pKV, "summon_unit_id", Horn_GetSpecialForLevel<int32_t>(m_vecSpecial[0], m_iLevel));
    Server_HornKVSetInt(pKV, "summon_range", Horn_GetSpecialForLevel<int32_t>(m_vecSpecial[1], m_iLevel));
    Server_HornKVSetFloat(pKV, "summon_cooldown", Horn_GetSpecialForLevel<float>(m_vecSpecial[2], m_iLevel));
    Server_HornKVSetFloat(pKV, "summon_duration", Horn_GetSpecialForLevel<float>(m_vecSpecial[3], m_iLevel));
    Server_HornKVSetInt(pKV, "bonus_attack_count", nBonusAttackCount);
    Server_HornKVSetInt(pKV, "bonus_max_hp", nBonusMaxHP);
}
