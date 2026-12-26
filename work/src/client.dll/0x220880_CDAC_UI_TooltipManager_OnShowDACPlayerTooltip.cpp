// src: RTTI .?AVCDAC_UI_TooltipManager@@ (client.dll). Handler registered by the constructor client.dll:0x21f950. Area game.
// One show handler per source file: the shared tail CUI_TooltipManager::ShowTooltip (out of line at client.dll:0x946a80)
// is expanded in every shipped show handler, which the compiler only does for a single call site in the translation unit.
// Game code allocates panels with the tier0 inline operator new (see panorama/panel2d.h).
#define PANORAMA_GAME_INLINE_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/client_ui_dac_tooltips.h"

using namespace panorama;

// client.dll:0x220880; help "Show info about a player."
bool CDAC_UI_TooltipManager::OnShowDACPlayerTooltip(const CPanelPtr<IUIPanel>& hTarget, PlayerSlot_t nPlayerSlot) {
    if (!BCanShowTooltip(hTarget))
        return false;
    IUIPanel* pPanel = m_pPanel->FindChild("DACPlayerTooltip");
    CDAC_UI_Tooltip_Player* pTooltip = pPanel ? static_cast<CDAC_UI_Tooltip_Player*>(pPanel->ClientPtr()) : nullptr;
    if (!pTooltip)
        pTooltip = new CDAC_UI_Tooltip_Player(this, "DACPlayerTooltip");
    pTooltip->SetPlayer(nPlayerSlot);
    return ShowTooltip("DACPlayerTooltip", hTarget);
}
