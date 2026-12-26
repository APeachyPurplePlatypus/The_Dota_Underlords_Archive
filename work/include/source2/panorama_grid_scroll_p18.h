#pragma once
// Standalone Source 2 Panorama CGrid scroll-query & CPanel2D relative-scroll declarations (Phase 18 Milestone 3).
// src: RTTI (.?AVCGrid@panorama@@, .?AVCPanel2D@panorama@@ in client.dll);
//      str `"CGrid::GetVisibleChildCount"`, `"PanoramaUI"` in client.dll;
//      imp:tier0.dll!g_VProfCurrentProfile, EnterScope, ExitScope;
//      verified against client.dll:0xb99e60 (CGrid::BCanScrollDown, 5ch, 177 B),
//      0xb99f40 (CGrid::BCanScrollRight, 5ch, 177 B),
//      0xafded0 (CPanel2D::ScrollHorizontally, 3ch, 99 B, exact-refs), and
//      0xafe250 (CPanel2D::ScrollVertically, 3ch, 99 B, exact-refs).
// Canonical recipe: area=panorama (`14.29.30037`, `--profile valve`, `/Iwork/include /Iwork/include/source2`,
//                   0 `/d2`, 0 `/fp:fast`; reads panorama_panel2d.h & loopmodegame.h read-only; 0 opaque filler).

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"
#include "source2/loopmodegame.h"

namespace panorama {

// IUIPanel scrollbar accessors: canonical panorama/iuipanel.h slots 322 GetHorizontalScrollBar (+0xa10) and
// 323 GetVerticalScrollBar (+0xa18) (research map: +0x220, returned by 323, is the bar that narrows the render width,
// i.e. the vertical bar).  This header's former IUIPanelScrollBarHostP18 named them the other way round; the
// Scroll* method names below are kept from the recorded source (their axis is therefore unconfirmed).

// src: client.dll:0xafded0 (3ch, 99 B, exact-refs), 0xafe250 (3ch, 99 B, exact-refs)
// Derives directly from frozen panorama_panel2d.h CPanel2D (read-only).
class CPanel2DScrollOps : public CPanel2D {
public:
    void ScrollHorizontally(float flDelta, bool bImmediate); // src: client.dll:0xafded0 (3ch, 99 B, exact-refs)
    void ScrollVertically(float flDelta, bool bImmediate);   // src: client.dll:0xafe250 (3ch, 99 B, exact-refs)
};

// src: client.dll:0xb99e60 (5ch, 177 B), 0xb99f40 (5ch, 177 B)
// Derives directly from frozen panorama_panel2d.h CGrid (read-only, sizeof 0xb0).
class CGridScrollOps : public CGrid {
public:
    // noinline: shipped client.dll:0xb99e60/0xb99f40 inline CGrid::GetVisibleChildCount VPROF scope into BCanScrollDown/Right
    __forceinline int32_t GetVisibleChildCount() {
        int nVProf = g_VProfCurrentProfile.m_nEnabled;
        if (nVProf) {
            g_VProfCurrentProfile.EnterScope("CGrid::GetVisibleChildCount", 0, "PanoramaUI", false, 4);
        }
        if (m_bVisibleChildrenDirty) {
            RebuildVisibleChildren();
        }
        int32_t nCount = m_nVisibleChildCount;
        if (nVProf) {
            g_VProfCurrentProfile.ExitScope();
        }
        return nCount;
    }

    bool BCanScrollDown();  // src: client.dll:0xb99e60 (5ch, 177 B)
    bool BCanScrollRight(); // src: client.dll:0xb99f40 (5ch, 177 B)
};
static_assert(offsetof(CGridScrollOps, m_nScrollAxis) == 0x24, "CGridScrollOps::m_nScrollAxis");
static_assert(offsetof(CGridScrollOps, m_nItemCount) == 0x50, "CGridScrollOps::m_nItemCount");
static_assert(offsetof(CGridScrollOps, m_nMaxVisibleRows) == 0x64, "CGridScrollOps::m_nMaxVisibleRows");
static_assert(offsetof(CGridScrollOps, m_nMaxVisibleCols) == 0x68, "CGridScrollOps::m_nMaxVisibleCols");
static_assert(offsetof(CGridScrollOps, m_nVisibleMargin) == 0x6c, "CGridScrollOps::m_nVisibleMargin");
static_assert(offsetof(CGridScrollOps, m_nScrollStepFlags) == 0x90, "CGridScrollOps::m_nScrollStepFlags");
static_assert(offsetof(CGridScrollOps, m_nVisibleChildCount) == 0xb8, "CGridScrollOps::m_nVisibleChildCount");

} // namespace panorama
