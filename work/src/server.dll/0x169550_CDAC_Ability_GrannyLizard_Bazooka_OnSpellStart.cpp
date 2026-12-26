// src: RTTI CDAC_Ability_GrannyLizard_Bazooka, server.dll vtable slot 245; str "modifier_granny_lizard_bazooka", "min_range",
//      "projectile_count", "projectile_fire_rate", "impact_radius"
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_GrannyLizard_Bazooka : public CDAC_Ability {
public:
    void OnSpellStart() override;

    // src: the ability keys that this class's Spawn loads (0x0d2670_CDAC_Ability_Spawn.cpp)
    CUtlVector<int32_t> m_vecImpactRadius;          // +0x538 "impact_radius"
    CUtlVector<float> m_vecBurnDuration;            // +0x550 "burn_duration"
    CUtlVector<int32_t> m_vecProjectileCount;       // +0x568 "projectile_count"
    CUtlVector<float> m_vecProjectileFireRate;      // +0x580 "projectile_fire_rate"
    CUtlVector<int32_t> m_vecProjectileMinDistance; // +0x598 "projectile_min_distance"
};
static_assert(offsetof(CDAC_Ability_GrannyLizard_Bazooka, m_vecProjectileMinDistance) == 0x598, "m_vecProjectileMinDistance");

// server.dll:0x169550 (937 B): a running barrage is ended before the new one starts
void CDAC_Ability_GrannyLizard_Bazooka::OnSpellStart()
{
    if (CDAC_NPC* pCaster = GetAbilityCaster(this)) {
        if (CDAC_Modifier* pModifier = pCaster->m_pModifierManager->FindModifierByName("modifier_granny_lizard_bazooka", nullptr))
            FUN_2a2d00(pModifier, false);
    }

    KeyValues kv("modifier_granny_lizard_bazooka");
    kv.SetInt("min_range", GetLevelSpecialValue(m_vecProjectileMinDistance, m_iLevel));
    kv.SetFloat("projectile_count", static_cast<float>(GetLevelSpecialValue(m_vecProjectileCount, m_iLevel)));
    kv.SetFloat("projectile_fire_rate", GetLevelSpecialValue(m_vecProjectileFireRate, m_iLevel));
    kv.SetInt("impact_radius", GetLevelSpecialValue(m_vecImpactRadius, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_granny_lizard_bazooka", &kv, false);
}
