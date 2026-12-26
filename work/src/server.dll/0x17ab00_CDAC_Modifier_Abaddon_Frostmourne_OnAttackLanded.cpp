// src: RTTI CDAC_Modifier_Abaddon_Frostmourne (base CDAC_Modifier; vtable server.dll:0xcc8870);
//      str "attack_speed", "min_stacks", "silence_duration" (OnCreated server.dll:0x17a9a0), "modifier_silence", "duration"
// Modifier-function handler of the class (registered by DeclareFunctions, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"

class CDAC_Modifier_Abaddon_Frostmourne : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params);

    int32_t m_nAttackSpeed;       // +0x840 str "attack_speed"
    int32_t m_nMinStacks;         // +0x844 str "min_stacks"
    float m_flSilenceDuration;    // +0x848 str "silence_duration"
    CDAC_NPC* m_pLastTarget;      // +0x850 guess: unit hit by the previous landed attack (the stack count restarts when it changes)
};
static_assert(offsetof(CDAC_Modifier_Abaddon_Frostmourne, m_pLastTarget) == 0x850, "m_pLastTarget");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_LANDED (+0x568)
// server.dll:0x17ab00 (1137 B, 4 chunks)
CModifierFunctionResult CDAC_Modifier_Abaddon_Frostmourne::OnAttackLanded(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (!pAttacker)
        return 0.0f;
    if (pAttacker != GetModifierParent(this))
        return 0.0f;
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pTarget)
        return 0.0f;
    if (!GetModifierCaster(this))
        return 0.0f;
    if (!GetModifierParent(this))
        return 0.0f;
    if (pTarget != m_pLastTarget) {
        m_pLastTarget = pTarget;
        SetStackCount(0);
    }
    IncrementStackCount();
    if (GetStackCount() < m_nMinStacks)
        return 0.0f;
    if (HasModifierState(pTarget, MODIFIER_STATE_MAGIC_IMMUNE))
        return 0.0f;
    if (!HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED)) {
        KeyValues kv("modifier_silence");
        kv.SetFloat("duration", m_flSilenceDuration);
        pTarget->AddNewModifier(GetModifierCaster(this), GetModifierAbility(this), "modifier_silence", &kv, false);
    }
    return 0.0f;
}
