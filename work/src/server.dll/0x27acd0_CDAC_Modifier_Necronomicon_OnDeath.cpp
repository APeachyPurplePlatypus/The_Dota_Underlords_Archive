// src: RTTI CDAC_Modifier_Necronomicon, str "max_units" and "summon_unit_id" in OnCreated (server.dll:0x27ac10).
#include "include/dac_modifier_events.h"

// src: guess - server.dll:0x0c8530 resolves CModifierParams::hunit (+0xa0) and checks the NPC flag.
CDAC_NPC* GetModifierEventUnit(const CModifierParams& params);

class CDAC_Modifier_Necronomicon : public CDAC_Modifier {
public:
    int32_t m_nMaxUnits;
    int32_t m_nSummonUnitId;
    CUtlVector<CDAC_NPC*> m_vecSummonedUnits; // src: guess - tracked summons

    CModifierFunctionResult OnDeath(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Necronomicon, m_vecSummonedUnits) == 0x848, "m_vecSummonedUnits");

// src: schema MODIFIER_EVENT_ON_DEATH (+0x600), registered at server.dll:0x27acb0.
CModifierFunctionResult CDAC_Modifier_Necronomicon::OnDeath(const CModifierParams& params)
{
    for (int i = m_vecSummonedUnits.Count() - 1; i >= 0; --i) {
        CDAC_NPC* pUnit = GetModifierEventUnit(params);
        if (m_vecSummonedUnits[i] == pUnit)
            m_vecSummonedUnits.Remove(i);
    }
    return 0.0f;
}
