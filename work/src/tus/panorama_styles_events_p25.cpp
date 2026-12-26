// src: verified against client.dll:0xb8ce10, 0xb91110, 0xb98110, 0xb84260, 0xae5f00,
//                                  0xae5390, 0xc07230, 0xb642b0, 0xb775d0, 0xb795d0,
//                                  0xb967a0, 0xb967b0, 0xba7200, 0xbb6380, 0xb07c60,
//                                  0xb5ee50, 0xaf7240, 0xaf74c0, 0xaa1a00, 0xaa3c40,
//                                  0xba7210.
// Canonical recipe: 14.29.30037 --profile valve -- /Iwork/include.

#include "source2/panorama_styles_events_p25.h"

namespace panorama {

// 1-3. Panel debug focus handlers (0xb8ce10, 0xb91110, 0xb98110, 23B x3)
bool CPanelDebugEventOps::OnPanelFocusLayout(const uint64_t* pHandle) {
    m_hFocusItem = *pHandle;
    RefreshDebugLayout();
    return false;
}

bool CPanelDebugEventOps::OnPanelFocusStyle(const uint64_t* pHandle) {
    m_hFocusItem = *pHandle;
    RefreshDebugStyle();
    return false;
}

bool CPanelDebugEventOps::OnPanelFocusInspector(const uint64_t* pHandle) {
    m_hFocusItem = *pHandle;
    RefreshDebugInspector();
    return false;
}

// 4. ForwardPanelAction (0xb84260, 22B)
bool ForwardPanelAction(void* pPanel, int32_t nUnused, int32_t nArg1, int32_t nArg2) {
    (void)nUnused;
    ExecutePanelAction(pPanel, nArg1, nArg2);
    return true;
}

// 5-15. Panorama event adapters (16..21 B)
bool OnScrollPanelEvent(void* pPanel) {
    RefreshScrollPanelState(pPanel);
    return false;
}

bool OnCarouselNavEvent(void* pPanel) {
    RefreshCarouselNavState(pPanel);
    return false;
}

bool OnContextMenuEvent(void* pPanel) {
    RefreshContextMenuState(pPanel);
    return false;
}

bool OnDebugBlockEventA(void* pPanel) {
    RefreshDebugBlockA(pPanel);
    return false;
}

bool OnDebugBlockEventB(void* pPanel) {
    RefreshDebugBlockB(pPanel);
    return false;
}

bool OnSliderActionEvent(void* pPanel) {
    RefreshSliderState(pPanel);
    return true;
}

bool OnTooltipActionEvent(void* pPanel) {
    RefreshTooltipState(pPanel);
    return true;
}

bool OnImagePanelReset(void* pPanel) {
    ResetImagePanelState(pPanel, 0);
    return true;
}

bool OnRadioButtonReset(void* pPanel) {
    ResetRadioButtonState(pPanel, 0);
    return true;
}

void DispatchPanelEventEnabled(void* pA, void* pB, void* pC, void* pD) {
    DispatchPanelFlaggedEvent(pA, pB, pC, pD, true);
}

void DispatchPanelEventDisabled(void* pA, void* pB, void* pC, void* pD) {
    DispatchPanelFlaggedEvent(pA, pB, pC, pD, false);
}

bool CSliderPanelOps::OnSliderMatchId(int32_t nId) {
    if (m_nActiveId == nId) {
        RefreshSliderState(this);
    }
    return true;
}

} // namespace panorama

// 16. CCameraPose::SetOriginAndAngles (0xae5f00, 106B)
void CCameraPose::SetOriginAndAngles(const Vector& vOrigin, const QAngle& angles) {
    if (!CompareFloat3Equal(&m_vOrigin, &vOrigin) || !CompareFloat3Equal(&m_Angles, &angles)) {
        m_vOrigin.x = vOrigin.x;
        m_vOrigin.y = vOrigin.y;
        m_vOrigin.z = vOrigin.z;
        m_Angles.x = angles.x;
        m_Angles.y = angles.y;
        m_Angles.z = angles.z;
        UpdateCameraMatrices();
    }
}

// 17. CCameraPose::BuildWorldToCameraMatrix (0xae5390, 82B)
void CCameraPose::BuildWorldToCameraMatrix(void* pOutMat) const {
    Vector vForward, vRight, vUp;
    ComputeAngleBasisVectors(&m_Angles, &vForward, &vRight, &vUp);
    BuildCameraBasisMatrix(&m_vOrigin, pOutMat, &vForward, &vRight, &vUp);
}

// 18. CBlockPool::AllocZeroed (0xc07230, 53B)
void* CBlockPool::AllocZeroed() {
    void* pMem = AllocBlock();
    if (pMem) {
        memset(pMem, 0, static_cast<size_t>(m_nBlockSize));
    }
    return pMem;
}

// 19. DispatchHandleByValue (0xaa1a00, 24B)
void* DispatchHandleByValue(void* pHandle) {
    void* pCopy = pHandle;
    return DispatchHandleByPtr(&pCopy);
}

// 20. SetMetricSlotValue (0xaa3c40, 23B)
void SetMetricSlotValue(void* pMgr, void* pKey, int32_t nValue) {
    LookupMetricSlot(pMgr, pKey)->m_nMetric = nValue;
}
