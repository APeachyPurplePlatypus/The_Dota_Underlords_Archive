#pragma once
// Canonical panorama::CCarouselNav and panorama::CCarouselNavButton.
// src: RTTI (.?AVCCarouselNav@panorama@@, vtable client.dll:0xcd3840, sizeof 0x60, ctor 0xb768b0;
//            .?AVCCarouselNavButton@panorama@@, vtable client.dll:0xcd39a8, sizeof 0x30, factory/ctor 0xb791b0);
//      str "ItemPips", "PreviousItemButton", "NextItemButton", "carouselid".
#include <stddef.h>
#include <stdint.h>

#include "button.h"
#include "panel2d.h"
#include "panelptr.h"
#include "../panorama_panel2d.h"
#include "../tier1/utlstring.h"

namespace panorama {

class CCarouselNav : public CPanel2D {
public:
    void SetCarousel(CCarousel* pCarousel);                         // src: client.dll:0xb78090; guess: name
    void UpdatePips();                                              // src: client.dll:0xb785a0; guess: name
    bool OnCarouselFocusedChildChanged();                           // src: client.dll:0xb775d0 (ICF); guess: name
    bool OnCarouselChildrenChanged();                               // src: client.dll:0xb775d0 (ICF); guess: name
    bool OnCarouselStyleChanged(const CPanelPtr<IUIPanel>& pPanel); // src: client.dll:0xb77c40; guess: name

    CUtlString m_strCarouselID;       // +0x20 (src: client.dll:0xb768b0, 0xb76d70)
    CPanelPtr<CCarousel> m_hCarousel; // +0x28 (src: client.dll:0xb768b0, 0xb78090)
    int32_t m_nMaxPips;               // +0x30 (src: client.dll:0xb768b0, init 10)
    int32_t m_nStep;                  // +0x34 (src: client.dll:0xb768b0, init 1)
    bool m_bWrap;                     // +0x38 (src: client.dll:0xb768b0, 0xb78c30; guess: name)
    int32_t m_nItemCount;             // +0x3c (src: client.dll:0xb768b0, 0xb785f3; guess: name)
    int32_t m_nSelectedIndex;         // +0x40 (src: client.dll:0xb768b0, init -1; guess: name)
    bool m_bSkipDisabledPanels;       // +0x44 (src: client.dll:0xb768b0, 0xb78653; guess: name)
    CPanel2D* m_pItemPips;            // +0x48 (src: client.dll:0xb768b0, "ItemPips")
    CPanel2D* m_pPreviousItemButton;  // +0x50 (src: client.dll:0xb768b0, "PreviousItemButton")
    CPanel2D* m_pNextItemButton;      // +0x58 (src: client.dll:0xb768b0, "NextItemButton")
};
static_assert(offsetof(CCarouselNav, m_strCarouselID) == 0x20, "CCarouselNav::m_strCarouselID");
static_assert(offsetof(CCarouselNav, m_hCarousel) == 0x28, "CCarouselNav::m_hCarousel");
static_assert(offsetof(CCarouselNav, m_nMaxPips) == 0x30, "CCarouselNav::m_nMaxPips");
static_assert(offsetof(CCarouselNav, m_nSelectedIndex) == 0x40, "CCarouselNav::m_nSelectedIndex");
static_assert(offsetof(CCarouselNav, m_pItemPips) == 0x48, "CCarouselNav::m_pItemPips");
static_assert(sizeof(CCarouselNav) == 0x60, "CCarouselNav size");

class CCarouselNavButton : public CButton {
public:
    void SetCarousel(CCarousel* pCarousel); // src: client.dll:0xb796c0; guess: name
    void UpdateTarget();                    // src: client.dll:0xb79ab0; guess: name
    bool OnCarouselFocusedChildChanged();   // src: client.dll:0xb795d0 (ICF); guess: name
    bool OnCarouselChildrenChanged();       // src: client.dll:0xb795d0 (ICF); guess: name

    CUtlString m_strCarouselID;             // +0x20 (src: client.dll:0xb790e0, 0xb791b0)
    CPanelPtr<CCarousel> m_hCarousel;       // +0x28 (src: client.dll:0xb791b0, 0xb796c0)
};
static_assert(offsetof(CCarouselNavButton, m_strCarouselID) == 0x20, "CCarouselNavButton::m_strCarouselID");
static_assert(offsetof(CCarouselNavButton, m_hCarousel) == 0x28, "CCarouselNavButton::m_hCarousel");
static_assert(sizeof(CCarouselNavButton) == 0x30, "CCarouselNavButton size");

} // namespace panorama
