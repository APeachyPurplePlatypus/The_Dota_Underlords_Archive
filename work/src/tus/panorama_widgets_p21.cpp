// src: RTTI (.?AVCPanel2D@panorama@@, .?AVCTooltip@panorama@@, .?AVCEdgeScrollBar@panorama@@,
//            .?AVCNumberEntry@panorama@@ in client.dll);
//      str "Text", "HorizontalScrollBar", "VerticalScrollBar", "target",
//          "DragZoomSlowTransition", "DragZoomFastTransition", "float", "bool".
// Reconstructed Source 2 Panorama Widget Operations TU.

#include "source2/panorama_widgets_p21.h"

namespace panorama {

// ---------------------------------------------------------------------------
// 1. Toggle button handlers
// ---------------------------------------------------------------------------
bool CToggleButtonOps::OnCheckEnabled() {
    static_cast<IToggleClientOps*>(static_cast<void*>(this))->SetChecked(true);
    return false;
}

bool CToggleButtonOps::OnToggleChecked() {
    bool bChecked = static_cast<IUIPanelToggleView*>(static_cast<void*>(m_pPanel))->BIsChecked();
    static_cast<IToggleClientOps*>(static_cast<void*>(this))->SetChecked(!bChecked);
    return false;
}

// ---------------------------------------------------------------------------
// 2. Scheduled drag cancel
// ---------------------------------------------------------------------------
bool CPanelDragScheduleOps::OnCancelDrag() {
    if (m_hSchedule.IsScheduled()) {
        m_hSchedule.Cancel();
    }
    m_nDragDeltaXY = 0;
    m_nDragState = 0;
    return true;
}

// ---------------------------------------------------------------------------
// 3. CTooltip operations
// ---------------------------------------------------------------------------
void CTooltipOps::OnLayoutComplete() {
    static_cast<IUITooltipHostPanel*>(static_cast<void*>(m_pPanel))->EnsureLayoutComplete();
    if (m_bVisible) {
        UpdateTooltipPosition();
        m_bVisible = false;
    }
}

void CTooltipTitleTextOps::OnInitialized() {
    BaseOnInitialized();
    IUIPanel* pChild = static_cast<IUITooltipHostPanel*>(static_cast<void*>(m_pPanel))->FindChild("Text");
    m_pTextPanel = pChild ? static_cast<CPanel2D*>(pChild->ClientPtr()) : nullptr;
}

// ---------------------------------------------------------------------------
// 4. EdgeScrollBar factories
// ---------------------------------------------------------------------------
IUIScrollBar* CPanel2DScrollFactoryOps::CreateHorizontalScrollBar(float flPos) {
    static_cast<IUIPanelScrollCreateHost*>(static_cast<void*>(UIPanel()))->SetSuppressPanelCreateEvents(true);
    CEdgeScrollBarCreate* pBar = new CEdgeScrollBarCreate(this, "HorizontalScrollBar", true, m_bOverlayScrollBar);
    static_cast<IUIPanelScrollCreateHost*>(static_cast<void*>(UIPanel()))->SetSuppressPanelCreateEvents(false);
    pBar->SetScrollPosition(flPos, false);
    pBar->m_pPanel->SetVisible(true);
    return static_cast<IUIScrollBar*>(pBar);
}

IUIScrollBar* CPanel2DScrollFactoryOps::CreateVerticalScrollBar(float flPos) {
    static_cast<IUIPanelScrollCreateHost*>(static_cast<void*>(UIPanel()))->SetSuppressPanelCreateEvents(true);
    CEdgeScrollBarCreate* pBar = new CEdgeScrollBarCreate(this, "VerticalScrollBar", false, m_bOverlayScrollBar);
    static_cast<IUIPanelScrollCreateHost*>(static_cast<void*>(UIPanel()))->SetSuppressPanelCreateEvents(false);
    pBar->SetScrollPosition(flPos, false);
    pBar->m_pPanel->SetVisible(true);
    return static_cast<IUIScrollBar*>(pBar);
}

// ---------------------------------------------------------------------------
// 5. CVerticalScrollForwardingPanel
// ---------------------------------------------------------------------------
bool CVerticalScrollForwardingPanel::BSetProperty(const CPanelSym16* pSym, const char* pszVal) {
    if (CPanelSym16("target").m_nId == pSym->m_nId) {
        m_strTarget = pszVal;
        return true;
    }
    return BaseSetProperty(CPanelSym16(*pSym), pszVal);
}

// ---------------------------------------------------------------------------
// 6. CNumberEntry
// ---------------------------------------------------------------------------
CNumberEntry* CreateNumberEntryPanel(const char* pszId, IUIPanelFactoryParent* pParent) {
    return new CNumberEntry(pParent ? pParent->GetPanel2D() : nullptr, pszId);
}

bool CNumberEntry::OnDecrement() {
    SetValue(m_nValue - m_nIncrement, true);
    return true;
}

bool CNumberEntry::OnIncrement() {
    SetValue(m_nValue + m_nIncrement, true);
    return true;
}

bool CNumberEntry::OnMouseWheel(const CNumberWheelEvent* pEvt) {
    int32_t nDelta = (pEvt->m_nDelta > 0) ? m_nIncrement : -m_nIncrement;
    SetValue(m_nValue + nDelta, true);
    return true;
}

// ---------------------------------------------------------------------------
// 7. CDragZoom handlers & event descriptor
// ---------------------------------------------------------------------------
void* BuildDragZoomEventDesc(void* pOutDesc, void* pMeta) {
    const char* aArgs[3] = { "float", "float", "bool" };
    RegisterScrollEventDescriptor(pOutDesc, aArgs, 3, pMeta);
    return pOutDesc;
}

bool CDragZoomOps::OnMouseDoubleClick(const MouseData_t& code) {
    if (!m_bDisableReset) {
        SetZoomOffset(m_flAnchorY, m_flAnchorX);
    }
    return BaseOnMouseDoubleClick(code);
}

bool CDragZoomOps::OnMouseDown(const CDragZoomMouseData* pData) {
    IDragZoomWindow* pWin = static_cast<IDragZoomWindow*>(static_cast<void*>(m_pPanel->GetParentWindow())) /* IUIPanel slot 28 */;
    if (pWin) {
        pWin->SetCursorShape(6);
    }
    m_bDragging = true;
    m_bHasMoved = false;
    m_nDragTicks = 0;
    if (pData->m_nFlags & 0x100u) {
        m_flAnchorX = 0.0f;
        m_flAnchorY = 0.0f;
    }
    return BaseOnMouseEvent(pData);
}

bool CDragZoomOps::OnMouseUp(const CDragZoomMouseData* pData) {
    m_bDragging = false;
    m_bHasMoved = false;
    m_pZoomChild->m_pPanel->AddClass("DragZoomSlowTransition");
    m_pZoomChild->m_pPanel->RemoveClass("DragZoomFastTransition");
    m_pZoomChild->m_pPanel->ApplyStyles(true); // IUIPanel slot 70
    return BaseOnMouseEvent(pData);
}

} // namespace panorama
