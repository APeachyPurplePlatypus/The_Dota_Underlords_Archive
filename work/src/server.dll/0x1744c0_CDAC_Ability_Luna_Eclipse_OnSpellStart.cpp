// src: RTTI CDAC_Ability_Luna_Eclipse, server.dll vtable slot 245; str "modifier_luna_eclipse", "position", "bAreaTarget", "radius",
//      "beams", "beam_damage", "hit_count", "beam_stun", "beam_interval", "Hero_Luna.Eclipse.Cast"
#include "include/dac_modifier_events.h"
#include "include/dac_unit_origin.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/shared_exact_utils_g16.h" // SharedVarArgs
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_Luna_Eclipse : public CDAC_Ability {
public:
    void OnSpellStart() override;

    // named after the modifier key that each list fills
    CUtlVector<int32_t> m_vecRadius;     // +0x538 "radius"
    CUtlVector<int32_t> m_vecBeams;      // +0x550 "beams"
    CUtlVector<int32_t> m_vecHitCount;   // +0x568 "hit_count"
    CUtlVector<int32_t> m_vecBeamDamage; // +0x580 "beam_damage"
    CUtlVector<float> m_vecBeamStun;     // +0x598 "beam_stun"
    CUtlVector<float> m_vecBeamInterval; // +0x5b0 "beam_interval"
};
static_assert(offsetof(CDAC_Ability_Luna_Eclipse, m_vecBeamInterval) == 0x5b0, "m_vecBeamInterval");

// server.dll:0x1744c0 (1,336 B)
void CDAC_Ability_Luna_Eclipse::OnSpellStart()
{
    KeyValues kv("modifier_luna_eclipse");
    const Vector& vecPosition = UnitOrigin(GetAbilityCaster(this));
    kv.SetString("position", SharedVarArgs("%f %f %f", vecPosition.x, vecPosition.y, vecPosition.z));
    kv.SetInt("bAreaTarget", 0);
    kv.SetInt("radius", GetLevelSpecialValue(m_vecRadius, m_iLevel));
    kv.SetInt("beams", GetLevelSpecialValue(m_vecBeams, m_iLevel));
    kv.SetInt("beam_damage", GetLevelSpecialValue(m_vecBeamDamage, m_iLevel));
    kv.SetInt("hit_count", GetLevelSpecialValue(m_vecHitCount, m_iLevel));
    kv.SetFloat("beam_stun", GetLevelSpecialValue(m_vecBeamStun, m_iLevel));
    kv.SetFloat("beam_interval", GetLevelSpecialValue(m_vecBeamInterval, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_luna_eclipse", &kv, false);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Luna.Eclipse.Cast", nullptr, false);
}
