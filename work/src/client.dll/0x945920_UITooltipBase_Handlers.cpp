// src: RTTI .?AVCUI_Tooltip_Base@@ (client.dll); str "onshowtooltip", "onhidetooltip". Panel-type event handlers registered by
// client.dll:0x9457e0. Area game (function-local static symbol, inline guard).
#include "../../include/source2/panorama_tooltip_base.h"

using namespace panorama;

// client.dll:0x945920
bool CUI_Tooltip_Base::OnTooltipShown(const CPanelPtr<IUIPanel>& pPanel) {
    if (pPanel.Get() == UIPanel()) {
        CPanel2D* pContents = m_pContents;
        static CPanoramaSymbol s_symOnShowTooltip("onshowtooltip");
        pContents->m_pPanel->DispatchPanelEvent(s_symOnShowTooltip);
    }
    return false;
}

// client.dll:0x945a10
bool CUI_Tooltip_Base::OnTooltipHidden(const CPanelPtr<IUIPanel>& pPanel) {
    if (pPanel.Get() == UIPanel()) {
        CPanel2D* pContents = m_pContents;
        static CPanoramaSymbol s_symOnHideTooltip("onhidetooltip");
        pContents->m_pPanel->DispatchPanelEvent(s_symOnHideTooltip);
    }
    return false;
}
