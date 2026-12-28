// src: RTTI CDAC_Modifier_ElementalsMakeEidolons; called by its OnDeath (server.dll:0x245a99)
#include "../server.dll/include/dac_board_placement.h"
#include "../server.dll/include/dac_modifier_events.h"
#include "source2/server_dac_modifier_elementals_make_eidolons.h"

const float k_flCellSize = 128.0f;
const int k_nSearchRange = 2; // guess: name

// server.dll:0x245450 (1214 B): the cell in front of the dead unit, or a free one near the caster.
Vector CDAC_Modifier_ElementalsMakeEidolons::FindEidolonSpawnPosition()
{
    Vector vecOffset = NodeDirection(GetModifierCaster(this)->m_pGameSceneNode, k_nForwardColumn) * k_flCellSize;
    Vector vecInFront = vecOffset + GetModifierParent(this)->m_pGameSceneNode->GetAbsOrigin();
    Vector vecPosition = BoardCellCenter(WorldToBoardCell(vecInFront));
    if (IsBoardPosition(vecPosition) && IsBoardCellFree(WorldToBoardCell(vecPosition)))
        return vecPosition;

    const CDAC_PathfindingCell* pOpenCell =
        g_DACPathfinder.FindOpenCell(GetModifierCaster(this)->m_pGameSceneNode->GetAbsOrigin(), k_nSearchRange, DACCellSearchOptions_t());
    if (pOpenCell)
        return BoardPositionToWorld(pOpenCell->m_Position);
    return vec3_invalid;
}
