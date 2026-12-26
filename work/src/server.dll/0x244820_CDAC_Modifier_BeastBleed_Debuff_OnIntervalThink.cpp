// src: RTTI CDAC_Modifier_BeastBleed_Debuff (base CDAC_Modifier; vtable slot 67)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"

class CDAC_Modifier_BeastBleed_Debuff : public CDAC_Modifier {
public:
    void OnIntervalThink() override;

    int m_nDotDamage; // +0x840 src: str "dot_damage" (read by OnCreated server.dll:0x2447e0)
};

// server.dll:0x244820 (374 B): each tick the caster damages the parent for (stacks * per-stack damage).
void CDAC_Modifier_BeastBleed_Debuff::OnIntervalThink()
{
    CDAC_Ability* pAbility = GetModifierAbility(this);
    CDAC_NPC* pParent = GetModifierParent(this);
    CDAC_NPC* pCaster = GetModifierCaster(this);
    FUN_2b65f0(pCaster, pParent, pAbility, (float)(GetStackCount() * m_nDotDamage), 4, 0, 0);
}
