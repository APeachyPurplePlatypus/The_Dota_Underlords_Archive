// src: RTTI CDAC_Modifier_Synergy_Shaman_Old (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdcee60);
//      str "synergy_keyword", "mana_dampen" (OnCreated FUN_333fe0)
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Synergy; every synergy OnCreated fills +0x840/+0x848 the same way.
#include "include/i2_dac_modifier_synergy.h"

// guess: per-level value lookup shared by the synergy handlers (no value for an empty list; the index is the synergy
//        level - 1 clamped to the last entry, a negative index reads the first entry)
class CDAC_Modifier_Synergy_Shaman_Old : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecManaDampen;   // +0x850 str "mana_dampen" (per synergy level, int parser FUN_20f210)
    CModifierFunctionResult FUN_334070(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Synergy_Shaman_Old, m_vecManaDampen) == 0x850, "m_vecManaDampen");

// src: schema enum modifierfunction MODIFIER_PROPERTY_MP_FROM_DAMAGE_INCOMING_AMPLIFY_PERCENTAGE (+0x220); registered by FUN_334200
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Synergy_Shaman_Old::FUN_334070(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_HEXED)
        || HasModifierState(GetModifierParent(this), MODIFIER_STATE_STUNNED)
        || HasModifierState(GetModifierParent(this), MODIFIER_STATE_SILENCED))
        return -GetSynergyLevelValue(m_vecManaDampen, GetSynergyLevel());
    return 0.0f;
}
