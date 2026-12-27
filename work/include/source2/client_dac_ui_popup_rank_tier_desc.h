#pragma once
// src: RTTI (.?AVCDAC_UI_Popup_Rank_Tier_Desc@@, .?AVCUI_Popup@@ in client.dll:0x1ad3d0)
// Canonical Source 2 CDAC_UI_Popup_Rank_Tier_Desc header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "client_ui_popup.h"

struct CRankTierDescInputEvent {
    uint32_t m_nEventType; // +0x00
    int32_t m_nButtonCode; // +0x04
};
static_assert(offsetof(CRankTierDescInputEvent, m_nButtonCode) == 0x04, "CRankTierDescInputEvent::m_nButtonCode");

// src: RTTI .?AVCDAC_UI_Popup_Rank_Tier_Desc@@ (vtable client.dll:0xd41978), 0x58 bytes, expanded in 0x1ccdd0
class CDAC_UI_Popup_Rank_Tier_Desc : public CUI_Popup {
public:
    CDAC_UI_Popup_Rank_Tier_Desc(panorama::CPanel2D* pParent, const char* pchPanelID) : CUI_Popup(pParent, pchPanelID, nullptr) {
        m_pPanel->LoadLayout("file://{resources}/layout/popups/popup_rank_tier_desc.xml", false, false);
    }
    bool OnKeyDown(const CRankTierDescInputEvent& ev); // src: client.dll:0x1ad3d0 (slot 8)
};
