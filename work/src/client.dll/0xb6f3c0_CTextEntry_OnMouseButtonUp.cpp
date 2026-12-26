// src: RTTI (.?AVCTextEntry@panorama@@, vtable client.dll:0xcd19a0, slot 15); event name "Activated" from its registrar
//      (type global client.dll:0x104c120).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_dispatch_event.h"
#include "source2/panorama_events_p22.h"

namespace panorama {

struct Activated {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c120
    static CUIEventType s_EventType;   // src: client.dll:0x104c120
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, EPanelEventSource_t eSource) {
        return new CUIPanelEvent1<EPanelEventSource_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, eSource);
    }
};

// client.dll:0xb6f3c0
bool CTextEntry::OnMouseButtonUp(const MouseData_t& code) {
    if (code.m_nButton != 0)
        return CPanel2D::OnMouseButtonUp(code);

    if (m_bActivateOnClick) {
        DispatchEventAsync(0.0f, Activated(), this, static_cast<EPanelEventSource_t>(1));
        return CPanel2D::OnMouseButtonUp(code);
    }

    m_bMouseSelecting = false;
    if (!m_bReadOnly && (m_nSelEnd == -1 || m_nSelStart == -1)) {
        m_nSelStart = -1;
        m_nSelEnd = -1;
        m_bDirtyFlagB1 = true;
    }
    return true;
}

} // namespace panorama
