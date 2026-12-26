// src: events "DACUpdateDebugCommon", "DACUpdateDebugPathfindingCells" registered by the constructor client.dll:0x244f60;
//      str "HasCombat", "MirroredCombat", "HasPathfindingCells"
#include "dac_gamemessages.pb.h"
#include "source2/client_ui_world_debug.h"

// client.dll:0x245330
bool CDAC_UI_WorldDebug::OnUpdateDebugCommon(const CMsgRoundCombat* pCombat) {
    static panorama::CPanoramaSymbol s_symHasCombat("HasCombat");
    m_pPanel->SetHasClass(s_symHasCombat, pCombat != nullptr);
    static panorama::CPanoramaSymbol s_symMirroredCombat("MirroredCombat");
    bool bMirrored = pCombat && pCombat->mirrored();
    m_pPanel->SetHasClass(s_symMirroredCombat, bMirrored);
    return true;
}

// client.dll:0x245900
bool CDAC_UI_WorldDebug::OnUpdateDebugPathfindingCells(const CMsgCombatDebugSnapshot& snapshot) {
    int nCells = snapshot.pathfinding_cells_size();
    bool bHasCells = nCells != 0;
    static panorama::CPanoramaSymbol s_symHasPathfindingCells("HasPathfindingCells");
    m_pBoardCellContainer->m_pPanel->SetHasClass(s_symHasPathfindingCells, bHasCells);
    if (nCells) {
        for (int y = 0; y < k_nWorldDebugBoardSize; y++) {
            for (int x = 0; x < k_nWorldDebugBoardSize; x++)
                UpdateCell(m_apCells[y][x], snapshot.pathfinding_cells(y * k_nWorldDebugBoardSize + x));
        }
    }
    return true;
}
