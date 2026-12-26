// src: schema CBaseEntity::m_iTeamNum (+0x23f), CDAC_NPC::m_nUnitState64 (+0x450), CDAC_ModifierManager
//      m_nHasTruesightForTeam (+0x130) / m_nHasTruesightForTeamValid (+0x132); schema enum modifierstate
//      (MODIFIER_STATE_INVISIBLE 7, MODIFIER_STATE_TRUESIGHT_IMMUNE 32); callers server.dll:0x106b60, 0x15fbf0,
//      0x160910, 0x2f0a30.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/nc1_dac_npc_callees.h"

// server.dll:0x2bb410 (278 B, 7 chunks)
// guess: free-function form and meaning-derived file name (IsInvisibleTo); see include/nc1_dac_npc_callees.h.
bool FUN_2bb410(CDAC_NPC* pUnit, CDAC_NPC* pViewer)
{
    int nTeam = pViewer->m_iTeamNum;
    if (pUnit->m_iTeamNum == nTeam)
        return false;
    if (HasModifierState(pUnit, MODIFIER_STATE_TRUESIGHT_IMMUNE) || !HasTruesightForTeam(pUnit->m_pModifierManager, nTeam))
        return HasModifierState(pUnit, MODIFIER_STATE_INVISIBLE);
    return false;
}
