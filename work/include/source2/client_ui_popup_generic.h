#pragma once
// CUI_Popup_Generic, the message box of the client: a title, a text and a row of buttons.
// src: RTTI .?AVCUI_Popup_Generic@@ (vtable client.dll:0xebc0e0, 83 slots = CUI_Popup's 81 + 2)
#include <stddef.h>

#include "client_ui_popup.h"
#include "panorama_event_arglist_types.h" // GenericPopupResult_t
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

// guess: every name. src: client.dll:0x93fe90 reads the three members of each element (stride 0x18).
struct GenericPopupButton_t {
    enum EAutoActivation { AUTO_CANCEL = -1, AUTO_CONFIRM = 1 }; // classes "isAutoCancel" and "isAutoConfirm"

    const char* m_pszLabel;  // +0x00
    const char* m_pszResult; // +0x08 given to the event "GenericPopupButtonClicked"
    int m_eAutoActivation;   // +0x10
};
static_assert(sizeof(GenericPopupButton_t) == 0x18, "GenericPopupButton_t size");

class CUI_Popup_Generic : public CUI_Popup {
public:
    enum { RESULT_NONE = -2, RESULT_PANEL_GONE = -1 }; // guess: names; other results are the index of the button

    CUI_Popup_Generic(panorama::CPanel2D* pParent, const char* pchPanelID); // inline in client.dll:0x941bc0, 0x9420a0, 0x942210, 0x942360
    virtual void EnsureInitialized();    // slot 81 (+0x288), src: client.dll:0x93fe00
    virtual const char* GetLayoutFile(); // slot 82 (+0x290)

    // guess: names of the functions below
    void SetContents(const char* pszTitle, const char* pszMessage, const CUtlVector<GenericPopupButton_t>& vecButtons); // src: client.dll:0x93fe90
    void SetContents(const char* pszTitle, const char* pszMessage, const char* pszConfirmLabel, const char* pszConfirmResult,
                     const char* pszCancelLabel);                                                                       // src: client.dll:0x9403c0
    int BYieldingDoModal();                                                                                             // src: client.dll:0x940760

    bool OnButtonClicked(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel, GenericPopupResult_t eResult, const char* pszResult); // src: client.dll:0x940740 event "GenericPopupButtonClicked"
    bool ActivateFirstButton();                                                                                      // src: client.dll:0x940680 event "GenericConfirmFinished"

    bool OnTextEntryChanged(const panorama::CPanelPtr<panorama::IUIPanel>& hTextEntry); // src: client.dll:0x940540, registered by EnsureInitialized

    int m_nResult;                // +0x58
    CUtlString m_strRequiredText; // +0x60 the first button is enabled when a text entry holds this text (client.dll:0x940540)
    bool m_bInitialized;          // +0x68
    int m_nButtons;               // +0x6c
};
static_assert(offsetof(CUI_Popup_Generic, m_nResult) == 0x58, "CUI_Popup_Generic::m_nResult");
static_assert(offsetof(CUI_Popup_Generic, m_strRequiredText) == 0x60, "CUI_Popup_Generic::m_strRequiredText");
static_assert(offsetof(CUI_Popup_Generic, m_nButtons) == 0x6c, "CUI_Popup_Generic::m_nButtons");
static_assert(sizeof(CUI_Popup_Generic) == 0x70, "CUI_Popup_Generic size");
