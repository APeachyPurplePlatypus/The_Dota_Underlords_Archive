#pragma once
// Closing a popup of one popup manager, and the owner of a popup that closes it when it goes away.
#include "client_ui_popup.h"
#include "client_ui_popup_manager.h"
#include "panorama/lazy_symbol.h"

extern panorama::CLazyPanoramaSymbol g_symHidden; // src: client.dll:0x1161368 str "Hidden"; guess: name

// guess: name. The control: written out, client.dll:0x940c20 does not match (512 of 519 bytes), 0x1d21a0 matches either way.
// Closes a popup that belongs to the manager and is still shown: at once, or with its events and the fade.
// src: the same steps stand expanded in client.dll:0x940c20 (bAtOnce from a member), 0x1d21a0 (true) and 0x0f83b0 (false).
inline void ClosePopupOfManager(CUI_PopupManager* pManager, CUI_Popup* pPopup, bool bAtOnce) {
    if (pPopup->GetParentClient() != pManager || pPopup->m_pPanel->HasClass(g_symHidden.Get()))
        return;
    if (bAtOnce) {
        if (CUI_PopupManager* pOwner = static_cast<CUI_PopupManager*>(pPopup->m_pPopupContext))
            pOwner->RemovePopup(pPopup, 0.0f);
        else
            pPopup->DeleteAsync(0.0f);
    } else {
        pPopup->ClosePopup(nullptr);
    }
}

// guess: names. src: the member of CFriendRequestHandler at +0x18, whose destructor client.dll:0x1806d0 calls Close
struct ScopedPopup_t {
    panorama::CPanelPtr<CUI_Popup> m_hPopup; // +0x00
    bool m_bDeleteAtOnce;                    // +0x08

    void Close(); // src: client.dll:0x940c20
    ~ScopedPopup_t() { Close(); }
};
static_assert(sizeof(ScopedPopup_t) == 0x0c, "ScopedPopup_t size");
