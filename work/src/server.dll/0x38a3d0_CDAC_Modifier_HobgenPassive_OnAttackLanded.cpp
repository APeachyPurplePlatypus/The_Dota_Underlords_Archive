// src: RTTI CDAC_Modifier_HobgenPassive (base CDAC_Modifier; vtable server.dll:0xe08578);
//      str "tick_amount", "hype_per_unit_burning" (OnCreated server.dll:0x38a7c0), "modifier_on_fire", "duration"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x389f50, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"

class CDAC_Modifier_HobgenPassive : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params);

    float m_flTickAmount;         // +0x840 str "tick_amount"
    float m_flHypePerUnitBurning; // +0x844 str "hype_per_unit_burning"
};
static_assert(offsetof(CDAC_Modifier_HobgenPassive, m_flHypePerUnitBurning) == 0x844, "m_flHypePerUnitBurning");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_LANDED (+0x568); registered by FUN_389f50
// server.dll:0x38a3d0 (998 B, 3 chunks)
CModifierFunctionResult CDAC_Modifier_HobgenPassive::OnAttackLanded(const CModifierParams& params)
{
    if (!HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED)) {
        CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
        if (pAttacker && pAttacker == GetModifierParent(this)) {
            CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
            if (pTarget) {
                CDAC_Modifier* pOnFire = pTarget->m_pModifierManager->FindModifierByName("modifier_on_fire", nullptr);
                if (!pOnFire || pOnFire->GetDuration() != -1.0f) {
                    KeyValues kv("modifier_on_fire");
                    kv.SetFloat("duration", 3.0f);
                    ToDACNPC(EntityFromHandle(params.htarget))->AddNewModifier(GetModifierParent(this), GetModifierAbility(this), "modifier_on_fire", &kv, false);
                }
            }
        }
    }
    return 0.0f;
}
