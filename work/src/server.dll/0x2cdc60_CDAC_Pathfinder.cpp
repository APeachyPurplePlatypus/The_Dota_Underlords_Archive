#include "source2/dac_pathfinder.h"

// src: str - server.dll:0x38710 registers "dac_pathfind_draw_cells"
extern ConVar dac_pathfind_draw_cells;

// src: RTTI - CDAC_Pathfinder slot 25, server.dll:0x2cdc60
void CDAC_Pathfinder::v25()
{
    if (dac_pathfind_draw_cells.GetInt() != 0) {
        for (int x = 0; x < GridSize; ++x)
            for (int y = 0; y < GridSize; ++y)
                GetCell(ClampPosition(x, y))->Draw();
    }

    for (int x = 0; x < GridSize; ++x)
        for (int y = 0; y < GridSize; ++y)
            m_Cells[x][y]->Update();
}
