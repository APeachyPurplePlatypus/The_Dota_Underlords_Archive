// src: event names from the registrars of the event types below; class from RTTI (.?AVCCarousel@panorama@@).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <stdlib.h>

#include "include/panorama_dispatch_event.h"

#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define CLAMP(val, min, max) (((val) > (max)) ? (max) : (((val) < (min)) ? (min) : (val)))

namespace panorama {

struct MoveLeft {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c260
    static CUIEventType s_EventType;   // src: client.dll:0x104c260
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int32_t nRepeats) {
        return new CUIEvent1<int32_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nRepeats);
    }
};

struct MoveRight {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c264
    static CUIEventType s_EventType;   // src: client.dll:0x104c264
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int32_t nRepeats) {
        return new CUIEvent1<int32_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nRepeats);
    }
};

struct ResetCarouselMouseWheelCounts {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104baf0
    static CUIEventType s_EventType;   // src: client.dll:0x104baf0
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

const float k_flMinMouseWheelInterval = 0.01f; // guess: name
const float k_flMouseWheelAccelWindow = 0.28f; // guess: name
const float k_flMinMoveInterval = 0.12f;       // guess: name
const float k_flMouseWheelCheckTime = 0.401f;  // guess: name

// client.dll:0xb1a8c0
bool CCarousel::OnMouseWheel(const MouseData_t& code) {
    float flDelay = 0.0f;
    int nRepeats = abs(code.m_nDelta);

    if ((m_pPanel->GetStyleFlags() & 0x82) == 0)
        return false;

    if (UIEngine()->GetCurrentFrameTime() - m_flLastMouseWheelTime < k_flMinMouseWheelInterval)
        return true;

    if (UIEngine()->GetCurrentFrameTime() - m_flLastMouseWheelTime > k_flMouseWheelAccelWindow || m_nMouseWheelCount < 4)
        nRepeats = 1;

    CPanel2D* pFocused = m_pFocusedChild.Get();
    int nFocused = pFocused ? m_pPanel->GetChildIndex(pFocused->UIPanel()) : -1;

    if (code.m_nDelta < 0)
        nRepeats = CLAMP(nRepeats, 1, MAX(GetChildCount() - nFocused - 1, 1));
    else
        nRepeats = CLAMP(nRepeats, 1, MAX(nFocused, 1));

    for (int i = 0; i < nRepeats; ++i) {
        if (code.m_nDelta < 0)
            DispatchEventAsync(flDelay, MoveRight(), m_pFocusedChild.Get(), code.m_nRepeats);
        else
            DispatchEventAsync(flDelay, MoveLeft(), m_pFocusedChild.Get(), code.m_nRepeats);

        if (i < 2)
            flDelay += k_flMinMoveInterval;
    }

    if (m_nMouseWheelCount == 0)
        DispatchEventAsync(k_flMouseWheelCheckTime, ResetCarouselMouseWheelCounts(), this);

    m_nMouseWheelCount++;
    m_flLastMouseWheelTime = UIEngine()->GetCurrentFrameTime();
    return true;
}

} // namespace panorama
