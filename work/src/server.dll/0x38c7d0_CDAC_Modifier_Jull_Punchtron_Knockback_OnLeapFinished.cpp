// src: RTTI CDAC_Modifier_Jull_Punchtron_Knockback (vtable slot 93 = server.dll:0x38c7d0; identical code folding:
//      the same body is slot 93 of CDAC_Modifier_Hobgen_Shockwave, and both classes share OnCreated 0x38c790)
// src: str "stun_duration" (OnCreated), "modifier_stunned", "duration"
// The knock-back ends: the parent is stunned for the duration the modifier was created with.
#include "include/ut2_dac_modifier_leap.h"
#include "../../include/source2/dac_npc_modifiers.h"

class CDAC_Modifier_Jull_Punchtron_Knockback : public CDAC_Modifier_Assassin_Leap {
public:
    void OnLeapFinished() override;

    float m_flStunDuration; // +0x880 str "stun_duration"
};
static_assert(offsetof(CDAC_Modifier_Jull_Punchtron_Knockback, m_flStunDuration) == 0x880, "m_flStunDuration");

// server.dll:0x38c7d0 (524 B)
void CDAC_Modifier_Jull_Punchtron_Knockback::OnLeapFinished()
{
    KeyValues kv("modifier_stunned");
    kv.SetFloat("duration", m_flStunDuration);
    LookupModifierParent(this)->AddNewModifier(LookupModifierCaster(this), LookupModifierAbility(this), "modifier_stunned", &kv, false);
}
