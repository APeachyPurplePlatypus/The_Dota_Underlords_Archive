// src: RTTI .?AVCDAC_UI_PuzzleHistogram@@ (handler registered by the constructor client.dll:0x1d72a0);
//      str "TabActive", "TabNetWorth", "TabDuration", "TabSurvival", "TabUnits"
#include "source2/client_ui_puzzle_histogram.h"

// client.dll:0x1d8ba0
bool CDAC_UI_PuzzleHistogram::OnSelectTab(int nTab) {
    m_nSelectedTab = nTab;
    switch (nTab) {
    case 1: m_pPanel->SwitchClass("TabActive", "TabNetWorth"); break;
    case 2: m_pPanel->SwitchClass("TabActive", "TabDuration"); break;
    case 3: m_pPanel->SwitchClass("TabActive", "TabSurvival"); break;
    case 4: m_pPanel->SwitchClass("TabActive", "TabUnits"); break;
    }
    UpdateHistogram();
    return true;
}
