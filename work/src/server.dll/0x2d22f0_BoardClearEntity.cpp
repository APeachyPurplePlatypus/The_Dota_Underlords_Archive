// src: guess - gives back the cells of the board that a unit holds (server.dll:0x2d22f0; callers 0x2c6a50)
#define GAME_DLL
#include "source2/dac_pathfinder.h"
#include "source2/server_entity_handle_lookup.h"

// server.dll:0x2d22f0 (275 B)
void CDAC_Pathfinder::ReleaseUnitCells(CDAC_NPC* unit)
{
    for (int x = 0; x < GridSize; ++x) {
        for (int y = 0; y < GridSize; ++y) {
            CDAC_PathfindingCell* cell = m_Cells[x][y];
            if (unit == EntityInstanceFromHandle(g_pEntityList, cell->m_hUnit)) {
                cell->m_Timer.m_timestamp = -1.0f;
                cell->m_bReserved = false;
                cell->m_hUnit = CHandle<CDAC_NPC>();
                cell->m_vecEffects.RemoveAll();
            }
        }
    }
}
