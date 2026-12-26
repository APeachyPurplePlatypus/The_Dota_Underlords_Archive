// src: event names from the registrars of the event types below; event classes from RTTI
//      (.?AV?$CUIEvent1@V?$CPanelPtr@VCPanel2D@panorama@@@panorama@@@panorama@@, .?AV?$CUIEvent2@_NV?$CPanelPtr@VCPanel2D@...,
//      .?AV?$CUIPanelEvent1@PEBD@panorama@@, client.dll).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/p5_panorama_buttons.h"

namespace panorama {

// guess: name. See 0xb54640_DispatchEvent_PanelEvents.cpp.
template <typename EVENT, typename... ARGS>
bool DispatchEvent(EVENT, IUIPanelClient* pTarget, ARGS... args) {
    if (!UIEngine()->AnyHandlerRegisteredForEvent(EVENT::s_symEvent))
        return false;
    return UIEngine()->DispatchEvent(EVENT::MakeEvent(pTarget, args...));
}

// guess: name. The handle of a panel, invalid for null.
inline CPanelPtr<CPanel2D> PanelPtrFromClient(CPanel2D* pPanel) {
    CPanelPtr<CPanel2D> ptr;
    IUIPanel* pUIPanel = pPanel ? pPanel->UIPanel() : nullptr;
    if (pUIPanel)
        ptr.m_Handle = UIEngine()->GetPanelHandle(pUIPanel);
    else
        ptr.m_Handle = g_InvalidPanelHandle;
    return ptr;
}

struct SetDebugTarget {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104ba00
    static CUIEventType s_EventType;   // src: client.dll:0x104ba00
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, CPanelPtr<CPanel2D> arg0) {
        return new CUIEvent1<CPanelPtr<CPanel2D>>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0);
    }
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, CPanel2D* pArg0) {
        return MakeEvent(pTarget, PanelPtrFromClient(pArg0));
    }
};

struct DropDownMenuClosed {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104cde4
    static CUIEventType s_EventType;   // src: client.dll:0x104cde4
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool arg0, CPanel2D* pArg1) {
        CPanelPtr<CPanel2D> arg1 = PanelPtrFromClient(pArg1);
        return new CUIEvent2<bool, CPanelPtr<CPanel2D>>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0, arg1);
    }
};

struct TextEntrySubmit {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104cee8
    static CUIEventType s_EventType;   // src: client.dll:0x104cee8
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* arg0) {
        return new CUIPanelEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0);
    }
};

// client.dll:0xb016f0
template bool DispatchEvent<SetDebugTarget, CPanel2D*>(SetDebugTarget, IUIPanelClient*, CPanel2D*);
// client.dll:0xb86670
template bool DispatchEvent<SetDebugTarget, CPanelPtr<CPanel2D>>(SetDebugTarget, IUIPanelClient*, CPanelPtr<CPanel2D>);
// client.dll:0xb5db90
template bool DispatchEvent<DropDownMenuClosed, bool, CPanel2D*>(DropDownMenuClosed, IUIPanelClient*, bool, CPanel2D*);
// client.dll:0xb65f90
template bool DispatchEvent<TextEntrySubmit, const char*>(TextEntrySubmit, IUIPanelClient*, const char*);

} // namespace panorama
