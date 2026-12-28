// src: RTTI CDAC_Modifier_PositiveFeedback; str "kills_multiplier_for_chance"; schema CDAC_NPC::m_flTotalKills, CModifierParams::nCost
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

void FUN_2b4580(CDAC_NPC* pUnit, float flMana); // src: guess - server.dll:0x2b4580 gives mana to the unit

class CDAC_Modifier_PositiveFeedback : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAbilityFullyCast(const CModifierParams& params);

    float m_flKillsMultiplierForChance; // +0x840 str "kills_multiplier_for_chance"
    CDAC_NPC* m_pUnderlord;             // +0x848 guess: name; 0x3520e0 stores the unit of the team that 0x1c1660 finds
};
static_assert(offsetof(CDAC_Modifier_PositiveFeedback, m_pUnderlord) == 0x848, "m_pUnderlord");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ABILITY_FULLY_CAST
// server.dll:0x352190 (643 B): an ability can come back at once with its mana, the more kills the more often
CModifierFunctionResult CDAC_Modifier_PositiveFeedback::OnAbilityFullyCast(const CModifierParams& params)
{
    CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(params.hunit));
    if (pUnit && pUnit == GetModifierParent(this) && m_pUnderlord) {
        CDAC_Ability* pAbility = static_cast<CDAC_Ability*>(EntityFromHandle(params.hAbility));
        if (pAbility && !pAbility->IsItem()) {
            CDAC_NPC* pCaster = GetModifierCaster(this);
            if (pCaster && RandomFloat(0.0f, 1.0f) <= m_pUnderlord->m_flTotalKills * m_flKillsMultiplierForChance) {
                CDAC_Ability* pCastAbility = static_cast<CDAC_Ability*>(EntityFromHandle(params.hAbility));
                pCastAbility->m_fCooldown = 0.0f;
                pCastAbility->m_flCooldownLength = 0.0f;
                FUN_2b4580(pCaster, (float)params.nCost);
            }
        }
    }
    return 0.0f;
}
