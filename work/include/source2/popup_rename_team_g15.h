#pragma once
// src: RTTI (.?AVCDAC_UI_Popup_RenameTeam@@ in client.dll; client.dll:0x1a87a0, 64 B, Track B rebind);
//      disasm: ctor client.dll:0x1a84e0 ("RenameTeamPopup", base CUI_Popup @ 0x93f200/0x93f330,
//              child panel ptrs @ +0x58/+0x60, CSODACParty_TeamInfo @ +0x68..+0xc8 vtable 0xdd7ac0 dtor 0x4380d0),
//              sized operator delete(this, 0xc8) (client.dll:0xacbeb0);
//      RTTI bases CUI_Popup, CPanel2D (vtable client.dll:0xd358e0); uses client_ui_popup.h and dac_gcmessages_common.pb.h.
// Canonical Source 2 CDAC_UI_Popup_RenameTeam header.

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/client_ui_popup.h"
#include "dac_gcmessages_common.pb.h"

void operator delete(void* pMem, size_t nSize) noexcept;

static_assert(sizeof(CSODACParty_TeamInfo) == 0x60, "CSODACParty_TeamInfo size");

class CDAC_UI_Popup_RenameTeam : public CUI_Popup {
public:
    explicit CDAC_UI_Popup_RenameTeam(panorama::CPanel2D* pParent);

    bool OnTeamNameChanged(); // src: client.dll:0x1a8890 (registered for the name entry's text event)
    bool OnSetTeamName();     // src: client.dll:0x1a9540 event "DACPopupSetTeamName"
    void SetTeamName(const char* pszName); // src: client.dll:0x1a9120; guess: name

    panorama::CTextEntry* m_pTeamNameEntry; // +0x58 child "TeamNameEntry"
    panorama::CPanel2D* m_pConfirmPanel;    // +0x60 child "OKButton"
    CSODACParty_TeamInfo m_TeamInfo;   // +0x68..+0xc8 (vtable 0xdd7ac0, dtor client.dll:0x4380d0)
};
static_assert(offsetof(CDAC_UI_Popup_RenameTeam, m_pConfirmPanel) == 0x60, "CDAC_UI_Popup_RenameTeam::m_pConfirmPanel offset");
static_assert(offsetof(CDAC_UI_Popup_RenameTeam, m_TeamInfo) == 0x68, "CDAC_UI_Popup_RenameTeam::m_TeamInfo offset");
static_assert(sizeof(CDAC_UI_Popup_RenameTeam) == 0xc8, "CDAC_UI_Popup_RenameTeam size");
