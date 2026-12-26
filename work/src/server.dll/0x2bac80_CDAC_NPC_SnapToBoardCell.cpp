// src: schema CBaseEntity::m_pGameSceneNode (+0x1a0), CGameSceneNode abs origin (+0x108); board constants
//      0.0078125 / 4.0 (server.dll:0xfb5f78 / 0xfb632c); callees server.dll:0x0b49a0, 0x759bd0.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/nc1_dac_npc_callees.h"

// server.dll:0x2bac80 (334 B)
// guess: free-function form and meaning-derived file name (SnapToBoardCell); see include/nc1_dac_npc_callees.h.
void FUN_2bac80(CDAC_NPC* pUnit)
{
    DACBoardCell_t cell = WorldToBoardCell(pUnit->m_pGameSceneNode->GetAbsOrigin());
    SetAbsOrigin(pUnit, BoardCellToWorld(cell));
}
