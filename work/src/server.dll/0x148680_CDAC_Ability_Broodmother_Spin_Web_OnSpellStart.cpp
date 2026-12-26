// src: RTTI CDAC_Ability_Broodmother_Spin_Web, server.dll vtable slot 245; str "modifier_broodmother_spin_web_thinker", "duration",
//      "radius", "debuff_speed", "debuff_attack_speed", "debuff_casting_speed", "position", "Hero_Broodmother.SpinWeb.Cast"
#include "include/dac_modifier_events.h"
#include "include/dac_unit_origin.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/shared_exact_utils_g16.h" // SharedVarArgs
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_Broodmother_Spin_Web : public CDAC_Ability {
public:
    void OnSpellStart() override;

    // named after the modifier key that each list fills
    CUtlVector<float> m_vecDuration;             // +0x538 "duration"
    CUtlVector<int32_t> m_vecRadius;             // +0x550 "radius"
    CUtlVector<int32_t> m_vecDebuffSpeed;        // +0x568 "debuff_speed"
    CUtlVector<int32_t> m_vecDebuffAttackSpeed;  // +0x580 "debuff_attack_speed"
    CUtlVector<int32_t> m_vecDebuffCastingSpeed; // +0x598 "debuff_casting_speed"
};
static_assert(offsetof(CDAC_Ability_Broodmother_Spin_Web, m_vecDebuffCastingSpeed) == 0x598, "m_vecDebuffCastingSpeed");

// server.dll:0x148680 (1,228 B): the web lies on the ground below the target
void CDAC_Ability_Broodmother_Spin_Web::OnSpellStart()
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    Vector vecPosition = UnitOrigin(pTarget);
    vecPosition.z = 0.0f;
    float flDuration = GetLevelSpecialValue(m_vecDuration, m_iLevel);
    int nRadius = GetLevelSpecialValue(m_vecRadius, m_iLevel);
    int nDebuffSpeed = GetLevelSpecialValue(m_vecDebuffSpeed, m_iLevel);
    int nDebuffAttackSpeed = GetLevelSpecialValue(m_vecDebuffAttackSpeed, m_iLevel);
    int nDebuffCastingSpeed = GetLevelSpecialValue(m_vecDebuffCastingSpeed, m_iLevel);
    {
        KeyValues kv("modifier_broodmother_spin_web_thinker");
        kv.SetFloat("duration", flDuration);
        kv.SetInt("radius", nRadius);
        kv.SetInt("debuff_speed", nDebuffSpeed);
        kv.SetInt("debuff_attack_speed", nDebuffAttackSpeed);
        kv.SetInt("debuff_casting_speed", nDebuffCastingSpeed);
        kv.SetString("position", SharedVarArgs("%f %f %f", vecPosition.x, vecPosition.y, vecPosition.z));
        GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_broodmother_spin_web_thinker", &kv, false);
    }
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Broodmother.SpinWeb.Cast", nullptr, false);
}
