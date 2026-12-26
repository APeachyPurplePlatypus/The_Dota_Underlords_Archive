// src: event names from the registrars of the event types below; the handlers are bound in the constructor client.dll:0xb144f0;
//      class from RTTI (.?AVCCarousel@panorama@@); str "CursorVisible" (through client.dll:0x104bb00).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_dispatch_event.h"
#include "source2/tier0/basetypes.h"

extern "C" __declspec(dllimport) float RandomFloat(float flMin, float flMax); // src: imp:vstdlib.dll!RandomFloat

namespace panorama {

struct SetCarouselSelectedChild {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104baf4
    static CUIEventType s_EventType;   // src: client.dll:0x104baf4
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, CPanelPtr<CPanel2D> pChild) {
        return new CUIEvent1<CPanelPtr<CPanel2D>>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, pChild);
    }
};

struct CarouselChildrenChanged {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104baf8
    static CUIEventType s_EventType;   // src: client.dll:0x104baf8
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct CarouselAutoScroll {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104bb0c
    static CUIEventType s_EventType;   // src: client.dll:0x104bb0c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, uint8_t unSerial) {
        return new CUIEvent1<uint8_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, unSerial);
    }
};

struct ResetCarouselMouseWheelCounts {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104baf0
    static CUIEventType s_EventType;   // src: client.dll:0x104baf0
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

extern const char* g_pszCursorVisibleClass;        // src: client.dll:0x104bb00, "CursorVisible"

const float k_flMouseWheelResetTime = 0.4f;   // guess: name
const float k_flMouseWheelCheckTime = 0.401f; // guess: name; just after the reset time

// client.dll:0xb16680
void CCarousel::SendFocusedChildChanged() {
    CPanelPtr<CPanel2D> pChild;
    pChild.m_Handle = m_pFocusedChild.m_Handle;
    DispatchEvent(SetCarouselSelectedChild(), this, pChild);
    if (m_bAutoScrollQueued) {
        m_unAutoScrollSerial++;
        m_bAutoScrollQueued = false;
        QueueAutoScroll();
    }
}

// client.dll:0xb167a0
void CCarousel::QueueAutoScroll() {
    if (m_bAutoScrollQueued || !BAutoScrolls() || GetChildCount() <= 1)
        return;

    m_bAutoScrollQueued = true;
    float flDelay = Max(m_flAutoScrollDelay, 0.0f);
    flDelay += m_flAutoScrollRandomDelay > 0.0f ? RandomFloat(0.0f, m_flAutoScrollRandomDelay) : 0.0f;
    DispatchEventAsync(flDelay, CarouselAutoScroll(), this, ++m_unAutoScrollSerial);
}

// client.dll:0xb17070
CLabel* CCarousel::GetTitleLabel() {
    if (!m_pTitle) {
        m_pTitle = new CLabel(this, "CarouselTitle");
        if (GetChildCount() > 1)
            MoveChildAfter(m_pTitle, GetChild(0));

        int nFocused = GetFocusedChildIndex();
        CPanel2D* pFocused = nFocused != -1 ? GetChild(nFocused) : m_pTitle;
        m_pFocusedChild.SetClient(pFocused);
    }
    return m_pTitle;
}

// client.dll:0xb17ab0
bool CCarousel::OnWindowCursorHidden(IUIWindow* pWindow) {
    if (pWindow == m_pPanel->GetParentWindow())
        m_pPanel->RemoveClass(g_pszCursorVisibleClass);
    return false;
}

// client.dll:0xb17b00
bool CCarousel::OnWindowCursorShown(IUIWindow* pWindow) {
    if (pWindow == m_pPanel->GetParentWindow())
        m_pPanel->AddClass(g_pszCursorVisibleClass);
    return false;
}

// client.dll:0xb18bc0
int CCarousel::GetFocusedChildIndex() {
    CPanel2D* pFocused = m_pFocusedChild.Get();
    return pFocused ? m_pPanel->GetChildIndex(pFocused->UIPanel()) : -1;
}

// client.dll:0xb19db0
void CCarousel::SavePositionsBeforeChange() {
    if (m_pSavedPositions)
        return;

    m_pSavedPositions = new CarouselPositions_t();
    m_pSavedPositions->m_nFocusedChild = GetFocusedChildIndex();
    m_pSavedPositions->m_vecChildren.EnsureCapacity(GetChildCount());
    for (int i = 0; i < GetChildCount(); ++i)
        m_pSavedPositions->m_vecChildren.AddToTail(GetChild(i));
    UIEngine()->CallBeforeStyleAndLayout(UIPanel());
}

// client.dll:0xb1a040
void CCarousel::OnAfterChildrenChanged() {
    DispatchEvent(CarouselChildrenChanged(), this);
    QueueAutoScroll();
    m_nMaxChildCount = Max(m_nMaxChildCount, GetChildCount());
}

// client.dll:0xb1b3f0
bool CCarousel::OnResetMouseWheelCounts() {
    if (UIEngine()->GetCurrentFrameTime() - m_flLastMouseWheelTime > k_flMouseWheelResetTime) {
        m_flLastMouseWheelTime = 0.0;
        m_nMouseWheelCount = 0;
    } else {
        float flDelay = k_flMouseWheelCheckTime - UIEngine()->GetCurrentFrameTime() - m_flLastMouseWheelTime;
        DispatchEventAsync(flDelay, ResetCarouselMouseWheelCounts(), this);
    }
    return true;
}

} // namespace panorama
