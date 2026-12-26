// FUN_29dda0 (server.dll:0x29dda0, 312 B in 3 chunks): free helper shared by the poison abilities / items
// (callers 0x0e0e69, 0x0fa557, 0x11d69c ...). Adds "modifier_poison" from pCaster / pAbility to a living target and
// returns the modifier's stack count.
// src: str "modifier_poison"; CDAC_NPC::AddNewModifier inline wrapper (server.dll:0x2b3190)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "../../include/source2/dac_npc_modifiers.h"

// guess: name. FUN_29dda0
int DAC_ApplyPoison(CBaseEntity* pCaster, CDAC_NPC* pTarget, CDAC_Ability* pAbility)
{
    if (!pCaster || !pTarget || !pTarget->IsAlive())
        return 0;
    KeyValues kv("modifier_poison");
    CDAC_Modifier* pModifier = pTarget->AddNewModifier(pCaster, pAbility, "modifier_poison", &kv, false);
    return pModifier ? pModifier->GetStackCount() : 0;
}
