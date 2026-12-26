// src: str (FadedOut, ShowingPuzzleIntro, IsDraggingItem, VersusScreenVisible, ZooVisible,
//           IntroFadeIn, ShowPostGameScoreboard, TabPageUnderlord, AnimatePlayers,
//           ShowMatchOver, Visible, ShowTalentBrowser)
//      client.dll:0x0abdf0..0x21cd70 (16 exact-refs Panorama UI CSS-class event handlers)
// Reconstructed Panorama UI panel AddClass/RemoveClass event handlers.

#include "../../include/source2/client_panorama_panel_class_handlers.h"

bool CDACPanelClassEventHandler::OnAddFadedOut() {
    m_pPanel->AddClass("FadedOut");
    return true;
}

bool CDACPanelClassEventHandler::OnAddShowingPuzzleIntro() {
    m_pPanel->AddClass("ShowingPuzzleIntro");
    return true;
}

bool CDACPanelClassEventHandler::OnAddIsDraggingItem() {
    m_pPanel->AddClass("IsDraggingItem");
    return true;
}

bool CDACPanelClassEventHandler::OnAddVersusScreenVisible() {
    m_pPanel->AddClass("VersusScreenVisible");
    return true;
}

bool CDACPanelClassEventHandler::OnAddZooVisible() {
    m_pPanel->AddClass("ZooVisible");
    return true;
}

bool CDACPanelClassEventHandler::OnAddIntroFadeIn() {
    m_pPanel->AddClass("IntroFadeIn");
    return true;
}

bool CDACPanelClassEventHandler::OnRemoveShowPostGameScoreboard() {
    m_pPanel->RemoveClass("ShowPostGameScoreboard");
    return true;
}

bool CDACPanelClassEventHandler::OnRemoveShowingPuzzleIntro() {
    m_pPanel->RemoveClass("ShowingPuzzleIntro");
    return true;
}

bool CDACPanelClassEventHandler::OnRemoveVersusScreenVisible() {
    m_pPanel->RemoveClass("VersusScreenVisible");
    return true;
}

bool CDACPanelClassEventHandler::OnRemoveZooVisible() {
    m_pPanel->RemoveClass("ZooVisible");
    return true;
}

bool CDACPanelClassEventHandler::OnRemoveIntroFadeIn() {
    m_pPanel->RemoveClass("IntroFadeIn");
    return true;
}

bool CDACPanelClassEventHandler::OnRemoveTabPageUnderlord() {
    m_pPanel->RemoveClass("TabPageUnderlord");
    return true;
}

bool CDACPanelClassEventHandler::OnRemoveAnimatePlayers() {
    m_pPanel->RemoveClass("AnimatePlayers");
    return true;
}

bool CDACPanelClassEventHandler::OnRemoveShowMatchOver() {
    m_pPanel->RemoveClass("ShowMatchOver");
    return true;
}

bool CDACPanelClassEventHandler::OnRemoveVisible() {
    m_pPanel->RemoveClass("Visible");
    return true;
}

bool CDACPanelClassEventHandler::OnRemoveShowTalentBrowser() {
    m_pPanel->RemoveClass("ShowTalentBrowser");
    return true;
}
