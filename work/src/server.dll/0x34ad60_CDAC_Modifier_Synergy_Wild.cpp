// src: RTTI CDAC_Modifier_Synergy_Wild (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdd0ec8);
//      str "synergy_keyword", "summon_id", "summon_delay" (OnCreated FUN_34ac80)
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Synergy; every synergy OnCreated fills +0x840/+0x848 the same way.
#include "include/i2_dac_modifier_synergy.h"

// guess: per-synergy-level value lookup shared by the synergy handlers (level 1 is element 0, clamped to the last element;
//        an empty table yields 0). Local helper, not a recovered function.
template <class T>
static inline T ValueForLevel(const CUtlVector<T>& vecValues, int nLevel)
{
    int i = nLevel - 1;
    if (vecValues.Count() == 0)
        return 0;
    i = (i < vecValues.Count() - 1) ? i : vecValues.Count() - 1;
    if (i < 0)
        return vecValues[0];
    return vecValues[i];
}

class CDAC_Modifier_Synergy_Wild : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecSummonId;     // +0x850 str "summon_id" (per synergy level, int parser FUN_20f210)
    CUtlVector<float> m_vecSummonDelay;    // +0x868 str "summon_delay" (float parser FUN_20f080)
    CModifierFunctionResult FUN_34ad60(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Synergy_Wild, m_vecSummonDelay) == 0x868, "m_vecSummonDelay");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_COMBAT_START (+0x788); registered by FUN_34ad50 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Synergy_Wild::FUN_34ad60(const CModifierParams& params)
{
    m_flThinkInterval = ValueForLevel(m_vecSummonDelay, GetSynergyLevel());
    m_flThinkTimeAccumulator = 0.0f;
    return 0.0f;
}
