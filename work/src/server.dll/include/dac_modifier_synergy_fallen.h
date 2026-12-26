#pragma once
// src: RTTI server.dll vftable 0xdd1798, CDAC_Modifier_Synergy_Fallen derives from CDAC_Modifier_Synergy.
#include "i2_dac_modifier_synergy.h"

class CDAC_Modifier_Synergy_Fallen : public CDAC_Modifier_Synergy {
public:
    CDAC_Modifier_Synergy_Fallen(); // server.dll 0x3772a0
    void OnIntervalThink() override;

    // src: str - OnCreated (0x348ff0) loads these per-level values via LoadKV3IntVector.
    CUtlVector<int32_t> m_vecRadius;
    CUtlVector<int32_t> m_vecHeal;
    CUtlVector<int32_t> m_vecDamageBonusPct;
    CUtlVector<int32_t> m_vecResurrectHpPct;
    CUtlVector<int32_t> m_vecReviveTimes;
    CUtlVector<int32_t> m_vecCopyItems;
    CUtlVector<int32_t> m_vecCopyAbilityCooldowns;
    CUtlVector<int32_t> m_vecCopyItemCooldowns;
};
static_assert(sizeof(CDAC_Modifier_Synergy_Fallen) == 0x910, "Fallen allocation size");
