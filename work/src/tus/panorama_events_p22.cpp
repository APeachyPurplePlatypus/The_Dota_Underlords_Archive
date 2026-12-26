// Reconstructed Source 2 Translation Unit: panorama_events_p22.cpp
// src: client.dll:0xb2c6f0..0xbbd780 (27 Panorama library UIEvent/UIPanelEvent factories).
// Canonical recipe: area=panorama (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/panorama_events_p22.h"

namespace panorama {

CUIPanelEvent1<EPanelEventSource_t>* CreateUIEvent_Activated(IUIPanelClient* pTarget, EPanelEventSource_t eSource) {
    return new CUIPanelEvent1<EPanelEventSource_t>(g_EventType_Activated, pTarget ? pTarget->UIPanel() : nullptr, eSource);
}

CUIPanelEvent1<EPanelEventSource_t>* CreateUIEvent_Cancelled(IUIPanelClient* pTarget, EPanelEventSource_t eSource) {
    return new CUIPanelEvent1<EPanelEventSource_t>(g_EventType_Cancelled, pTarget ? pTarget->UIPanel() : nullptr, eSource);
}

CUIPanelEvent1<EPanelEventSource_t>* CreateUIEvent_ContextMenu(IUIPanelClient* pTarget, EPanelEventSource_t eSource) {
    return new CUIPanelEvent1<EPanelEventSource_t>(g_EventType_ContextMenu, pTarget ? pTarget->UIPanel() : nullptr, eSource);
}

CUIPanelEvent1<int>* CreateUIEvent_MovePanelDown(IUIPanelClient* pTarget, int nRepeatCount) {
    return new CUIPanelEvent1<int>(g_EventType_MovePanelDown, pTarget ? pTarget->UIPanel() : nullptr, nRepeatCount);
}

CUIPanelEvent1<int>* CreateUIEvent_MovePanelLeft(IUIPanelClient* pTarget, int nRepeatCount) {
    return new CUIPanelEvent1<int>(g_EventType_MovePanelLeft, pTarget ? pTarget->UIPanel() : nullptr, nRepeatCount);
}

CUIPanelEvent1<int>* CreateUIEvent_MovePanelRight(IUIPanelClient* pTarget, int nRepeatCount) {
    return new CUIPanelEvent1<int>(g_EventType_MovePanelRight, pTarget ? pTarget->UIPanel() : nullptr, nRepeatCount);
}

CUIPanelEvent1<int>* CreateUIEvent_MovePanelUp(IUIPanelClient* pTarget, int nRepeatCount) {
    return new CUIPanelEvent1<int>(g_EventType_MovePanelUp, pTarget ? pTarget->UIPanel() : nullptr, nRepeatCount);
}

CUIPanelEvent1<int>* CreateUIEvent_SlottedSliderValueChanged(IUIPanelClient* pTarget, int nValue) {
    return new CUIPanelEvent1<int>(g_EventType_SlottedSliderValueChanged, pTarget ? pTarget->UIPanel() : nullptr, nValue);
}

CUIPanelEvent1<int>* CreateUIEvent_ChildIndexSelected(IUIPanelClient* pTarget, int nIndex) {
    return new CUIPanelEvent1<int>(g_EventType_ChildIndexSelected, pTarget ? pTarget->UIPanel() : nullptr, nIndex);
}

CUIPanelEvent1<int>* CreateUIEvent_MouseScroll(IUIPanelClient* pTarget, int nDelta) {
    return new CUIPanelEvent1<int>(g_EventType_MouseScroll, pTarget ? pTarget->UIPanel() : nullptr, nDelta);
}

CUIPanelEvent1<int>* CreateUIEvent_FileOpenDialogSortByColumn(IUIPanelClient* pTarget, int nColumn) {
    return new CUIPanelEvent1<int>(g_EventType_FileOpenDialogSortByColumn, pTarget ? pTarget->UIPanel() : nullptr, nColumn);
}

CUIPanelEvent1<int>* CreateUIEvent_TextInputPickPanelDebouncePicked(IUIPanelClient* pTarget, int nIndex) {
    return new CUIPanelEvent1<int>(g_EventType_TextInputPickPanelDebouncePicked, pTarget ? pTarget->UIPanel() : nullptr, nIndex);
}

CUIEvent1<int>* CreateUIEvent_MoveDown(IUIPanelClient* pTarget, int nRepeatCount) {
    return new CUIEvent1<int>(g_EventType_MoveDown, pTarget ? pTarget->UIPanel() : nullptr, nRepeatCount);
}

CUIEvent1<int>* CreateUIEvent_MoveUp(IUIPanelClient* pTarget, int nRepeatCount) {
    return new CUIEvent1<int>(g_EventType_MoveUp, pTarget ? pTarget->UIPanel() : nullptr, nRepeatCount);
}

CUIEvent1<int>* CreateUIEvent_TabBackward(IUIPanelClient* pTarget, int nRepeatCount) {
    return new CUIEvent1<int>(g_EventType_TabBackward, pTarget ? pTarget->UIPanel() : nullptr, nRepeatCount);
}

CUIEvent1<int>* CreateUIEvent_TabForward(IUIPanelClient* pTarget, int nRepeatCount) {
    return new CUIEvent1<int>(g_EventType_TabForward, pTarget ? pTarget->UIPanel() : nullptr, nRepeatCount);
}

CUIEvent1<int>* CreateUIEvent_MoviePlayerSetRepresentation(IUIPanelClient* pTarget, int nRep) {
    return new CUIEvent1<int>(g_EventType_MoviePlayerSetRepresentation, pTarget ? pTarget->UIPanel() : nullptr, nRep);
}

CUIEvent1<int>* CreateUIEvent_CarouselNavIncrementSelectedIndex(IUIPanelClient* pTarget, int nDelta) {
    return new CUIEvent1<int>(g_EventType_CarouselNavIncrementSelectedIndex, pTarget ? pTarget->UIPanel() : nullptr, nDelta);
}

CUIEvent1<int>* CreateUIEvent_CarouselNavSetSelectedIndex(IUIPanelClient* pTarget, int nIndex) {
    return new CUIEvent1<int>(g_EventType_CarouselNavSetSelectedIndex, pTarget ? pTarget->UIPanel() : nullptr, nIndex);
}

CUIEvent1<int>* CreateUIEvent_EdgeScrollerDown(IUIPanelClient* pTarget, int nAmount) {
    return new CUIEvent1<int>(g_EventType_EdgeScrollerDown, pTarget ? pTarget->UIPanel() : nullptr, nAmount);
}

CUIEvent1<int>* CreateUIEvent_EdgeScrollerLeft(IUIPanelClient* pTarget, int nAmount) {
    return new CUIEvent1<int>(g_EventType_EdgeScrollerLeft, pTarget ? pTarget->UIPanel() : nullptr, nAmount);
}

CUIEvent1<int>* CreateUIEvent_EdgeScrollerRight(IUIPanelClient* pTarget, int nAmount) {
    return new CUIEvent1<int>(g_EventType_EdgeScrollerRight, pTarget ? pTarget->UIPanel() : nullptr, nAmount);
}

CUIEvent1<int>* CreateUIEvent_EdgeScrollerUp(IUIPanelClient* pTarget, int nAmount) {
    return new CUIEvent1<int>(g_EventType_EdgeScrollerUp, pTarget ? pTarget->UIPanel() : nullptr, nAmount);
}

CUIEvent1<int>* CreateUIEvent_UpdateCountdownInternal(IUIPanelClient* pTarget, int nToken) {
    return new CUIEvent1<int>(g_EventType_UpdateCountdownInternal, pTarget ? pTarget->UIPanel() : nullptr, nToken);
}

CUIPanelEvent2<bool, bool>* CreateUIEvent_HTMLBackForwardState(IUIPanelClient* pTarget, bool bCanBack, bool bCanForward) {
    return new CUIPanelEvent2<bool, bool>(g_EventType_HTMLBackForwardState, pTarget ? pTarget->UIPanel() : nullptr, bCanBack, bCanForward);
}

CUIEvent3<uint32_t, int, int>* CreateUIEvent_DelayLoadListLoadVisiblePanels(IUIPanelClient* pTarget, uint32_t unFlags, int nStart, int nEnd) {
    return new CUIEvent3<uint32_t, int, int>(g_EventType_DelayLoadListLoadVisiblePanels, pTarget ? pTarget->UIPanel() : nullptr, unFlags, nStart, nEnd);
}

CUIEvent3<float, float, bool>* CreateUIEvent_DragZoomWaitForContentPanelToDisplayForZoom(IUIPanelClient* pTarget, float flX, float flY, bool bImmediate) {
    return new CUIEvent3<float, float, bool>(g_EventType_DragZoomWaitForContentPanelToDisplayForZoom, pTarget ? pTarget->UIPanel() : nullptr, flX, flY, bImmediate);
}

} // namespace panorama
