// src: RTTI CDAC_Modifier_Synergy_Elf_Buff (base CDAC_Modifier; vtable server.dll:0xdca478; OnCreated slot 68 = 0x33bf70)
// src: str "evasion_bonus", "attack_speed" (OnCreated KeyValues keys)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Synergy_Elf_Buff : public CDAC_Modifier {
public:
    // src: schema enum modifierfunction MODIFIER_PROPERTY_EVASION_CONSTANT; registered at +0x260 by FUN_2f3dc0
    CModifierFunctionResult GetModifierEvasion_Constant(const CModifierParams& params);

    int32_t m_nEvasionBonus; // +0x840 str "evasion_bonus"
    int32_t m_nAttackSpeed;  // +0x844 str "attack_speed"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Elf_Buff, m_nEvasionBonus) == 0x840, "+0x840");

// server.dll:0x33bfc0 (462 B): no evasion while the parent is rooted, blind, hexed or stunned. Shipped code expands
// a full parent lookup for each state test of the one condition.
CModifierFunctionResult CDAC_Modifier_Synergy_Elf_Buff::GetModifierEvasion_Constant(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_ROOTED) ||
        HasModifierState(GetModifierParent(this), MODIFIER_STATE_BLIND) ||
        HasModifierState(GetModifierParent(this), MODIFIER_STATE_HEXED) ||
        HasModifierState(GetModifierParent(this), MODIFIER_STATE_STUNNED))
        return 0.0f;
    return (float)m_nEvasionBonus;
}
