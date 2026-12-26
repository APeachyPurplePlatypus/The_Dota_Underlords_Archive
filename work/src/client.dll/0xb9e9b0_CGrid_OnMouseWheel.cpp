// src: event names from the registrars of the event types below; class from RTTI (.?AVCGrid@panorama@@, vtable 0xcd87a0 slot 18).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_dispatch_event.h"
#include "include/panorama_grid_visible_children.h"
#include "../../include/source2/panorama/iuisoundsystem.h"
#include "../../include/source2/tier0/basetypes.h"

namespace panorama {

struct MoveUp {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c258
    static CUIEventType s_EventType;   // src: client.dll:0x104c258
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int nRepeats) {
        return new CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nRepeats);
    }
};

struct MoveDown {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c25c
    static CUIEventType s_EventType;   // src: client.dll:0x104c25c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int nRepeats) {
        return new CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nRepeats);
    }
};

struct MoveLeft {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c260
    static CUIEventType s_EventType;   // src: client.dll:0x104c260
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int nRepeats) {
        return new CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nRepeats);
    }
};

struct MoveRight {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c264
    static CUIEventType s_EventType;   // src: client.dll:0x104c264
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int nRepeats) {
        return new CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nRepeats);
    }
};

const uint32_t k_unModifierPairA = 0x03; // left / right pair, see KeyData_t::m_unModifiers

// client.dll:0xb9e9b0
// With the modifier held the wheel moves the focus by a whole page of cells, otherwise it sends move events.
bool CGrid::OnMouseWheel(const MouseData_t& code) {
    if (code.m_unModifiers & k_unModifierPairA) {
        int nVisibleChildren = GetVisibleChildCount();
        int nFocusedItem = GetItemCount();
        int nDelta = code.m_nDelta;
        if (nVisibleChildren > 0 && nDelta >= 0) {
            UIEngine()->UISoundSystem()->Unk_03(
                UIEngine()->UISoundSystem()->PlaySound("focus_change_fastscroll", 2, 1.0f, 0.2f, 0.0f), 0.4f);
            ResetScrollState();
            GetItem(Max(0, nFocusedItem - m_nMaxVisibleCols * m_nMaxVisibleRows))->m_pPanel->UpdateFocusInContext();
            return true;
        }
        if (nVisibleChildren > 0 && nDelta < 0) {
            UIEngine()->UISoundSystem()->Unk_03(
                UIEngine()->UISoundSystem()->PlaySound("focus_change_fastscroll", 2, 1.0f, 0.2f, 0.0f), 0.4f);
            ResetScrollState();
            GetItem(Min(nVisibleChildren - 1, nFocusedItem + m_nMaxVisibleCols * m_nMaxVisibleRows))->m_pPanel->UpdateFocusInContext();
            return true;
        }
    }

    CPanel2D* pTarget = m_hFocusChild.Get();
    if (!pTarget)
        pTarget = this;
    if (code.m_nDelta < 0) {
        if (m_nScrollAxis == 0)
            DispatchEventAsync(0.0f, MoveRight(), pTarget, code.m_nRepeats);
        else
            DispatchEventAsync(0.0f, MoveDown(), pTarget, code.m_nRepeats);
    } else {
        if (m_nScrollAxis == 0)
            DispatchEventAsync(0.0f, MoveLeft(), pTarget, code.m_nRepeats);
        else
            DispatchEventAsync(0.0f, MoveUp(), pTarget, code.m_nRepeats);
    }
    return true;
}

} // namespace panorama
