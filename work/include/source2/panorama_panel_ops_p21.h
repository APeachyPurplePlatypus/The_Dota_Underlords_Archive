#pragma once
// src: RTTI (.?AVCPanel2D@panorama@@, .?AVIUIScrollBar@panorama@@, .?AVCBaseScrollBar@panorama@@,
//            .?AVCStylePropertyTransform3D@panorama@@, .?AVCVideoPlayerVideoRenderer@panorama@@,
//            .?AVIUIEvent@panorama@@ in client.dll);
//      verified against client.dll:0xaf6110..0xbb99e0 (Panorama CPanel2D scroll/style/clone ops,
//      CStylePropertyTransform3D::BEquals, CStylePropertyIntScaleOps, CStyleRefPtr, CDebuggerTabPanel,
//      CVideoPlayerVideoRenderer dtor, CTypePoolIterOps, and CUIEvent/CUIPanelEvent Dispatch).
// Standalone Source 2 Panorama panel/style/event operations declarations
// (reads frozen panorama_panel2d.h, panorama_style_p16.h, and panorama_event.h 100% read-only;
//  zero frozen-header edits, zero opaque filler, zero shadow structs, zero ODR duplicates).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <float.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"
#include "source2/panorama_style_p16.h"

namespace panorama {

// ---------------------------------------------------------------------------
// 4. CStylePropertyTransform3D::BEquals & CStylePropertyIntScaleOps
//    (inherits frozen CStylePropertyTransform3D & CStyleProperty read-only)
// ---------------------------------------------------------------------------
class CTransform3DComparable : public CTransform3D {
public:
    virtual void v05() = 0;
    virtual bool BEquals(const CTransform3D* pOther) const = 0; // slot 6 (+0x30)
};

class CStylePropertyTransform3DCompare : public CStylePropertyTransform3D {
public:
    bool BEquals(const CStylePropertyTransform3D* pOther) const; // src: client.dll:0xb4d270 (172 B, exact-refs)
};
static_assert(sizeof(CStylePropertyTransform3DCompare) == sizeof(CStylePropertyTransform3D), "CStylePropertyTransform3DCompare size");

class CStylePropertyIntScaleOps : public CStyleProperty {
public:
    int32_t m_nValue; // +0x10

    void ApplyScale(const float* pScale); // src: client.dll:0xb4c3a0 (39 B, exact-refs)
};
static_assert(offsetof(CStylePropertyIntScaleOps, m_nValue) == 0x10, "CStylePropertyIntScaleOps::m_nValue");

// ---------------------------------------------------------------------------
// 5. CDebuggerTabPanel, CVideoPlayerVideoRenderer dtor, and CUIPanelEvent Dispatch
// ---------------------------------------------------------------------------
class CDebuggerTabPanel : public CPanel2D {
public:
    CPanel2D* m_pTabContainer; // +0x20
    CPanel2D* m_pTabB;         // +0x28
    CPanel2D* m_pTabA;         // +0x30
    CPanel2D* m_pTabToggle;    // +0x38

    bool OnToggleVisibility(bool bHidden); // src: client.dll:0xb910f0 (31 B, exact-refs)
    bool OnShowTabA();                     // src: client.dll:0xb91130 (151 B, exact-refs)
    bool OnShowTabB();                     // src: client.dll:0xb911d0 (151 B, exact-refs)
};
static_assert(offsetof(CDebuggerTabPanel, m_pTabToggle) == 0x38, "CDebuggerTabPanel::m_pTabToggle");

class IVideoSurfaceRef {
public:
    virtual void v00();
    virtual void Release(); // slot 1 (+0x08)
};

// src: RTTI (.?AVCVideoPlayerVideoRenderer@panorama@@, client.dll:0xbb1700, sizeof == 0x18)
class CVideoPlayerVideoRenderer {
public:
    virtual ~CVideoPlayerVideoRenderer(); // src: client.dll:0xbb1700 (81 B, exact-refs)

    void* m_pOwner;             // +0x08
    IVideoSurfaceRef* m_pSurf;  // +0x10
};
static_assert(sizeof(CVideoPlayerVideoRenderer) == 0x18, "CVideoPlayerVideoRenderer size");

// Event dispatch payload & instantiation (inherits frozen CUIEventBase read-only)
struct CDragDropPayload44 {
    uint32_t m_nEventFlags;    // +0x00
    int32_t m_nCursorX;        // +0x04
    int32_t m_nCursorY;        // +0x08
    float m_flOffsetX;         // +0x0c
    float m_flOffsetY;         // +0x10
    float m_flDeltaX;          // +0x14
    float m_flDeltaY;          // +0x18
    uint32_t m_nButtonMask;    // +0x1c
    uint32_t m_nModifierMask;  // +0x20
    int32_t m_nSourceIndex;    // +0x24
    int32_t m_nTargetIndex;    // +0x28
};
static_assert(sizeof(CDragDropPayload44) == 0x2c, "CDragDropPayload44 size");

class CUIPanelEventDragDrop : public CUIEventBase {
public:
    CDragDropPayload44 m_Arg0; // +0x18

    bool Dispatch(const CUtlAbstractDelegate& del) const override; // src: client.dll:0xbb33b0 (128 B, exact-refs)
};

} // namespace panorama
