// src: RTTI .?AVCUI_TooltipManager@@ (client.dll): show handlers registered by the constructor client.dll:0x946610
//      that only forward. Recipe of this address range: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/client_panorama_tooltip_hide_handlers.h"

using namespace panorama;

// client.dll:0x9473f0; event "UIShowTitleImageTextTooltip"
bool CUI_TooltipManager::OnShowTitleImageTextTooltip(const CPanelPtr<IUIPanel>& hTarget, const char* pchTitle, const char* pchImage, const char* pchText) {
    return OnShowTitleImageTextTooltipStyled(hTarget, pchTitle, pchImage, pchText, nullptr);
}

// client.dll:0x947470; event "UIShowCustomLayoutTooltip"
bool CUI_TooltipManager::OnShowCustomLayoutTooltip(const CPanelPtr<IUIPanel>& hTarget, const char* pchTooltipID, const char* pchLayoutFile) {
    return OnShowCustomLayoutParametersTooltip(hTarget, pchTooltipID, pchLayoutFile, nullptr);
}
