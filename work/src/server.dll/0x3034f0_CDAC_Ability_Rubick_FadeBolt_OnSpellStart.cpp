// src: RTTI CDAC_Ability_Rubick_FadeBolt, server.dll vtable slot 245; str "modifier_rubick_fade_bolt", "target", "delay",
//      "debuff_duration", "damage_reduction_pct", "damage", "jumps", "jump_range", "Hero_Rubick.FadeBolt.Cast"
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_gamerules_w20.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_Rubick_FadeBolt : public CDAC_Ability {
public:
    void OnSpellStart() override;

    // named after the modifier key that each list fills
    CUtlVector<int32_t> m_vecJumpRange;          // +0x538 "jump_range"
    CUtlVector<int32_t> m_vecJumps;              // +0x550 "jumps"
    CUtlVector<float> m_vecDebuffDuration;       // +0x568 "debuff_duration"
    CUtlVector<int32_t> m_vecDamage;             // +0x580 "damage"
    CUtlVector<int32_t> m_vecDamageReductionPct; // +0x598 "damage_reduction_pct"
};
static_assert(offsetof(CDAC_Ability_Rubick_FadeBolt, m_vecDamageReductionPct) == 0x598, "m_vecDamageReductionPct");

// server.dll:0x3034f0 (1,171 B)
void CDAC_Ability_Rubick_FadeBolt::OnSpellStart()
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    if (!pTarget)
        return;

    KeyValues kv("modifier_rubick_fade_bolt");
    kv.SetPtr("target", pTarget);
    kv.SetFloat("delay", 0.25f);
    kv.SetFloat("debuff_duration", GetLevelSpecialValue(m_vecDebuffDuration, m_iLevel));
    kv.SetInt("damage_reduction_pct", GetLevelSpecialValue(m_vecDamageReductionPct, m_iLevel));
    kv.SetInt("damage", GetLevelSpecialValue(m_vecDamage, m_iLevel));
    kv.SetInt("jumps", GetLevelSpecialValue(m_vecJumps, m_iLevel));
    kv.SetInt("jump_range", GetLevelSpecialValue(m_vecJumpRange, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_rubick_fade_bolt", &kv, false);
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Rubick.FadeBolt.Cast", nullptr, false);
}
