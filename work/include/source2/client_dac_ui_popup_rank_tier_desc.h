#pragma once
// src: RTTI (.?AVCDAC_UI_Popup_Rank_Tier_Desc@@, .?AVCUI_Popup@@ in client.dll:0x1ad3d0)
// Canonical Source 2 CDAC_UI_Popup_Rank_Tier_Desc header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"

struct CRankTierDescInputEvent {
    uint32_t m_nEventType; // +0x00
    int32_t m_nButtonCode; // +0x04
};
static_assert(offsetof(CRankTierDescInputEvent, m_nButtonCode) == 0x04, "CRankTierDescInputEvent::m_nButtonCode");

class CDacPopupRankTierBase : public panorama::CPanel2D {
public:
    void ClosePopup(bool bImmediate); // src: client.dll:0x93f5d0
};

class CDAC_UI_Popup_Rank_Tier_Desc : public CDacPopupRankTierBase {
public:
    bool OnKeyDown(const CRankTierDescInputEvent& ev); // src: client.dll:0x1ad3d0
};
