// src: RTTI CDAC_Modifier_Dazzle_3star_Buff (base CDAC_Modifier; vtable server.dll:0xcc8290);
//      str "never_die_duration" (OnCreated server.dll:0x175cd0), "modifier_dazzle_3star_dying"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x175d30, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"

class CDAC_Modifier_Dazzle_3star_Buff : public CDAC_Modifier {
public:
    CModifierFunctionResult OnTakeDamageAlways(const CModifierParams& params);

    float m_flNeverDieDuration;   // +0x840 str "never_die_duration"
    bool m_bTriggered;            // +0x844 guess: set once the killing blow has been turned into "modifier_dazzle_3star_dying"
};
static_assert(offsetof(CDAC_Modifier_Dazzle_3star_Buff, m_bTriggered) == 0x844, "m_bTriggered");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_TAKEDAMAGE_ALWAYS (+0x7b0); registered by FUN_175d30
// server.dll:0x175de0 (951 B, 3 chunks)
CModifierFunctionResult CDAC_Modifier_Dazzle_3star_Buff::OnTakeDamageAlways(const CModifierParams& params)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pTarget || pTarget != GetModifierParent(this))
        return 0.0f;
    if (m_bTriggered)
        return 0.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (!params.bIsKillingBlow)
        return 0.0f;
    if (GetModifierParent(this)->m_iHealth < 2) {
        m_bTriggered = true;
        KeyValues kv("modifier_dazzle_3star_dying");
        kv.SetFloat("never_die_duration", m_flNeverDieDuration);
        GetModifierParent(this)->AddNewModifier(GetModifierCaster(this), GetModifierAbility(this), "modifier_dazzle_3star_dying", &kv, false);
    }
    return 0.0f;
}
