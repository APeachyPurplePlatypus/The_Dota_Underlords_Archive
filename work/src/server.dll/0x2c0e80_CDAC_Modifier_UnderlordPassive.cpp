#include "include/w204_dac_entity_lookup.h"

// src: RTTI - CDAC_Modifier_UnderlordPassive, server.dll slot 67
class CDAC_Modifier_UnderlordPassive : public CDAC_Modifier {
public:
    void OnIntervalThink() override;
};

// src: guess - display progress toward the first enabled Underlord ability.
void CDAC_Modifier_UnderlordPassive::OnIntervalThink()
{
    const auto& abilities = GetModifierCaster(this)->m_vecAbilities;
    const auto end = abilities.Base() + abilities.Count();
    for (auto it = abilities.Base(); it != end; ++it) {
        const auto handle = *it;
        CBaseEntity* entity = EntityFromHandle(handle);
        auto ability = entity ? dynamic_cast<CDAC_Ability*>(entity) : nullptr;
        if (!ability->IsUnderlordAbility() || !ability->m_bIsEnabled)
            continue;

        const float remaining = ability->IsAbilityActivatable() ? 0.0f : ability->m_fCooldown;
        const float duration = ability->GetEffectiveCooldown(-1);
        float power;
        if (duration == 0.0f) {
            power = remaining >= 0.0f ? 100.0f : 0.0f;
        } else {
            const float progress = (remaining - duration) / -duration;
            power = (progress < 0.0f ? 0.0f : progress > 1.0f ? 1.0f : progress) * 100.0f;
        }
        GetModifierParent(this)->m_fUnderlordPower = power;
        break;
    }
}
