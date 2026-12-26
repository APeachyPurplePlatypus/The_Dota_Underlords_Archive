// src: RTTI CDAC_Modifier_IgniteOnCrit (bases CDAC_Modifier_Talent, CDAC_Modifier; vtable server.dll:0xdd4c90);
//      str "fire_duration" (OnCreated server.dll:0x351800), "modifier_on_fire", "duration"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x3517f0, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"
#include "../../include/source2/server_dac_attack_records.h"

// src: RTTI .?AVCDAC_Modifier_Talent@@ (intermediate base of the talent modifiers; adds no members before +0x840 and no
//      virtual slots: the derived vtables have the 93 CDAC_Modifier slots). No shared header declares it yet.
class CDAC_Modifier_Talent : public CDAC_Modifier {
};

class CDAC_Modifier_IgniteOnCrit : public CDAC_Modifier_Talent {
public:
    float m_flFireDuration;   // +0x840 str "fire_duration"
    CModifierFunctionResult OnTakeDamage(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_IgniteOnCrit, m_flFireDuration) == 0x840, "m_flFireDuration");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_TAKEDAMAGE (+0x5d0); registered by FUN_3517f0
// server.dll:0x351830 (1023 B, 2 chunks)
CModifierFunctionResult CDAC_Modifier_IgniteOnCrit::OnTakeDamage(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (!pAttacker)
        return 0.0f;
    if (pAttacker != GetModifierParent(this))
        return 0.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pTarget)
        return 0.0f;
    int iRecord = params.iRecord;
    if (iRecord == 0)
        return 0.0f;
    CDAC_AttackRecord* pRecord = g_DACAttackRecordManager.GetRecordByIndex(iRecord);
    if (pRecord && pRecord->m_flCriticalBonus > 1.0f) {
        KeyValues kv("modifier_on_fire");
        kv.SetFloat("duration", m_flFireDuration);
        ToDACNPC(EntityFromHandle(params.htarget))->AddNewModifier(ToDACNPC(EntityFromHandle(params.hattacker)), GetModifierAbility(this), "modifier_on_fire", &kv, false);
    }
    return 0.0f;
}
