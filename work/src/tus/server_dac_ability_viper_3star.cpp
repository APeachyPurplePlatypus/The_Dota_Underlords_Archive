// src: RTTI and strings; server.dll:0x178040

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_ability_item_dtors.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"

// The strike slows its target, as the one of Viper Strike.
bool CDAC_Ability_Viper_3star::OnProjectileHit(const DACProjectileHitInfo_t& info) {
    g_pDACParticleManager->DestroyParticle(m_nFXIndex, false);
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(info.m_hTarget));
    if (pTarget && !HasModifierState(pTarget, MODIFIER_STATE_INVULNERABLE) && !DAC_TriggerSpellReflect(pTarget, this)) {
        float flDuration = GetLevelSpecialValue(m_vecDebuffDuration, m_iLevel);
        KeyValues kv("modifier_viper_viper_strike");
        kv.SetFloat("duration", flDuration);
        kv.SetInt("bonus_movement_speed", -GetLevelSpecialValue(m_vecBonusMovementSpeed, m_iLevel));
        kv.SetInt("bonus_attack_speed", -GetLevelSpecialValue(m_vecBonusAttackSpeed, m_iLevel));
        kv.SetInt("damage", GetLevelSpecialValue(m_vecDamage, m_iLevel));
        pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_viper_viper_strike_slow", &kv, true);
        DACGameRules()->EmitSoundOnUnit(pTarget, true, "hero_viper.viperStrikeImpact", nullptr, false);
    }
    return true;
}
