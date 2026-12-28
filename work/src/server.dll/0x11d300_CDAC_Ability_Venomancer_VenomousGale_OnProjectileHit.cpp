// src: RTTI CDAC_Ability_Venomancer_VenomousGale (vtable slot 255); str "modifier_venomancer_venomous_gale" and its keys,
//      "Hero_Venomancer.VenomousGaleImpact", "particles/units/heroes/hero_venomancer/venomancer_venomous_gale_impact.vpcf"
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_ability_venomancer_venomous_gale.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_game_particle_manager_system.h"

int DAC_ApplyPoison(CBaseEntity* pCaster, CDAC_NPC* pTarget, CDAC_Ability* pAbility); // src: server.dll:0x29dda0

// server.dll:0x11d300 (1,321 B): damages, slows and poisons every unit the gale passes; it flies on
bool CDAC_Ability_Venomancer_VenomousGale::OnProjectileHit(const DACProjectileHitInfo_t& info)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(info.m_hTarget));
    if (pTarget) {
        float flDamage = GetLevelSpecialValue(m_vecProjectileDamage, m_iLevel);
        FUN_2b65f0(GetAbilityCaster(this), pTarget, this, flDamage, 2, 0, 0);
        auto* pParticleManager = GameParticleManager();
        ParticleIndex_t nImpactFX = pParticleManager->CreateParticle("particles/units/heroes/hero_venomancer/venomancer_venomous_gale_impact.vpcf", 1, pTarget);
        pParticleManager->ReleaseParticleIndex(nImpactFX);

        KeyValues kv("modifier_venomancer_venomous_gale");
        kv.SetFloat("duration", GetLevelSpecialValue(m_vecTickDuration, m_iLevel));
        kv.SetInt("movement_slow", GetLevelSpecialValue(m_vecMovementSlow, m_iLevel));
        kv.SetInt("attack_slow", GetLevelSpecialValue(m_vecAttackSlow, m_iLevel));
        kv.SetInt("tick_damage", GetLevelSpecialValue(m_vecTickDamage, m_iLevel));
        kv.SetFloat("tick_interval", GetLevelSpecialValue(m_vecTickInterval, m_iLevel));
        pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_venomancer_venomous_gale", &kv, true);
        DAC_ApplyPoison(GetAbilityCaster(this), pTarget, this);
        DACGameRules()->EmitSoundOnUnit(pTarget, true, "Hero_Venomancer.VenomousGaleImpact", nullptr, false);
    }
    return false;
}
