// src: RTTI .?AVCUI_TooltipManager@@ (client.dll). Handlers registered by the constructor client.dll:0x946610. Area game.
#include "../../include/source2/client_panorama_tooltip_hide_handlers.h"

using namespace panorama;

// client.dll:0x947600; event "UIHideCustomLayoutTooltip"
bool CUI_TooltipManager::OnHideCustomLayoutTooltip(const CPanelPtr<IUIPanel>& hTarget, const char* pchTooltipID) {
    return HideTooltip(pchTooltipID);
}
