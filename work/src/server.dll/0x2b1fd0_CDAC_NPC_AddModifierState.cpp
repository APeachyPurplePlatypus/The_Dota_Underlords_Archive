// src: RTTI .?AVCDAC_NPC@@ (server.dll:0x2b1fd0, called by UpdateUnitStates 0x2b1dc9);
//      schema CDAC_NPC::m_nUnitState64 (+0x450), m_hAbility (+0x600);
//      schema CBaseEntity::m_pGameSceneNode (+0x1a0), CDAC_Ability::m_bChanneling (+0x481);
//      schema enum modifierstate (SILENCED=3, STUNNED=5, NO_PATHFINDING_CELL_RESERVATION=44);
//      schema enum modifierfunction MODIFIER_EVENT_ON_STATE_CHANGED (162);
//      globals g_BoardCellGrid (0x12751e8), g_pEntityList (0x1298900);
//      callees server.dll:0x2a5700 (DispatchModifierEvent), 0x0b49a0 (CGameSceneNode::UpdateWorldSpace), 0x0ca3b0 (CDAC_Ability::InterruptChannel).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.

#include "include/dac_modifier_events.h"
#include "include/h4_dac_board_cell.h"
#include "source2/entity_handle_parts.h"

void DispatchModifierEvent(modifierfunction eEvent, const CModifierParams& params); // src: server.dll:0x2a5700 guess: name

// src: guess - board cell entry in g_BoardCellGrid (server.dll:0x12751e8)
struct DACBoardCellEntry_t {
    DACBoardCell_t m_Cell;             // +0x00 guess: cell coordinates
    bool m_bBlocked;                   // +0x08 guess: cell blocked flag
    bool m_bReserved;                  // +0x09 guess: cell reservation flag
    CHandle<CDAC_NPC> m_hReservedUnit; // +0x0c guess: reserving unit handle
};
static_assert(offsetof(DACBoardCellEntry_t, m_bReserved) == 0x09, "m_bReserved");
static_assert(offsetof(DACBoardCellEntry_t, m_hReservedUnit) == 0x0c, "m_hReservedUnit");

// src: guess - read-once entity-list lookup returning identity (same split as EntityListIdentity/EntityListInstance)
inline CEntityIdentity* LookupEntityIdentity(const CBaseHandle& hEnt)
{
    uint32_t nHandle = hEnt.m_Index;
    if (nHandle > 0xFFFFFFFDu)
        return nullptr;
    int i = EntitySystemEntryIndex(hEnt);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != nHandle)
        return nullptr;
    return pIdentity;
}

inline CBaseEntity* LookupEntitySplit(const CBaseHandle& hEnt)
{
    CEntityIdentity* pIdentity = LookupEntityIdentity(hEnt);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

struct DACBoardCellGrid_t {
    DACBoardCellEntry_t* m_Cells[8][8];

    DACBoardCellEntry_t* GetCell(const DACBoardCell_t& cell) const
    {
        if (static_cast<uint32_t>(cell.m_nColumn) > 7u || static_cast<uint32_t>(cell.m_nRow) > 7u)
            return nullptr;
        return m_Cells[cell.m_nRow][cell.m_nColumn];
    }
};
extern DACBoardCellGrid_t g_BoardCellGrid; // src: server.dll:0x12751e8

// server.dll:0x2b1fd0 (929 B, 3 chunks)
// src: guess - CDAC_NPC::AddModifierState sets a modifierstate bit, fires ON_STATE_CHANGED, and handles side effects
void AddModifierState(CDAC_NPC* pUnit, uint32_t eState)
{
    int64_t nOldState = pUnit->m_nUnitState64;
    pUnit->m_nUnitState64 |= (1LL << eState);
    if (nOldState == pUnit->m_nUnitState64)
        return;

    CModifierParams params;
    SetHandlePartsFromEntity(reinterpret_cast<CEntityHandle&>(params.hunit), pUnit);
    DispatchModifierEvent(MODIFIER_EVENT_ON_STATE_CHANGED, params);

    switch (eState) {
    case MODIFIER_STATE_SILENCED: {
        CDAC_Ability* pAbility = static_cast<CDAC_Ability*>(LookupEntity(pUnit->m_hAbility));
        if (!pAbility || pAbility->IsItem())
            break;
    }
    case MODIFIER_STATE_STUNNED: {
        CDAC_Ability* pAbility = static_cast<CDAC_Ability*>(LookupEntity(pUnit->m_hAbility));
        if (pAbility && pAbility->m_bChanneling[0])
            pAbility->InterruptChannel();
        break;
    }
    case MODIFIER_STATE_NO_PATHFINDING_CELL_RESERVATION: {
        DACBoardCell_t cell = WorldToBoardCell(pUnit->m_pGameSceneNode->GetAbsOrigin());
        DACBoardCellEntry_t* pCell = g_BoardCellGrid.GetCell(cell);
        if (pCell && LookupEntitySplit(pCell->m_hReservedUnit) == pUnit && pCell->m_bReserved) {
            pCell->m_bReserved = false;
            pCell->m_hReservedUnit.m_Index = 0xFFFFFFFFu;
        }
        break;
    }
    default:
        break;
    }
}
