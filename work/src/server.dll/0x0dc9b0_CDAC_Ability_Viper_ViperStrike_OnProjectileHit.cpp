// src: RTTI CDAC_Ability_Viper_ViperStrike (base CDAC_Ability; vtable server.dll:0xd1a100 slot 255);
//      str "modifier_viper_viper_strike", "modifier_viper_viper_strike_slow", "duration", "bonus_movement_speed",
//      "bonus_attack_speed", "damage", "hero_viper.viperStrikeImpact"; mac552 server 0x35b930 (same statements)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"
#include "../../include/source2/server_dac_ability_cast.h"
#include "../../include/source2/server_dac_ability_viper_viper_strike.h"

// server.dll:0xdc9b0 (787 B): the strike lands: releases the cast particle and slows the target unless it is
// invulnerable or reflects the spell. Always reports the projectile as consumed.
bool CDAC_Ability_Viper_ViperStrike::OnProjectileHit(const DACProjectileHitInfo_t& info)
{
    g_pDACParticleManager->DestroyParticle(m_nFXIndex, false);
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(info.m_hTarget));
    if (!pTarget)
        return true;
    if (HasModifierState(pTarget, MODIFIER_STATE_INVULNERABLE))
        return true;
    if (DAC_TriggerSpellReflect(pTarget, this))
        return true;
    float flDuration = GetLevelSpecialValue(m_vecDuration, m_iLevel);
    KeyValues kv("modifier_viper_viper_strike");
    kv.SetFloat("duration", flDuration);
    kv.SetInt("bonus_movement_speed", GetLevelSpecialValue(m_vecBonusMovementSpeed, m_iLevel));
    kv.SetInt("bonus_attack_speed", GetLevelSpecialValue(m_vecBonusAttackSpeed, m_iLevel));
    kv.SetInt("damage", GetLevelSpecialValue(m_vecDamage, m_iLevel));
    pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_viper_viper_strike_slow", &kv, true);
    DACGameRules()->EmitSoundOnUnit(pTarget, true, "hero_viper.viperStrikeImpact", nullptr, false);
    return true;
}
