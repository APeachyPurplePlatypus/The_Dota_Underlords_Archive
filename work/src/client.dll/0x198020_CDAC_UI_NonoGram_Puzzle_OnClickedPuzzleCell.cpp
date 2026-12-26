// src: RTTI .?AVCDAC_UI_NonoGram_Puzzle@@ (event "DACClickedPuzzleCell", registered by the constructor client.dll:0x197240);
//      str "CellEmpty", "CellFilled", "CellX", "Solved"
#include "source2/client_dac_ui_nonogram_puzzle.h"
#include "source2/interfaces/isoundopsystem.h"
#include "source2/tier1/convar.h"

extern ConVar dac_force_nonogram_solved; // src: client.dll:0x114a280

// client.dll:0x198020
bool CDAC_UI_NonoGram_Puzzle::OnClickedPuzzleCell(panorama::CPanel2D* pCell) {
    const int nColumn = pCell->m_pPanel->GetAttribute("col", 0);
    const int nRow = pCell->m_pPanel->GetAttribute("row", 0);
    const int nCell = nRow * m_nColumns + nColumn;

    // A cell goes from empty to filled to marked and back to empty. Only a filled cell counts for the solution.
    uint32_t nSoundGuid;
    if (pCell->m_pPanel->HasClass("CellEmpty")) {
        pCell->m_pPanel->SwitchClass("State", "CellFilled");
        m_strCells.Access()[nCell] = '1';
        g_pSoundOpSystem->StartSoundEvent(&nSoundGuid, "DAC_UI.MainMenu_PlayHover", CEntityIndex(0), false);
    } else if (pCell->m_pPanel->HasClass("CellFilled")) {
        pCell->m_pPanel->SwitchClass("State", "CellX");
        m_strCells.Access()[nCell] = '0';
        g_pSoundOpSystem->StartSoundEvent(&nSoundGuid, "DAC_UI.Loadout_Hover", CEntityIndex(0), false);
    } else {
        pCell->m_pPanel->SwitchClass("State", "CellEmpty");
        m_strCells.Access()[nCell] = '0';
        g_pSoundOpSystem->StartSoundEvent(&nSoundGuid, "DAC_UI.ProtoPass_Hover", CEntityIndex(0), false);
    }

    const bool bSolved = dac_force_nonogram_solved.GetBool() || m_strSolution == m_strCells;
    m_pPanel->SetHasClass("Solved", bSolved);
    return true;
}
