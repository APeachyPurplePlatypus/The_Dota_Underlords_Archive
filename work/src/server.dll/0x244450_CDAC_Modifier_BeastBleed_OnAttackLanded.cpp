// src: RTTI CDAC_Modifier_BeastBleed (base CDAC_Modifier; vtable server.dll:0xd55018);
//      str "dot_damage", "dot_duration" (OnCreated server.dll:0x244390), "modifier_beast_bleed_debuff", "duration"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x244440, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"

class CDAC_Modifier_BeastBleed : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params);

    int32_t m_nDotDamage;     // +0x840 str "dot_damage"
    float m_flDotDuration;    // +0x844 str "dot_duration"
};
static_assert(offsetof(CDAC_Modifier_BeastBleed, m_flDotDuration) == 0x844, "m_flDotDuration");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_LANDED (+0x568); registered by FUN_244440
// server.dll:0x244450 (810 B)
CModifierFunctionResult CDAC_Modifier_BeastBleed::OnAttackLanded(const CModifierParams& params)
{
    if (GetModifierParent(this) != EntityFromHandle(params.hattacker))
        return 0.0f;
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (HasModifierState(pAttacker, MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (!pTarget)
        return 0.0f;
    if (pTarget->m_iTeamNum == pAttacker->m_iTeamNum)
        return 0.0f;
    if (FUN_2b1cd0(pAttacker))
        return 0.0f;
    KeyValues kv("modifier_beast_bleed_debuff");
    kv.SetFloat("duration", m_flDotDuration);
    kv.SetInt("dot_damage", m_nDotDamage);
    pTarget->AddNewModifier(pAttacker, GetModifierAbility(this), "modifier_beast_bleed_debuff", &kv, false);
    return 0.0f;
}
