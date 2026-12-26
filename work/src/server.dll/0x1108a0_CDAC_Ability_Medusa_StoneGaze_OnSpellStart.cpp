// src: RTTI CDAC_Ability_Medusa_StoneGaze, server.dll vtable slot 245; strings: the modifier, key, sound and particle names below
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_gamerules_w20.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_Medusa_StoneGaze : public CDAC_Ability {
public:
    void OnSpellStart() override;

    // named after the modifier key that each list fills
    CUtlVector<float> m_vecDuration; // +0x538 "duration"
    CUtlVector<float> m_vecStoneDuration; // +0x550 "stone_duration"
    CUtlVector<float> m_vecFaceDuration; // +0x568 "face_duration"
    CUtlVector<float> m_vecSlow; // +0x580 "slow"
    CUtlVector<float> m_vecVisionCone; // +0x598 "vision_cone"
    CUtlVector<float> m_vecBonusPhysicalDamage; // +0x5b0 "bonus_physical_damage"
    CUtlVector<int32_t> m_vecRadius; // +0x5c8 "radius"
};
static_assert(offsetof(CDAC_Ability_Medusa_StoneGaze, m_vecRadius) == 0x5c8, "m_vecRadius");

// server.dll:0x1108a0 (1,393 B)
void CDAC_Ability_Medusa_StoneGaze::OnSpellStart()
{
    if (GetOwnerUnit(this)) {
        KeyValues kv("modifier_medusa_stone_gaze");
        kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
        kv.SetFloat("face_duration", GetLevelSpecialValue(m_vecFaceDuration, m_iLevel));
        kv.SetFloat("stone_duration", GetLevelSpecialValue(m_vecStoneDuration, m_iLevel));
        kv.SetFloat("slow", GetLevelSpecialValue(m_vecSlow, m_iLevel));
        kv.SetFloat("vision_cone", GetLevelSpecialValue(m_vecVisionCone, m_iLevel));
        kv.SetFloat("bonus_physical_damage", GetLevelSpecialValue(m_vecBonusPhysicalDamage, m_iLevel));
        kv.SetInt("radius", GetLevelSpecialValue(m_vecRadius, m_iLevel));
        GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_medusa_stone_gaze", &kv, false);
    }
    ParticleIndex_t nParticle = g_pDACParticleManager->CreateParticle(
        "particles/units/heroes/hero_medusa/medusa_stone_gaze_cast.vpcf", 1, GetOwnerUnit(this));
    g_pDACParticleManager->ReleaseParticleIndex(nParticle);
}
