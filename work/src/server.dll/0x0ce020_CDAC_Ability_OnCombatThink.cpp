// src: RTTI - CDAC_Ability slot 231, inherited by CDAC_Ability_Enno_PoisonSpin.
#include "include/dac_modifier_events.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_dac_underlord_thinker.h"

// src: guess - advance the ability cooldown by one tick, adjusted by the caster's modifiers.
void CDAC_Ability::OnCombatThink()
{
    if (!CanCombatThink() || m_fCooldown <= 0.0f)
        return;

    CModifierParams params;
    SetHandlePartsFromEntity(params.hAbility, this);
    CDAC_NPC* caster = GetAbilityCaster(this);
    const auto* globals = gpGlobals;
    float multiplier = 1.0f / caster->m_pModifierManager->GetDiminishingPercentageFactor(
        MODIFIER_PROPERTY_COOLDOWN_TICKDOWN_MULTIPLIER, params);
    float remaining = m_fCooldown - globals->m_flTickInterval * multiplier;
    m_fCooldown = remaining > 0.0f ? remaining : 0.0f;
}
