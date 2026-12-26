// src: RTTI .?AVCUI_TooltipManager@@ (client.dll). Unstyled show handlers registered by the constructor
// client.dll:0x946610: each forwards to the styled handler with a null class. Area game.
#include "../../include/source2/client_panorama_tooltip_hide_handlers.h"

using namespace panorama;

// client.dll:0x946db0; event "UIShowTextTooltip". Leaf function without an unwind entry (xor r9d,r9d; jmp): the
// comparators cannot address it, so it has no row.
bool CUI_TooltipManager::OnShowTextTooltip(const CPanelPtr<IUIPanel>& hTarget, const char* pchText) {
    return OnShowTextTooltipStyled(hTarget, pchText, nullptr);
}

// client.dll:0x947080; event "UIShowTitleTextTooltip"
bool CUI_TooltipManager::OnShowTitleTextTooltip(const CPanelPtr<IUIPanel>& hTarget, const char* pchTitle, const char* pchText) {
    return OnShowTitleTextTooltipStyled(hTarget, pchTitle, pchText, nullptr);
}
