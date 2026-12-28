#pragma once
// CUI_Popup (client.dll): base class of every popup panel (50 subclasses).
// src: RTTI .?AVCUI_Popup@@ (vtable client.dll:0xebc380, 81 slots = CPanel2D's 79 + 2), constructor client.dll:0x93f200,
//      destructor 0x93f330, str "Hidden" @ 0xd111c8.
// p4 2026-11-28: new shared declaration; replaces the per-popup filler bases (CDAC_UI_PopupHeropediaBase first; the
// others are listed in work/notes/legacy-header-users.md).
#include <stddef.h>
#include <stdint.h>
#include "panorama_event.h"
#include "panorama_panel2d.h"
#include "tier1/utlvector.h"

class CUI_Popup : public panorama::CPanel2D {
public:
    // The third argument's panel handle is kept (g_InvalidPanelHandle when null).
    CUI_Popup(panorama::CPanel2D* pParent, const char* pchPanelID, panorama::CPanel2D* pInvokingPanel); // src: client.dll:0x93f200
    virtual ~CUI_Popup();                                                                               // src: client.dll:0x93f330
    bool BIsClientPanelEvent(panorama::CPanoramaSymbol symEvent) override; // slot 24, client.dll:0x93fa70
    virtual void Unk_79(); // slot 79 (base body is the shared empty stub client.dll:0x74100; no override found)
    virtual void Unk_80(); // slot 80 (base body 0x74100; CDAC_UI_Popup_Season1Intro overrides it at client.dll:0x1cf5a0)

    typedef panorama::CPanelPtr<panorama::IUIPanel> PanelRef_t;
    bool OnPopupButtonClicked(const PanelRef_t& hPanel, const char* pchEvents);           // src: client.dll:0x93f570 event "UIPopupButtonClicked"
    bool OnPopupButtonClickedEvent(const PanelRef_t& hPanel, panorama::IUIEvent* pEvent); // src: client.dll:0x93f590 event "UIPopupButtonClickedEvent"

    // guess: names. The events are sent, or kept for the job that waits for a modal popup, and the popup closes.
    void ClosePopup(const char* pchEvents);                                      // src: client.dll:0x93f5d0
    void ClosePopupWithEvent(panorama::IUIEvent* pEvent);                        // src: client.dll:0x93f760
    void ClosePopupWithEvents(const CUtlVector<panorama::IUIEvent*>& vecEvents); // src: client.dll:0x93f850

    CPanelHandle m_hInvokingPanel;                 // +0x20 guess: name
    CUtlVector<panorama::IUIEvent*> m_vecEvents;   // +0x28 guess: name; the destructor deletes every element
    bool m_bPopupFlagA;                            // +0x40 guess: meaning unknown, cleared by the constructor
    bool m_bPopupFlagB;                            // +0x41 guess: meaning unknown, cleared by the constructor
    void* m_pPopupContext;                         // +0x48 guess: name and type (null in the constructor)
    int32_t m_nPopupState;                         // +0x50 guess: name (0 in the constructor)
};
static_assert(offsetof(CUI_Popup, m_hInvokingPanel) == 0x20, "CUI_Popup::m_hInvokingPanel");
static_assert(offsetof(CUI_Popup, m_vecEvents) == 0x28, "CUI_Popup::m_vecEvents");
static_assert(offsetof(CUI_Popup, m_pPopupContext) == 0x48, "CUI_Popup::m_pPopupContext");
static_assert(sizeof(CUI_Popup) == 0x58, "CUI_Popup size");
