// src: client.dll: strings "onactivate", "oncancel", "oncontextmenu", "ondblclick" and the others below; CPanel2D::InitPanel (0xafa260) registers
//      EventCancelled and EventContextMenu for the events "Cancelled" and "ContextMenu"; vtable slot 16 of CPanel2D (0xcbd900).
// Recipe: panorama area, 14.29.30148 valve /Ob3 /fp:fast.
#include "source2/panorama/panel2d.h"

namespace panorama {

// client.dll:0xaf6310 (134 B)
void CPanel2D::ClearOnActivate()
{
    static CPanoramaSymbol s_symEvent("onactivate");
    m_pPanel->ClearPanelEvent(s_symEvent);
}

// client.dll:0xaf8070 (134 B)
bool CPanel2D::EventCancelled(const CPanelPtr<IUIPanel>& pPanel, EPanelEventSource_t eSource)
{
    static CPanoramaSymbol s_symEvent("oncancel");
    return m_pPanel->DispatchPanelEvent(s_symEvent);
}

// client.dll:0xaf8100 (134 B)
bool CPanel2D::EventContextMenu(const CPanelPtr<IUIPanel>& pPanel)
{
    static CPanoramaSymbol s_symEvent("oncontextmenu");
    return m_pPanel->DispatchPanelEvent(s_symEvent);
}

// client.dll:0xafbad0 (134 B)
bool CPanel2D::OnMouseButtonDoubleClick(const MouseData_t& code)
{
    static CPanoramaSymbol s_symEvent("ondblclick");
    return m_pPanel->DispatchPanelEvent(s_symEvent);
}

// client.dll:0xafe980 (151 B)
void CPanel2D::SetOnActivate(IUIEvent* pEvent)
{
    static CPanoramaSymbol s_symEvent("onactivate");
    m_pPanel->SetPanelEvent(s_symEvent, pEvent);
}

// client.dll:0xafea20 (178 B)
void CPanel2D::SetOnActivate(const char* pchValue)
{
    static CPanoramaSymbol s_symEvent("onactivate");
    ParsePanelEvent(s_symEvent, pchValue, m_pPanel->GetJavaScriptContextParent());
}

// client.dll:0xafeae0 (151 B)
void CPanel2D::SetOnCancel(IUIEvent* pEvent)
{
    static CPanoramaSymbol s_symEvent("oncancel");
    m_pPanel->SetPanelEvent(s_symEvent, pEvent);
}

// client.dll:0xafeb80 (151 B)
void CPanel2D::SetOnContextMenu(IUIEvent* pEvent)
{
    static CPanoramaSymbol s_symEvent("oncontextmenu");
    m_pPanel->SetPanelEvent(s_symEvent, pEvent);
}

// client.dll:0xafec20 (151 B)
void CPanel2D::SetOnDblClick(IUIEvent* pEvent)
{
    static CPanoramaSymbol s_symEvent("ondblclick");
    m_pPanel->SetPanelEvent(s_symEvent, pEvent);
}

// client.dll:0xafecc0 (151 B)
void CPanel2D::SetOnMouseActivate(IUIEvent* pEvent)
{
    static CPanoramaSymbol s_symEvent("onmouseactivate");
    m_pPanel->SetPanelEvent(s_symEvent, pEvent);
}

// client.dll:0xafed60 (151 B)
void CPanel2D::SetOnMouseOut(IUIEvent* pEvent)
{
    static CPanoramaSymbol s_symEvent("onmouseout");
    m_pPanel->SetPanelEvent(s_symEvent, pEvent);
}

// client.dll:0xafee00 (151 B)
void CPanel2D::SetOnMouseOver(IUIEvent* pEvent)
{
    static CPanoramaSymbol s_symEvent("onmouseover");
    m_pPanel->SetPanelEvent(s_symEvent, pEvent);
}

// client.dll:0xafeea0 (151 B)
void CPanel2D::SetOnSelect(IUIEvent* pEvent)
{
    static CPanoramaSymbol s_symEvent("onselect");
    m_pPanel->SetPanelEvent(s_symEvent, pEvent);
}

// client.dll:0xaf6e80 (59 B)
bool CPanel2D::EventClearPanelEvent(const CPanelPtr<IUIPanel>& pPanel, const char* pchEvent)
{
    m_pPanel->ClearPanelEvent(CPanoramaSymbol(pchEvent));
    return true;
}

// client.dll:0xaf6ec0 (56 B)
bool CPanel2D::EventDispatchPanelEvent(const CPanelPtr<IUIPanel>& pPanel, const char* pchEvent)
{
    DispatchPanelEvent(CPanoramaSymbol(pchEvent));
    return true;
}

// client.dll:0xaf8680 (32 B)
bool CPanel2D::EventScrollPanelIntoView(const CPanelPtr<IUIPanel>& pPanel, ScrollBehavior_t eBehavior, bool bImmediate)
{
    m_pPanel->ScrollParentToMakePanelFit(eBehavior, bImmediate);
    return true;
}

// client.dll:0xaf8fc0 (35 B)
void CPanel2D::GetDebugPropertyInfo(CUtlVector<DebugPropertyOutput_t*>* pvecProperties)
{
    UIPanel()->GetDebugPropertyInfo(pvecProperties);
}

} // namespace panorama
