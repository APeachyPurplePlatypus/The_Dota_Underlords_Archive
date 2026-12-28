// src: RTTI CDAC_Modifier_Synergy_DemonHunter; str "particles/units/heroes/hero_keeper_of_the_light/keeper_of_the_light_illuminate_impact.vpcf"
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "source2/server_dac_modifier_dtors.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_particlemgr.h"

static const int32_t PATTACH_ABSORIGIN_FOLLOW = 1; // src: public SDK particle_parse.h, ParticleAttachment_t
static const int k_nNormalDamagePercent = 100;     // guess: name

// src: schema enum modifierfunction MODIFIER_PROPERTY_TOTALDAMAGEOUTGOING_PERCENTAGE
// server.dll:0x33a2f0 (741 B): more damage against Demons
CModifierFunctionResult CDAC_Modifier_Synergy_DemonHunter::GetModifierTotalDamageOutgoing_Percentage(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pAttacker || !pTarget)
        return 0.0f;
    if (pAttacker != GetModifierParent(this) || pAttacker->m_iTeamNum == pTarget->m_iTeamNum ||
        HasModifierState(pTarget, MODIFIER_STATE_INVULNERABLE))
        return 0.0f;

    if (pTarget->GetKeywords().HasElement(EUnitKeyword_Demon)) {
        CDAC_ParticleManager* pParticles = g_pDACParticleManager;
        pParticles->ReleaseParticleIndex(pParticles->CreateParticle(
            "particles/units/heroes/hero_keeper_of_the_light/keeper_of_the_light_illuminate_impact.vpcf", PATTACH_ABSORIGIN_FOLLOW, pTarget));
        return (float)(GetLevelSpecialValue(m_vecSpecial0, GetSynergyLevel()) - k_nNormalDamagePercent);
    }
    return 0.0f;
}
