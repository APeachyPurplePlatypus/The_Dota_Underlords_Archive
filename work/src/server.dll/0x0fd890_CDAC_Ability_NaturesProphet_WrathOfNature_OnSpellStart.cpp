// src: RTTI CDAC_Ability_NaturesProphet_WrathOfNature, server.dll vtable slot 245; list names from 0x0d2670_CDAC_Ability_Spawn.cpp
#include "include/dac_modifier_events.h"
#include "include/dac_ability_move_parent.h"
#include "source2/shared_exact_utils_g16.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_gamerules_w20.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_NaturesProphet_WrathOfNature : public CDAC_Ability {
public:
    void OnSpellStart() override;

    uint64_t m_SoundEventGuid; // +0x538
    CUtlVector<int32_t> m_vecJumpRange; // +0x540 "jump_range"
    CUtlVector<int32_t> m_vecJumps; // +0x558 "jumps"
    CUtlVector<int32_t> m_vecDamage; // +0x570 "damage"
    CUtlVector<int32_t> m_vecIncreasePct; // +0x588 "increase_pct"
    CUtlVector<float> m_vecDelay; // +0x5a0 "delay"
    int32_t m_nJumpsLeft; // +0x5b8 "jumps" of the running cast guess: name
};
static_assert(offsetof(CDAC_Ability_NaturesProphet_WrathOfNature, m_vecDelay) == 0x5a0, "m_vecDelay");

// server.dll:0xfd890 (1,303 B)
void CDAC_Ability_NaturesProphet_WrathOfNature::OnSpellStart()
{
    if (!ToDACNPC(EntityFromHandle(m_hCastTarget)))
        return;
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_Furion.WrathOfNature.Cast", nullptr, false);
    m_nJumpsLeft = GetLevelSpecialValue(m_vecJumps, m_iLevel);
    KeyValues kv("modifier_natures_prophet_wrath_of_nature");
    kv.SetPtr("target", ToDACNPC(EntityFromHandle(m_hCastTarget)));
    kv.SetFloat("delay", GetLevelSpecialValue(m_vecDelay, m_iLevel));
    kv.SetInt("jumps", m_nJumpsLeft);
    kv.SetInt("damage", GetLevelSpecialValue(m_vecDamage, m_iLevel));
    kv.SetInt("increase_pct", GetLevelSpecialValue(m_vecIncreasePct, m_iLevel));
    Vector vecPosition = UnitOrigin(GetAbilityMoveParent(this));
    kv.SetString("position", SharedVarArgs("%f %f %f", vecPosition.x, vecPosition.y, vecPosition.z));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_natures_prophet_wrath_of_nature", &kv, false);
}
