#pragma once
// src: RTTI (.?AVCUI_PopupManager@@ in client.dll:0x942b90, 0x943550;
//      panorama_panel2d.h read-only)
// Canonical Source 2 CUI_PopupManager header (client.dll).

#include <stddef.h>
#include <stdint.h>

#include "panorama_panel2d.h"

class CUI_Popup;

class CUI_PopupManager : public panorama::CPanel2D {
public:
    CUI_PopupManager(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x941840 (p9: declaration; factory 0x941250)
    virtual ~CUI_PopupManager() {}
    bool BIsClientPanelEvent(panorama::CPanoramaSymbol symEvent) override; // slot 24, client.dll:0x942fc0
    virtual void RemovePopup(CUI_Popup* pPopup, float flDeleteDelay); // slot 79 (+0x278), src: client.dll:0x9425a0; guess: name

    void* m_pActivePopup;            // +0x20
    void* m_pPopupList;              // +0x28
    mutable CPanelHandle m_hRestore; // +0x30
    bool m_bInUpdate;                // +0x38

    void AddPopup(CUI_Popup* pPopup); // src: client.dll:0x941da0; guess: name
    void UpdatePopupsInternal();     // src: client.dll:0x942820
    void RefreshPopups();
    panorama::IUIPanel* GetRestoreFocusPanel();

    // Handlers registered by the constructor. guess: names, after the event of each one
    typedef panorama::CPanelPtr<panorama::IUIPanel> PanelRef_t;
    bool OnPopupBlurBackgroundClicked();                                   // src: client.dll:0x942bc0
    bool OnPopupShowAsync(const PanelRef_t& hPopup);                       // src: client.dll:0x942dc0
    bool OnPopupEnableButtons();                                           // src: client.dll:0x942e00
    bool OnShowCustomLayoutPopup(const PanelRef_t& hInvokingPanel, const char* pchPopupID, const char* pchLayout); // src: client.dll:0x943360
    bool OnShowCustomLayoutPopupParameters(const PanelRef_t& hInvokingPanel, const char* pchPopupID, const char* pchLayout,
                                           const char* pchParameters);     // src: client.dll:0x943380
    bool OnShowGenericPopup(const PanelRef_t& hInvokingPanel, const char* pchTitle, const char* pchMessage, const char* pchClass); // src: client.dll:0x943060
    bool OnSoftwareKeyboardVisible(bool bVisible);                         // src: client.dll:0x941b90
};
static_assert(offsetof(CUI_PopupManager, m_pActivePopup) == 0x20, "CUI_PopupManager::m_pActivePopup");
static_assert(offsetof(CUI_PopupManager, m_hRestore) == 0x30, "CUI_PopupManager::m_hRestore");
static_assert(offsetof(CUI_PopupManager, m_bInUpdate) == 0x38, "CUI_PopupManager::m_bInUpdate");
