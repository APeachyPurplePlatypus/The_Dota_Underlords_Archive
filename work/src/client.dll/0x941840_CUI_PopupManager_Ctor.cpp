// src: RTTI .?AVCUI_PopupManager@@; str "file://{resources}/layout/popups/popup_manager.xml", "DimBackground", "BlurBackground"
//      (client.dll:0x941840)
// Built alone with /GL and linked (one symbol slot and one delegate slot per registration): 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_event_registration.h"
#include "source2/client_ui_popup_manager.h"
#include "source2/panorama/iuiwindow.h"
#include "source2/panorama/lazy_symbol.h"

extern panorama::CLazyPanoramaSymbol g_symHidden; // src: client.dll:0x1161368 str "Hidden"; guess: name

extern panorama::CPanoramaSymbol g_Event_PopupBlurBackgroundClicked;        // src: client.dll:0x10c9bfc
extern panorama::CPanoramaSymbol g_Event_PopupShowAsync;                    // src: client.dll:0x10c9c04
extern panorama::CPanoramaSymbol g_Event_PopupEnableButtons;                // src: client.dll:0x10c9c08
extern panorama::CPanoramaSymbol g_Event_UIShowCustomLayoutPopup;           // src: client.dll:0x10c9c0c
extern panorama::CPanoramaSymbol g_Event_UIShowCustomLayoutPopupParameters; // src: client.dll:0x10c9c10
extern panorama::CPanoramaSymbol g_Event_UIShowGenericPopup;                // src: client.dll:0x10c9c18
extern panorama::CPanoramaSymbol g_Event_SoftwareKeyboardVisible;           // src: client.dll:0x104c3a4; guess: name

// client.dll:0x941840
CUI_PopupManager::CUI_PopupManager(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID), m_pActivePopup(nullptr), m_pPopupList(nullptr), m_bInUpdate(false) {
    m_pPanel->BLoadLayout("file://{resources}/layout/popups/popup_manager.xml", false, false);
    m_pPanel->SetInputNamespace("popup");
    m_pActivePopup = FindChildInLayoutFile("DimBackground");
    m_pPopupList = FindChildInLayoutFile("BlurBackground");
    static_cast<panorama::CPanel2D*>(m_pActivePopup)->AddClass(g_symHidden.Get());
    static_cast<panorama::CPanel2D*>(m_pPopupList)->AddClass(g_symHidden.Get());

    RegisterEventHandler(g_Event_PopupBlurBackgroundClicked, this, this, &CUI_PopupManager::OnPopupBlurBackgroundClicked);
    RegisterEventHandler(g_Event_PopupShowAsync, this, this, &CUI_PopupManager::OnPopupShowAsync);
    RegisterEventHandler(g_Event_PopupEnableButtons, this, this, &CUI_PopupManager::OnPopupEnableButtons);
    RegisterForUnhandledEvent(g_Event_UIShowCustomLayoutPopup, this, &CUI_PopupManager::OnShowCustomLayoutPopup);
    RegisterForUnhandledEvent(g_Event_UIShowCustomLayoutPopupParameters, this, &CUI_PopupManager::OnShowCustomLayoutPopupParameters);
    RegisterForUnhandledEvent(g_Event_UIShowGenericPopup, this, &CUI_PopupManager::OnShowGenericPopup);
    RegisterForUnhandledEvent(g_Event_SoftwareKeyboardVisible, this, &CUI_PopupManager::OnSoftwareKeyboardVisible);

    bool bKeyboardVisible = m_pPanel->GetParentWindow() && m_pPanel->GetParentWindow()->UIWindowInput()
                                ? m_pPanel->GetParentWindow()->UIWindowInput()->IsSoftwareKeyboardVisible()
                                : false;
    m_pPanel->SetHasClass("SoftwareKeyboardVisible", bKeyboardVisible);
}
