// src: disasm (server.dll:0x2b3390, 597 B; callers pass CDAC_NPC* pTarget and CDAC_Ability* pAbility);
//      header work/include/source2/server_dac_ability_cast.h (DAC_TriggerSpellReflect);
//      schema CModifierParams, modifierfunction (MODIFIER_PROPERTY_REFLECT_SPELL = 114,
//      MODIFIER_PROPERTY_ABSORB_SPELL = 113).
// src: guess - evaluates MODIFIER_PROPERTY_REFLECT_SPELL then checks MODIFIER_PROPERTY_ABSORB_SPELL == 1.0f
//      on pTarget->m_pModifierManager.
#include "include/dac_modifier_events.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_dac_ability_cast.h"

// src: guess - evaluates max/override modifier property value (server.dll:0x298d80)
float EvalModifierProperty(CDAC_ModifierManager* pManager, int nFunction, const CModifierParams& params);

inline void TriggerSpellReflectInternal(CDAC_NPC* pTarget, CDAC_Ability* pAbility)
{
    CModifierParams params;
    SetHandlePartsFromEntity(params.hAbility, pAbility);
    EvalModifierProperty(pTarget->m_pModifierManager, MODIFIER_PROPERTY_REFLECT_SPELL, params);
}

bool DAC_TriggerSpellReflect(CDAC_NPC* pTarget, CDAC_Ability* pAbility)
{
    CModifierParams params;
    SetHandlePartsFromEntity(params.hAbility, pAbility);
    TriggerSpellReflectInternal(pTarget, pAbility);
    return EvalModifierProperty(pTarget->m_pModifierManager, MODIFIER_PROPERTY_ABSORB_SPELL, params) == 1.0f;
}
