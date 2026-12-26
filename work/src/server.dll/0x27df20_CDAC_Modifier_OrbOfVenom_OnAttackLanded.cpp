// src: RTTI CDAC_Modifier_OrbOfVenom (base CDAC_Modifier; vtable server.dll:0xd8c7c8);
//      str "dps", "venom_duration", "support_multiplier", "defensive_wound", "defensive_aspdslow", "offensive_dps"
//      (OnCreated FUN_27dda0, OnRefresh FUN_27de50)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

// src: FUN_29dda0 (applies the orb's poison from pAttacker to pTarget with the modifier's ability)
void FUN_29dda0(CDAC_NPC* pAttacker, CDAC_NPC* pTarget, CDAC_Ability* pAbility);

class CDAC_Modifier_OrbOfVenom : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params);
};

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_LANDED (+0x568); registered by FUN_27df10 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_OrbOfVenom::OnAttackLanded(const CModifierParams& params)
{
    if (GetModifierParent(this) != EntityFromHandle(params.hattacker))
        return 0.0f;
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (HasModifierState(pAttacker, MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (!pTarget || pTarget->m_iTeamNum == pAttacker->m_iTeamNum)
        return 0.0f;
    if (FUN_2b1cd0(pAttacker))
        return 0.0f;
    FUN_29dda0(pAttacker, pTarget, GetModifierAbility(this));
    return 0.0f;
}
