// src: RTTI CDAC_Modifier_Synergy_DemonHunter (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdcc808)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x339700); class in
// work/include/source2/server_dac_modifier_dtors.h.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_modifier_dtors.h"

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_LANDED (+0x568); registered by FUN_339700
// server.dll:0x33a060 (221 B, 3 chunks): the pending critical attack of the parent has landed
CModifierFunctionResult CDAC_Modifier_Synergy_DemonHunter::OnAttackLanded(const CModifierParams& params)
{
    if (m_bCritAttack) {
        CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
        if (pAttacker && pAttacker == GetModifierParent(this))
            m_bCritAttack = false;
    }
    return 0.0f;
}
