#pragma once
// src: verified against client.dll:0xb8ce10, 0xb91110, 0xb98110, 0xb84260, 0xae5f00,
//                                  0xae5390, 0xc07230, 0xb642b0, 0xb775d0, 0xb795d0,
//                                  0xb967a0, 0xb967b0, 0xba7200, 0xbb6380, 0xb07c60,
//                                  0xb5ee50, 0xaf7240, 0xaf74c0, 0xaa1a00, 0xaa3c40,
//                                  0xba7210.
// Standalone Source 2 client Panorama panel-event, camera-pose, metric & Tier1 helper header
// (reads frozen mathlib_types.h 100% read-only;
//  zero frozen-header edits, zero pad virtuals, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/mathlib_types.h"

namespace panorama {

// ---------------------------------------------------------------------------
// 1. Panorama debug panel focus handlers & action forwarder
// ---------------------------------------------------------------------------
struct CPanelDebugEventOps {
    void* m_pOwner;        // +0x00
    void* m_pPanel;        // +0x08
    void* m_pParent;       // +0x10
    void* m_pStyle;        // +0x18
    uint64_t m_hFocusItem; // +0x20

    void RefreshDebugLayout();    // src: client.dll:0xb8c860
    void RefreshDebugStyle();     // src: client.dll:0xb8e5a0
    void RefreshDebugInspector(); // src: client.dll:0xb949e0

    bool OnPanelFocusLayout(const uint64_t* pHandle);    // 0xb8ce10 (23 B)
    bool OnPanelFocusStyle(const uint64_t* pHandle);     // 0xb91110 (23 B)
    bool OnPanelFocusInspector(const uint64_t* pHandle); // 0xb98110 (23 B)
};
static_assert(offsetof(CPanelDebugEventOps, m_hFocusItem) == 0x20, "CPanelDebugEventOps::m_hFocusItem");

extern void ExecutePanelAction(void* pPanel, int32_t nArg1, int32_t nArg2); // src: client.dll:0xb85a90
bool ForwardPanelAction(void* pPanel, int32_t nUnused, int32_t nArg1, int32_t nArg2); // 0xb84260 (22 B)

// ---------------------------------------------------------------------------
// 2. Panorama event callback adapters (16..21 B)
// ---------------------------------------------------------------------------
extern void RefreshScrollPanelState(void* pPanel);    // src: client.dll:0xb63cf0
extern void RefreshCarouselNavState(void* pPanel);    // src: client.dll:0xb785a0
extern void RefreshContextMenuState(void* pPanel);    // src: client.dll:0xb79ab0
extern void RefreshDebugBlockA(void* pPanel);         // src: client.dll:0xb98f80
extern void RefreshDebugBlockB(void* pPanel);         // src: client.dll:0xb99020
extern void RefreshSliderState(void* pPanel);         // src: client.dll:0xba7320
extern void RefreshTooltipState(void* pPanel);        // src: client.dll:0xbb8270
extern void ResetImagePanelState(void* pPanel, int32_t nMode); // src: client.dll:0xb07090
extern void ResetRadioButtonState(void* pPanel, int32_t nMode); // src: client.dll:0xb5f960
extern void DispatchPanelFlaggedEvent(void* pA, void* pB, void* pC, void* pD, bool bFlag); // src: client.dll:0xaf7260

bool OnScrollPanelEvent(void* pPanel);     // 0xb642b0 (16 B)
bool OnCarouselNavEvent(void* pPanel);     // 0xb775d0 (16 B)
bool OnContextMenuEvent(void* pPanel);     // 0xb795d0 (16 B)
bool OnDebugBlockEventA(void* pPanel);     // 0xb967a0 (16 B)
bool OnDebugBlockEventB(void* pPanel);     // 0xb967b0 (16 B)
bool OnSliderActionEvent(void* pPanel);    // 0xba7200 (16 B)
bool OnTooltipActionEvent(void* pPanel);   // 0xbb6380 (16 B)
bool OnImagePanelReset(void* pPanel);      // 0xb07c60 (18 B)
bool OnRadioButtonReset(void* pPanel);     // 0xb5ee50 (18 B)
void DispatchPanelEventEnabled(void* pA, void* pB, void* pC, void* pD);  // 0xaf7240 (19 B)
void DispatchPanelEventDisabled(void* pA, void* pB, void* pC, void* pD); // 0xaf74c0 (19 B)

struct CSliderPanelOps {
    void* m_pOwner;       // +0x00
    void* m_pPanel;       // +0x08
    void* m_pParent;      // +0x10
    void* m_pStyle;       // +0x18
    void* m_pTrack;       // +0x20
    void* m_pThumb;       // +0x28
    void* m_pContext;     // +0x30
    void* m_pLabel;       // +0x38
    int32_t m_nActiveId;  // +0x40

    bool OnSliderMatchId(int32_t nId); // 0xba7210 (21 B)
};
static_assert(offsetof(CSliderPanelOps, m_nActiveId) == 0x40, "CSliderPanelOps::m_nActiveId");

} // namespace panorama

// ---------------------------------------------------------------------------
// 3. Camera Pose, Block Pool & Metric Slot helpers
//    (client.dll:0xae5f00, 0xae5390, 0xc07230, 0xaa1a00, 0xaa3c40)
// ---------------------------------------------------------------------------
extern bool CompareFloat3Equal(const void* pA, const void* pB); // src: client.dll:0x8f040
extern void ComputeAngleBasisVectors(const QAngle* pAngles, Vector* pForward, Vector* pRight, Vector* pUp); // src: client.dll:0xad5d10
extern void BuildCameraBasisMatrix(const Vector* pOrigin, void* pOutMat, const Vector* pForward, const Vector* pRight, const Vector* pUp); // src: client.dll:0xae53f0

struct CCameraPose {
    Vector m_vOrigin;  // +0x00
    QAngle m_Angles;   // +0x0c

    void UpdateCameraMatrices(); // src: client.dll:0xae6200
    void SetOriginAndAngles(const Vector& vOrigin, const QAngle& angles); // 0xae5f00 (106 B)
    void BuildWorldToCameraMatrix(void* pOutMat) const;                   // 0xae5390 (82 B)
};
static_assert(offsetof(CCameraPose, m_Angles) == 0x0c, "CCameraPose::m_Angles");

struct CBlockPool {
    int32_t m_nBlockSize; // +0x00

    void* AllocBlock();   // src: client.dll:0xc06d10
    void* AllocZeroed();  // 0xc07230 (53 B)
};

extern void* DispatchHandleByPtr(void** ppHandle); // src: client.dll:0xaa1800
void* DispatchHandleByValue(void* pHandle); // 0xaa1a00 (24 B)

struct CMetricSlotRecord {
    void* m_pOwner;      // +0x00
    void* m_pName;       // +0x08
    void* m_pCategory;   // +0x10
    void* m_pUnits;      // +0x18
    void* m_pNext;       // +0x20
    void* m_pPrev;       // +0x28
    int32_t m_nMetric;   // +0x30
};
static_assert(offsetof(CMetricSlotRecord, m_nMetric) == 0x30, "CMetricSlotRecord::m_nMetric");

extern CMetricSlotRecord* LookupMetricSlot(void* pMgr, void* pKey); // src: client.dll:0xa964e0
void SetMetricSlotValue(void* pMgr, void* pKey, int32_t nValue); // 0xaa3c40 (23 B)
