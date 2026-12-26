// src: RTTI CDAC_Modifier_Synergy_Insect (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdcfa20; OnCreated slot 68 = 0x33fd00)
// src: str "synergy_keyword", "insect_unit_id", "alternate_insect_unit_id", "num_insects", "miss_chance", "miss_chance_duration", "tick_rate" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Synergy (intermediate base). Every synergy OnCreated reads "synergy_keyword" into +0x848 and
//      stores the game-config synergy lookup for that keyword (g_pDACGameConfigGM vtable slot 29) at +0x840.
#include "include/i2_dac_modifier_synergy.h"

class CDAC_Modifier_Synergy_Insect : public CDAC_Modifier_Synergy {
public:
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_COMBAT_START; registered at +0x788 by FUN_3405a0
    CModifierFunctionResult FUN_340100(const CModifierParams& params);

    CUtlVector<int32_t> m_vecInsectUnitId;          // +0x850 str "insect_unit_id"
    CUtlVector<int32_t> m_vecAlternateInsectUnitId; // +0x868 str "alternate_insect_unit_id"
    CUtlVector<int32_t> m_vecNumInsects;            // +0x880 str "num_insects"
    CUtlVector<float> m_vecMissChance;              // +0x898 str "miss_chance" (float parser FUN_20f080)
    CUtlVector<float> m_vecMissChanceDuration;      // +0x8b0 str "miss_chance_duration"
    CUtlVector<float> m_vecTickRate;                // +0x8c8 str "tick_rate"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Insect, m_vecTickRate) == 0x8c8, "+0x8c8");

// server.dll:0x340100 (116 B): starts the insect think at the level's tick rate
CModifierFunctionResult CDAC_Modifier_Synergy_Insect::FUN_340100(const CModifierParams& params)
{
    m_flThinkInterval = GetSynergyLevelValue(m_vecTickRate, GetSynergyLevel());
    m_flThinkTimeAccumulator = 0.0f;
    return 0.0f;
}
