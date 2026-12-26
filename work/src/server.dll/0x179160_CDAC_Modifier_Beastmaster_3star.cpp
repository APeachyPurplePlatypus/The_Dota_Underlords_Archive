// src: RTTI CDAC_Modifier_Beastmaster_3star (base CDAC_Modifier; vtable server.dll:0xcbedb8);
//      str "damage_reduction" (OnCreated server.dll:0x1790f0, OnRefresh server.dll:0x179120)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x179150, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/gm1_dac_unit_def.h"

class CDAC_Modifier_Beastmaster_3star : public CDAC_Modifier {
public:
    int32_t m_nDamageReduction;   // +0x840 str "damage_reduction"
    CModifierFunctionResult GetModifierIncomingDamage_Percentage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Beastmaster_3star, m_nDamageReduction) == 0x840, "m_nDamageReduction");

// src: schema enum modifierfunction MODIFIER_PROPERTY_INCOMING_DAMAGE_PERCENTAGE (+0x240); registered by FUN_179150
CModifierFunctionResult CDAC_Modifier_Beastmaster_3star::GetModifierIncomingDamage_Percentage(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (!pAttacker || !EntityFromHandle(pAttacker->m_hSummonOwner))
        return 0.0f;
    if (pAttacker->m_bSpecialSummon && GetUnitDef(pAttacker) && GetUnitDef(pAttacker)->m_nDraftTier > 0)
        return 0.0f;
    return (float)-m_nDamageReduction;
}
