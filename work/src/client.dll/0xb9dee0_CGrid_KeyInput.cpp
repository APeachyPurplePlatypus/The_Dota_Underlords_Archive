// src: event names from the registrars of the event types below; event classes from RTTI (.?AVCUIPanelEvent0@panorama@@, .?AVCUIEvent0@panorama@@).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_dispatch_event.h"
#include "../../include/source2/panorama/iuisoundsystem.h"

namespace panorama {

struct ScrollToTop {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c194
    static CUIEventType s_EventType;   // src: client.dll:0x104c194
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct ScrollToBottom {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c198
    static CUIEventType s_EventType;   // src: client.dll:0x104c198
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct PageUp {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c278
    static CUIEventType s_EventType;   // src: client.dll:0x104c278
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct PageDown {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c27c
    static CUIEventType s_EventType;   // src: client.dll:0x104c27c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct GridPageLeft {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d214
    static CUIEventType s_EventType;   // src: client.dll:0x104d214
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct GridPageRight {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d218
    static CUIEventType s_EventType;   // src: client.dll:0x104d218
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// guess: enumerator names, from the events the keys send.
enum {
    k_ePanoramaKeyHome = 0x4a,
    k_ePanoramaKeyEnd = 0x4b,
    k_ePanoramaKeyScrollUp = 0x59,
    k_ePanoramaKeyScrollDown = 0x5b,
};
// guess: enumerator names; the daisy wheel (client.dll:0xbbe5a0) handles 0x2e and 0x2f as analog triggers.
enum {
    k_eGamePadLeftBumper = 0x0f,
    k_eGamePadRightBumper = 0x10,
    k_eGamePadLeftTrigger = 0x2e,
    k_eGamePadRightTrigger = 0x2f,
};
const uint32_t k_unModifierPairA = 0x03; // left / right pairs, see KeyData_t::m_unModifiers
const uint32_t k_unModifierPairC = 0x30;

// client.dll:0xb9dee0
bool CGrid::OnKeyDown(const KeyData_t& code) {
    if (code.m_nKeyCode == k_ePanoramaKeyHome) {
        DispatchEvent(ScrollToTop(), this);
        return true;
    } else if (code.m_nKeyCode == k_ePanoramaKeyEnd) {
        DispatchEvent(ScrollToBottom(), this);
        return true;
    } else if (code.m_nKeyCode == k_ePanoramaKeyScrollUp) {
        if ((code.m_unModifiers & k_unModifierPairA) && !(code.m_unModifiers & k_unModifierPairC)) {
            DispatchEvent(PageUp(), this);
            return true;
        }
    } else if (code.m_nKeyCode == k_ePanoramaKeyScrollDown) {
        if ((code.m_unModifiers & k_unModifierPairA) && !(code.m_unModifiers & k_unModifierPairC)) {
            DispatchEvent(PageDown(), this);
            return true;
        }
    }
    return false;
}

// client.dll:0xb9dc30
bool CGrid::OnGamePadDown(const GamePadData_t& code) {
    if (code.m_eCode == k_eGamePadLeftBumper || code.m_eCode == k_eGamePadLeftTrigger) {
        DispatchEvent(GridPageLeft(), this);
        UIEngine()->UISoundSystem()->Unk_03(
            UIEngine()->UISoundSystem()->PlaySound("focus_change_fastscroll", 2, 0.2f, 0.0f, 1.0f), 0.4f);
        ResetScrollState();
        return true;
    } else if (code.m_eCode == k_eGamePadRightBumper || code.m_eCode == k_eGamePadRightTrigger) {
        DispatchEvent(GridPageRight(), this);
        UIEngine()->UISoundSystem()->Unk_03(
            UIEngine()->UISoundSystem()->PlaySound("focus_change_fastscroll", 2, 0.8f, 0.0f, 1.0f), 0.4f);
        ResetScrollState();
        return true;
    }
    return CPanel2D::OnGamePadDown(code);
}

} // namespace panorama
