// src: RTTI CDAC_Ability_* named below; attachment, modifier, sound and particle names
// Second group of abilities that call CGameParticleManager::SetParticleControlEnt (0x725f60).
#include "server_particle_control_ent_body_ltcg.cpp"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_ability_viper_viper_strike.h"
#include "../server.dll/include/dac_ability_move_parent.h"
#include "../server.dll/include/dac_ability_owner_handles.h"

// server.dll:0xdbd70 (1139 B, slot 243)
void CDAC_Ability_Viper_ViperStrike::OnAbilityPhaseStart()
{
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_viper/viper_viper_strike_warmup.vpcf", 1, GetOwnerUnit(this), nullptr, GetOwnerUnit(this));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetAbilityCaster(this), 5, "attach_wing_barb_1", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 2, GetAbilityCaster(this), 5, "attach_wing_barb_2", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 3, GetAbilityCaster(this), 5, "attach_wing_barb_3", vec3_invalid);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 4, GetAbilityCaster(this), 5, "attach_wing_barb_4", vec3_invalid);
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
}

// Members as in dac_ability_lists.h
class CDAC_Ability_SpiritBreaker_ChargeOfDarkness : public CDAC_Ability {
public:
    virtual void BashTarget(CDAC_NPC* pTarget, int32_t nDamage, float flStunDuration); // slot 271 guess: name

    Vector m_vProjectileLocation;               // +0x538
    CUtlVector<int32_t> m_vecDamage;            // +0x548
    CUtlVector<int32_t> m_vecRadius;            // +0x560
    CUtlVector<int32_t> m_vecCellRadius;        // +0x578
    CUtlVector<int32_t> m_vecUseCellRadius;     // +0x590
    CUtlVector<int32_t> m_vecSpeed;             // +0x5a8
    CUtlVector<float> m_vecStunDuration;        // +0x5c0
    CUtlVector<float> m_vecBashBounceDuration;  // +0x5d8
};

// server.dll:0x2fa330 (1320 B, slot 271)
void CDAC_Ability_SpiritBreaker_ChargeOfDarkness::BashTarget(CDAC_NPC* pTarget, int32_t nDamage, float flStunDuration)
{
    float flBounceDuration = GetLevelSpecialValue(m_vecBashBounceDuration, m_iLevel);
    FUN_2b65f0(GetAbilityCaster(this), pTarget, this, (float)nDamage, 2, 0, 0);
    ParticleIndex_t nFXIndex = GameParticleManager()->CreateParticle("particles/units/heroes/hero_spirit_breaker/spirit_breaker_greater_bash.vpcf", 2, pTarget);
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 0, pTarget, 5, "attach_hitloc", UnitOrigin(pTarget));
    GameParticleManager()->SetParticleControlEnt(nFXIndex, 1, GetAbilityMoveParent(this), 1, nullptr, vec3_invalid);
    GameParticleManager()->ReleaseParticleIndex(nFXIndex);
    DACGameRules()->EmitSoundOnUnit(pTarget, true, "Hero_Spirit_Breaker.GreaterBash", nullptr, false);
    KeyValues kvStun("modifier_stunned");
    kvStun.SetFloat("duration", flStunDuration);
    if (!HasModifierState(pTarget, MODIFIER_STATE_MAGIC_IMMUNE))
        pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_stunned", &kvStun, false);
    KeyValues kvBounce("modifier_spirit_breaker_charge_of_darkness_bounce");
    kvBounce.SetFloat("duration", flBounceDuration);
    pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_spirit_breaker_charge_of_darkness_bounce", &kvBounce, false);
}
