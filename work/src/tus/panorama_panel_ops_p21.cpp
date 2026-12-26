// src: RTTI (.?AVCPanel2D@panorama@@, .?AVIUIScrollBar@panorama@@, .?AVCBaseScrollBar@panorama@@,
//            .?AVCStylePropertyTransform3D@panorama@@, .?AVCVideoPlayerVideoRenderer@panorama@@ in client.dll).
// Reconstructed Source 2 Panorama Panel, ScrollBar, StyleProperty & UIEvent Operations TU.

#include "source2/panorama_panel_ops_p21.h"

namespace panorama {

// ---------------------------------------------------------------------------
// 1. CPanel2D clone/style/scroll operations
// ---------------------------------------------------------------------------
bool CPanel2DExtendedOps::BCanCloneSelf() {
    for (int32_t i = 0; i < m_pPanel->GetChildCount(); ++i) {
        IUIPanel* pChildUI = m_pPanel->GetChild(i);
        CPanel2D* pChild = pChildUI ? static_cast<CPanel2D*>(pChildUI->ClientPtr()) : nullptr;
        if (!pChild->IsClonable()) {
            return false;
        }
    }
    return true;
}

void CPanel2DExtendedOps::RemoveStyleProperty(const CStyleSymbol* pSym) {
    IUIStyleSetOps* pStyle = ExtPanel(m_pPanel)->GetStyle();
    if (pStyle->BHasProperty(CStyleSymbol(*pSym))) {
        IUIStyleSetOps* pStyle2 = ExtPanel(m_pPanel)->GetStyle();
        pStyle2->RemoveProperty(CStyleSymbol(*pSym));
        ExtPanel(m_pPanel)->InvalidateStyle(false);
    }
}

CPanel2D* CPanel2DExtendedOps::GetSelfPanel2D() {
    return static_cast<CPanel2D*>(UIPanel()->ClientPtr());
}

bool CPanel2DExtendedOps::OnSetScrollBarsVelocity(void* pUnused, int32_t a, int32_t b, float flV, float flH) {
    (void)pUnused;
    if (ExtPanel(UIPanel())->GetVerticalScrollBar()) {
        ExtPanel(UIPanel())->GetVerticalScrollBar()->SetScrollVelocity(a, flV);
    }
    if (ExtPanel(UIPanel())->GetHorizontalScrollBar()) {
        ExtPanel(UIPanel())->GetHorizontalScrollBar()->SetScrollVelocity(b, flH);
    }
    return true;
}

bool CPanel2DExtendedOps::OnSetScrollBarsStep(void* pUnused, int32_t a, int32_t b, int32_t c, int32_t d) {
    (void)pUnused;
    if (ExtPanel(UIPanel())->GetVerticalScrollBar()) {
        ExtPanel(UIPanel())->GetVerticalScrollBar()->SetScrollStep(a, c);
    }
    if (ExtPanel(UIPanel())->GetHorizontalScrollBar()) {
        ExtPanel(UIPanel())->GetHorizontalScrollBar()->SetScrollStep(b, d);
    }
    return true;
}

bool CPanel2DExtendedOps::OnResetScrollBars() {
    if (ExtPanel(UIPanel())->GetVerticalScrollBar()) {
        ExtPanel(UIPanel())->GetVerticalScrollBar()->ResetScroll();
    }
    if (ExtPanel(UIPanel())->GetHorizontalScrollBar()) {
        ExtPanel(UIPanel())->GetHorizontalScrollBar()->ResetScroll();
    }
    return true;
}

bool CPanel2DExtendedOps::OnScrollPageHorizontal() {
    IUIScrollBarExtended* pBar = ExtPanel(UIPanel())->GetHorizontalScrollBar();
    if (!pBar) {
        return false;
    }
    float flWin = pBar->GetWindowSize();
    pBar->SetScrollPosition(pBar->GetScrollPos() + flWin, false);
    return true;
}

bool CPanel2DExtendedOps::OnScrollPageVertical() {
    IUIScrollBarExtended* pBar = ExtPanel(UIPanel())->GetVerticalScrollBar();
    if (!pBar) {
        return false;
    }
    float flWin = pBar->GetWindowSize();
    pBar->SetScrollPosition(pBar->GetScrollPos() + flWin, false);
    return true;
}

bool CPanel2DExtendedOps::OnScrollLeft() {
    if (ExtPanel(UIPanel())->GetHorizontalScrollBar()) {
        ExtPanel(m_pPanel)->ScrollLeft();
        return true;
    }
    return false;
}

bool CPanel2DExtendedOps::OnScrollRight() {
    if (ExtPanel(UIPanel())->GetHorizontalScrollBar()) {
        ExtPanel(m_pPanel)->ScrollRight();
        return true;
    }
    return false;
}

bool CPanel2DExtendedOps::OnSetAcceptsFocus(void* pUnused, bool bAccepts) {
    (void)pUnused;
    ExtPanel(m_pPanel)->SetAcceptsFocus(bAccepts);
    return true;
}

float CPanel2DExtendedOps::GetParentContentWidth() {
    return ExtPanel(GetParentClient()->m_pPanel)->GetContentWidth();
}

float CPanel2DExtendedOps::GetParentContentHeight() {
    return ExtPanel(GetParentClient()->m_pPanel)->GetContentHeight();
}

bool CPanel2DExtendedOps::ForwardStyleApply(void* a, void* b, void* c, bool d) {
    return ExtPanel(m_pPanel)->GetStyle()->ApplyStyleRaw(a, b, c, d);
}

CStyleLengthOut CPanel2DExtendedOps::GetStyleMarginX() {
    CStyleLengthOut out;
    ExtPanel(m_pPanel)->GetStyle()->GetMarginX(&out);
    return out;
}

CStyleLengthOut CPanel2DExtendedOps::GetStyleMarginY() {
    CStyleLengthOut out;
    ExtPanel(m_pPanel)->GetStyle()->GetMarginY(&out);
    return out;
}

void CPanel2DExtendedOps::SetVerticalScrollPosition(float flPos, bool bImmediate) {
    IUIScrollBarExtended* pBar = ExtPanel(UIPanel())->GetVerticalScrollBar();
    if (pBar) {
        pBar->SetScrollPosition(flPos, bImmediate);
    }
}

void CPanel2DExtendedOps::SetHorizontalScrollPosition(float flPos, bool bImmediate) {
    IUIScrollBarExtended* pBar = ExtPanel(UIPanel())->GetHorizontalScrollBar();
    if (pBar) {
        pBar->SetScrollPosition(flPos, bImmediate);
    }
}

bool CPanel2DExtendedOps::SetStyleOpacity(float flVal) {
    return ExtPanel(m_pPanel)->GetMutableStyle()->SetOpacity(flVal);
}

bool CPanel2DExtendedOps::ForwardMutableStyleA(void* a, void* b, void* c, bool d) {
    return ExtPanel(m_pPanel)->GetMutableStyle()->ApplyMutableA(a, b, c, d);
}

bool CPanel2DExtendedOps::ForwardMutableStyleB(void* a, void* b, void* c, bool d) {
    return ExtPanel(m_pPanel)->GetMutableStyle()->ApplyMutableB(a, b, c, d);
}

// ---------------------------------------------------------------------------
// 2. CBaseScrollBar offset/sync operations
// ---------------------------------------------------------------------------
float CHTMLHorizontalScrollBar::GetScrollPos() {
    return -GetParentClient()->m_pPanel->GetScrollOffsetX();
}

float CHTMLVerticalScrollBar::GetScrollPos() {
    return -GetParentClient()->m_pPanel->GetScrollOffsetY();
}

void CBaseScrollBarSyncOps::SyncHorizontalScrollPos() {
    float flPos = GetParentClient()->UIPanel()->GetScrollPosX();
    SetScrollPosition(flPos, true);
}

void CBaseScrollBarSyncOps::SyncVerticalScrollPos() {
    float flPos = GetParentClient()->UIPanel()->GetScrollPosY();
    SetScrollPosition(flPos, true);
}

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
