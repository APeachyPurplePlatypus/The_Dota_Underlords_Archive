// src: RTTI CDAC_Modifier_TankBuster (bases CDAC_Modifier; vtable server.dll:0xda0758);
//      str "max_health_percent_as_damage" (OnCreated server.dll:0x2903f0)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x290450, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/h6_dac_modifier_function_sums.h"
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../../include/source2/server_gamemodes.h"

class CDAC_Modifier_TankBuster : public CDAC_Modifier {
public:
    CModifierFunctionResult GetProcAttackBonusDamagePure(const CModifierParams& params);

    float m_flMaxHealthPercentAsDamage; // +0x840 str "max_health_percent_as_damage"
};
static_assert(offsetof(CDAC_Modifier_TankBuster, m_flMaxHealthPercentAsDamage) == 0x840, "m_flMaxHealthPercentAsDamage");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PROCATTACK_BONUS_DAMAGE_PURE (+0x100); registered by FUN_290450
// server.dll:0x290700 (577 B)
// The target's maximum health share, scaled by the parent's outgoing-damage percentage when the game mode's
// slot-5 switch is on (the parent lookups are unchecked, as shipped).
CModifierFunctionResult CDAC_Modifier_TankBuster::GetProcAttackBonusDamagePure(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pTarget)
        return 0.0f;
    float flDamage = pTarget->GetMaxHealth() * m_flMaxHealthPercentAsDamage * 0.01f;
    if (g_pDACGameRules->m_pGameMode->AreThreeStarAbilitiesEnabled())
        flDamage *= GetModifierPercentageFactor(GetModifierParent(this)->m_pModifierManager,
                                                MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE, params);
    return flDamage;
}
