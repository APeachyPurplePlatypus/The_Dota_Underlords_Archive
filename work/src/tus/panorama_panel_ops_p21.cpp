// src: RTTI (.?AVCPanel2D@panorama@@, .?AVIUIScrollBar@panorama@@, .?AVCBaseScrollBar@panorama@@,
//            .?AVCStylePropertyTransform3D@panorama@@, .?AVCVideoPlayerVideoRenderer@panorama@@ in client.dll).
// Reconstructed Source 2 Panorama Panel, ScrollBar, StyleProperty & UIEvent Operations TU.

#include "source2/panorama_panel_ops_p21.h"

namespace panorama {

// ---------------------------------------------------------------------------
// 3. CStylePropertyTransform3D::BEquals & CStylePropertyIntScaleOps
// ---------------------------------------------------------------------------
bool CStylePropertyTransform3DCompare::BEquals(const CStylePropertyTransform3D* pOther) const {
    if (m_eSym.m_nId != pOther->m_eSym.m_nId) {
        return false;
    }
    if (m_bHasCachedMatrix || pOther->m_bHasCachedMatrix) {
        return false;
    }
    if (m_vecTransforms.Count() != pOther->m_vecTransforms.Count()) {
        return false;
    }
    for (int i = 0; i < m_vecTransforms.Count(); ++i) {
        CTransform3DComparable* pA = static_cast<CTransform3DComparable*>(m_vecTransforms[i]);
        CTransform3DComparable* pB = static_cast<CTransform3DComparable*>(pOther->m_vecTransforms[i]);
        pA->v01();
        pB->v01();
        if (!pA->BEquals(pB)) {
            return false;
        }
    }
    return true;
}

void CStylePropertyIntScaleOps::ApplyScale(const float* pScale) {
    m_nValue = static_cast<int32_t>(roundf(static_cast<float>(m_nValue) * (*pScale)));
}

// ---------------------------------------------------------------------------
// 4. CDebuggerTabPanel, CVideoPlayerVideoRenderer & CUIPanelEvent Dispatch
// ---------------------------------------------------------------------------
bool CDebuggerTabPanel::OnToggleVisibility(bool bHidden) {
    m_pTabToggle->m_pPanel->SetVisible(!bHidden);
    return true;
}

bool CDebuggerTabPanel::OnShowTabA() {
    for (int32_t i = 0; i < m_pTabContainer->m_pPanel->GetChildCount(); ++i) {
        IUIPanel* pChildUI = m_pTabContainer->m_pPanel->GetChild(i);
        CPanel2D* pChild = pChildUI ? static_cast<CPanel2D*>(pChildUI->ClientPtr()) : nullptr;
        pChild->m_pPanel->SetVisible(false);
    }
    m_pTabA->m_pPanel->SetVisible(true);
    return false;
}

bool CDebuggerTabPanel::OnShowTabB() {
    for (int32_t i = 0; i < m_pTabContainer->m_pPanel->GetChildCount(); ++i) {
        IUIPanel* pChildUI = m_pTabContainer->m_pPanel->GetChild(i);
        CPanel2D* pChild = pChildUI ? static_cast<CPanel2D*>(pChildUI->ClientPtr()) : nullptr;
        pChild->m_pPanel->SetVisible(false);
    }
    m_pTabB->m_pPanel->SetVisible(true);
    return false;
}

CVideoPlayerVideoRenderer::~CVideoPlayerVideoRenderer() {
    m_pOwner = nullptr;
    if (m_pSurf) {
        m_pSurf->Release();
    }
}

bool CUIPanelEventDragDrop::Dispatch(const CUtlAbstractDelegate& del) const {
    CUtlDelegate<bool(const CPanelPtr<IUIPanel>&, CDragDropPayload44)> fn(del);
    return fn(GetTargetPanelPtr(), m_Arg0);
}

} // namespace panorama
