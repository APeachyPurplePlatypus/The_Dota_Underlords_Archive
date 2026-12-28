// src: RTTI CDAC_Ability_Earth_Spirit_Geomagnetic_Grip (slot 255); str "modifier_earth_spirit_geomagnetic_grip_debuff", "modifier_spiritbrother"
#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_ability_geomagnetic_grip.h"
#include "source2/server_dac_modifier_storm_ball_lightning.h"

const int k_nThreeStarRank = 3;     // guess: name
const int k_nMagicalDamageType = 2; // guess: name

// server.dll:0x163800 (1521 B): the pulled unit is hurt and silenced, with three stars stunned too; at the end of the flight the spirits join in.
bool CDAC_Ability_Earth_Spirit_Geomagnetic_Grip::OnProjectileHit(const DACProjectileHitInfo_t& info)
{
    CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(info.m_hTarget));
    if (pUnit) {
        const float flDamage = GetLevelSpecialValue(m_vecDamage, m_iLevel);
        FUN_2b65f0(GetAbilityCaster(this), pUnit, this, flDamage, k_nMagicalDamageType, 0, 0);

        KeyValues kv("modifier_earth_spirit_geomagnetic_grip_debuff");
        kv.AddFloat("duration", GetLevelSpecialValue(m_vecSilenceDuration, m_iLevel));
        pUnit->AddNewModifier(GetAbilityCaster(this), this, "modifier_earth_spirit_geomagnetic_grip_debuff", &kv, false);

        if (DACGameRules()->m_pGameMode->AreThreeStarAbilitiesEnabled() && GetAbilityCaster(this)->m_nRank == k_nThreeStarRank) {
            KeyValues kvStun("modifier_stunned");
            kvStun.AddFloat("duration", GetLevelSpecialValue(m_vecStunDuration, m_iLevel));
            pUnit->AddNewModifier(GetAbilityCaster(this), this, "modifier_stunned", &kvStun, false);
        }
        DACGameRules()->EmitSoundOnUnit(pUnit, true, "Hero_EarthSpirit.GeomagneticGrip.Damage", nullptr, false);
    } else {
        CDAC_Modifier* pSpirit = GetAbilityCaster(this)->m_pModifierManager->FindModifierByName("modifier_spiritbrother", nullptr);
        if (pSpirit)
            DACStormBallLightningDetail::SpiritBrotherTrigger(pSpirit, true);
    }
    return false;
}
