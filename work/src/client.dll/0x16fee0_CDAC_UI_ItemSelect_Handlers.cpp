// src: RTTI .?AVCDAC_UI_ItemSelect@@ (client.dll): event handlers registered by the constructor client.dll:0x16de10;
//      str "ItemSelectVisible", "ExtraChoices".
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/client_panorama_panel_state_handlers.h"

// client.dll:0x16fee0; event "DACHotkeySelectItemRewardChoice"
bool CDAC_UI_ItemSelect::OnHotkeySelectItemRewardChoice(int nChoice) {
    if (m_pPanel->HasClass("ItemSelectVisible") && !m_bCollapseItemChoices) {
        int nChoices = m_pPanel->HasClass("ExtraChoices") ? 4 : 3;
        if (nChoice >= 0 && nChoice < nChoices)
            OnSelectItemRewardChoice(m_nChoiceSetID, nChoice);
    }
    return true;
}
