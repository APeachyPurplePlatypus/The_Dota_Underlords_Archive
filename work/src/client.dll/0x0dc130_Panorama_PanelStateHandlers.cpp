// src: RTTI (.?AVCDAC_UI_ItemSelect@@, .?AVCDAC_UI_Popup_Hero@@, .?AVCDAC_UI_UnderlordConfig@@,
//            .?AVCPanel2D@panorama@@ in client.dll)
//      str ("MinimumPage", "MaximumPage", "AnimateIn", "AnimateOut", "IsBotMatch", "Hidden",
//           "HideGameStatePanel", "CollapseItemChoices", "ShowAbility", "ShowStats",
//           "UnderlordIsSelected")
//      client.dll:0x0dc130, 0x0ec620, 0x160190, 0x16e5c0, 0x1bd8a0, 0x1bd8f0, 0x1e7a20, 0x22a380
// Reconstructed Panorama UI panel CSS-class state handlers (8 exact-refs).

#include "../../include/source2/client_panorama_panel_state_handlers.h"

bool CDACBotMatchFilterFunctor::operator()(panorama::CPanel2D* const& pPanelRef) const {
    panorama::CPanel2D* pPanel = pPanelRef;
    bool bHidden = pPanel->m_pPanel->HasClass("IsBotMatch") && m_bHideBotMatches;
    pPanel->m_pPanel->SetHasClass("Hidden", bHidden);
    return true;
}

bool CDACPanelStateEventHandler::OnSetPageBounds(bool bAtMin, bool bAtMax) {
    m_pPanel->SetHasClass("MinimumPage", bAtMin);
    m_pPanel->SetHasClass("MaximumPage", bAtMax);
    return true;
}

bool CDACPanelStateEventHandler::OnShowGameStatePanel(bool bShow) {
    if (bShow) {
        m_pPanel->RemoveClass("HideGameStatePanel");
    } else {
        m_pPanel->AddClass("HideGameStatePanel");
    }
    return true;
}

bool CDACPanelStateEventHandler::OnAnimateOut() {
    m_pPanel->ApplyStyles(true); // IUIPanel slot 70
    m_pPanel->RemoveClass("AnimateIn");
    m_pPanel->AddClass("AnimateOut");
    m_pPanel->ApplyStyles(true); // IUIPanel slot 70
    return true;
}

bool CDAC_UI_ItemSelect::OnToggleCollapseItemChoices() {
    m_bCollapseItemChoices = !m_bCollapseItemChoices;
    m_pPanel->SetHasClass("CollapseItemChoices", m_bCollapseItemChoices);
    return true;
}

bool CDAC_UI_UnderlordConfig::OnUnderlordSelected(void* pUnused, uint8_t nSelectedID) {
    (void)pUnused;
    bool bIsSelected = (nSelectedID != 0 && m_nUnderlordID.m_Value == nSelectedID);
    m_pPanel->SetHasClass("UnderlordIsSelected", bIsSelected);
    return true;
}

bool CDAC_UI_Popup_Hero::OnShowAbility() {
    m_pPanel->SetHasClass("ShowAbility", true);
    m_pPanel->SetHasClass("ShowStats", false);
    m_bShowingAbility = true;
    return true;
}

bool CDAC_UI_Popup_Hero::OnShowStats() {
    m_pPanel->SetHasClass("ShowAbility", false);
    m_pPanel->SetHasClass("ShowStats", true);
    m_bShowingAbility = false;
    return true;
}
