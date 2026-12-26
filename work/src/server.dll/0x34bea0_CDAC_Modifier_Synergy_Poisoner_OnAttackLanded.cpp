// src: RTTI CDAC_Modifier_Synergy_Poisoner (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdd2070);
//      str "synergy_keyword", "attack_speed_loss_per_stack" (OnCreated server.dll:0x34be00), "modifier_poison",
//      "attack_speed_slow"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x34be90, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/i2_dac_modifier_synergy.h"
#include "../../include/source2/tier1/keyvalues.h"

// server.dll:0x29dda0: adds a "modifier_poison" stack from pCaster to pTarget for pAbility (builds its own KeyValues;
// receives three arguments: rcx, rdx, r8).
// guess: name
void DAC_ApplyPoison(CDAC_NPC* pCaster, CDAC_NPC* pTarget, CDAC_Ability* pAbility); // src: server.dll:0x29dda0

class CDAC_Modifier_Synergy_Poisoner : public CDAC_Modifier_Synergy {
public:
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params);

    CUtlVector<int32_t> m_vecAttackSpeedLossPerStack;   // +0x850 str "attack_speed_loss_per_stack" (per synergy level)
};
static_assert(offsetof(CDAC_Modifier_Synergy_Poisoner, m_vecAttackSpeedLossPerStack) == 0x850, "m_vecAttackSpeedLossPerStack");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_LANDED (+0x568); registered by FUN_34be90
// server.dll:0x34bea0 (813 B)
// The stack KeyValues is filled and destroyed here without being passed on: the shipped call to 0x29dda0 sets
// rcx / rdx / r8 only.
CModifierFunctionResult CDAC_Modifier_Synergy_Poisoner::OnAttackLanded(const CModifierParams& params)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (pTarget && pAttacker && EntityFromHandle(params.hattacker) == GetModifierParent(this)
        && EntityFromHandle(params.hattacker)->m_iTeamNum != pTarget->m_iTeamNum && !FUN_2b1cd0(pAttacker)
        && !HasModifierState(pTarget, MODIFIER_STATE_MAGIC_IMMUNE)) {
        KeyValues kv("modifier_poison");
        kv.SetInt("attack_speed_slow", GetSynergyLevelValue(m_vecAttackSpeedLossPerStack, GetSynergyLevel()));
        DAC_ApplyPoison(GetModifierParent(this), pTarget, GetModifierAbility(this));
    }
    return 0.0f;
}
