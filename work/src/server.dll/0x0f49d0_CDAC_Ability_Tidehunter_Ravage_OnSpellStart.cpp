// src: RTTI CDAC_Ability_Tidehunter_Ravage, server.dll vtable slot 245; strings: the modifier, key, sound and particle names below
#include "include/dac_modifier_events.h"
#include "include/dac_unit_origin.h"
#include "source2/shared_exact_utils_g16.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_gamerules_w20.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_Tidehunter_Ravage : public CDAC_Ability {
public:
    void OnSpellStart() override;

    // named after the modifier key that each list fills
    CUtlVector<int32_t> m_vecDamage; // +0x538 "damage"
    CUtlVector<int32_t> m_vecSpeed; // +0x550 "speed"
    CUtlVector<int32_t> m_vecSize; // +0x568 "size"
    CUtlVector<float> m_vecStunDuration; // +0x580 "stun_duration"
};
static_assert(offsetof(CDAC_Ability_Tidehunter_Ravage, m_vecStunDuration) == 0x580, "m_vecStunDuration");

// server.dll:0xf49d0 (1,417 B)
void CDAC_Ability_Tidehunter_Ravage::OnSpellStart()
{
    KeyValues kv("modifier_tidehunter_ravage_thinker");
    kv.SetFloat("stun_duration", GetLevelSpecialValue(m_vecStunDuration, m_iLevel));
    kv.SetInt("damage", GetLevelSpecialValue(m_vecDamage, m_iLevel));
    kv.SetInt("speed", GetLevelSpecialValue(m_vecSpeed, m_iLevel));
    kv.SetInt("size", GetLevelSpecialValue(m_vecSize, m_iLevel));
    kv.SetString("position", SharedVarArgs("%f %f %f", UnitOrigin(GetAbilityCaster(this)).x, UnitOrigin(GetAbilityCaster(this)).y,
                                           UnitOrigin(GetAbilityCaster(this)).z));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_tidehunter_ravage_thinker", &kv, false);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Ability.Ravage", nullptr, false);
}
