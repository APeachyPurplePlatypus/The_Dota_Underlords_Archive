#pragma once
// src: RTTI (.?AVCDAC_UI_SwipePanel@@, .?AVCPanel2D@panorama@@ in client.dll:0x21a870, 0x21a890)
// Canonical Source 2 CDAC_UI_SwipePanel header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"

class CDAC_UI_SwipePanel : public panorama::CPanel2D {
public:
    virtual bool SetActivePage(int32_t nPage, bool bImmediate); // slot 79 (+0x278), first slot after the 79 CPanel2D slots
    virtual int32_t GetActivePage(); // slot 80 (+0x280) guess: name; src: client.dll:0x21a860 (returns m_nCurrentPage)

    // src: guess - direction, wrapping and page geometry from SetActivePage (0x21a5e0).
    enum Direction { Vertical, Horizontal, Unspecified };
    Direction m_direction;    // +0x20
    int32_t m_nThreshold;   // src: str "threshold", V_atoi result stored at +0x24 in client.dll:0x21aa7a
    uint8_t m_Opaque28[0x12]; // RULE-EXCEPTION: filler-member, remaining opaque swipe state before wrap flag at +0x3a
    bool m_bWrap;
    bool m_bMouseWheel;
    bool m_bRefreshPage;     // +0x3c, consumed by 0x21a5a0
    int32_t m_nCurrentPage;
    int32_t m_nPageCount;
    int32_t m_nPageSize;

    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pchValue) override;
    bool OnMouseWheel(const panorama::MouseData_t& code) override; // src: client.dll:0x21a550 (slot 18)
    bool NextPage(); // src: client.dll:0x21a870
    bool PrevPage(); // src: client.dll:0x21a890
    // Ends a drag. guess: names; a fast release (velocity over 500) swipes, anything else returns to the current page.
    bool OnDragScrollEnd(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel, int nDeltaX, int nDeltaY,
                         float flVelocityX, float flVelocityY); // src: client.dll:0x21a3f0
};
static_assert(offsetof(CDAC_UI_SwipePanel, m_nCurrentPage) == 0x40, "CDAC_UI_SwipePanel::m_nCurrentPage");
static_assert(offsetof(CDAC_UI_SwipePanel, m_bWrap) == 0x3a, "wrap flag");
static_assert(offsetof(CDAC_UI_SwipePanel, m_nPageSize) == 0x48, "page size");
static_assert(offsetof(CDAC_UI_SwipePanel, m_nThreshold) == 0x24, "swipe threshold");
static_assert(sizeof(CDAC_UI_SwipePanel) == 0x50, "panel size");
