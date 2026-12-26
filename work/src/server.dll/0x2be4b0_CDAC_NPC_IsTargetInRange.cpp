// src: RTTI .?AVCDAC_NPC@@ (vtable slot 229, server.dll:0x2be4b0);
//      schema CDAC_NPC::m_pFollowTarget (+0x878), m_nFollowDistance (+0x880), m_nUnitState64 (+0x450);
//      schema CBaseEntity::m_pGameSceneNode (+0x1a0), CGameSceneNode abs origin (+0x108);
//      callees server.dll:0x2b0a60 (GetAttackRange), server.dll:0x0b49a0 (CGameSceneNode::UpdateWorldSpace).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.

#include <stdlib.h>
#include "include/dac_modifier_events.h"
#include "include/h4_dac_board_cell.h"
#include "source2/mathlib/vector_inlines.h"

int GetAttackRange(CDAC_NPC* pUnit); // src: server.dll:0x2b0a60 guess: name

// server.dll:0x2be4b0 (848 B, 5 chunks)
// guess: name IsTargetInRange (server_entities.h slot 229)
bool CDAC_NPC::IsTargetInRange(CDAC_NPC* pTarget, int nExtraRange)
{
    if (!pTarget)
        return false;

    if (nExtraRange == -1)
        nExtraRange = GetAttackRange(this);

    if (m_pFollowTarget) {
        CBaseEntity* pFollow = static_cast<CBaseEntity*>(m_pFollowTarget);
        Vector vecDelta = m_pGameSceneNode->GetAbsOrigin() - pFollow->m_pGameSceneNode->GetAbsOrigin();
        int nDist = (int)floorf(vecDelta.Length2D() / 128.0f);
        if (nDist > (int)m_nFollowDistance)
            return false;
    }

    if (HasModifierState(this, MODIFIER_STATE_NO_PATHFINDING_CELL_RESERVATION)) {
        float flRange = (float)(nExtraRange * 128);
        Vector vecDelta = m_pGameSceneNode->GetAbsOrigin() - pTarget->m_pGameSceneNode->GetAbsOrigin();
        return flRange * flRange >= vecDelta.Length2DSqr();
    }

    DACBoardCell_t targetCell = WorldToBoardCell(pTarget->m_pGameSceneNode->GetAbsOrigin());
    DACBoardCell_t myCell = WorldToBoardCell(m_pGameSceneNode->GetAbsOrigin());
    if (abs(myCell.m_nRow - targetCell.m_nRow) > nExtraRange)
        return false;
    if (abs(myCell.m_nColumn - targetCell.m_nColumn) > nExtraRange)
        return false;
    return true;
}
