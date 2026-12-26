// src: RTTI .?AVCDAC_UI_TooltipManager@@ (client.dll). Handler registered by the constructor client.dll:0x21f950. Area game.
// One show handler per source file: the shared tail CUI_TooltipManager::ShowTooltip (out of line at client.dll:0x946a80)
// is expanded in every shipped show handler, which the compiler only does for a single call site in the translation unit.
// Game code allocates panels with the tier0 inline operator new (see panorama/panel2d.h).
#define PANORAMA_GAME_INLINE_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/client_ui_dac_tooltips.h"

using namespace panorama;

// client.dll:0x220650; help "Show an item tooltip."
bool CDAC_UI_TooltipManager::OnShowDACItemTooltipForEntity(const CPanelPtr<IUIPanel>& hTarget, int nItemDef, int nEntIndex) {
    if (!BCanShowTooltip(hTarget))
        return false;
    IUIPanel* pPanel = m_pPanel->FindChild("DACItemTooltip");
    CDAC_UI_Tooltip_Item* pTooltip = pPanel ? static_cast<CDAC_UI_Tooltip_Item*>(pPanel->ClientPtr()) : nullptr;
    if (!pTooltip)
        pTooltip = new CDAC_UI_Tooltip_Item(this, "DACItemTooltip");
    pTooltip->SetItem(nItemDef, nEntIndex);
    return ShowTooltip("DACItemTooltip", hTarget);
}
