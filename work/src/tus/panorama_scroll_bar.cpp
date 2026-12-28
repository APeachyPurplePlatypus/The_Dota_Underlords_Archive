// src: client.dll RTTI .?AVCBaseScrollBar@panorama@@, .?AVCScrollBar@panorama@@, .?AVCHorizontalScrollBar@panorama@@,
//      .?AVCVerticalScrollBar@panorama@@; strings "ScrollThumb", "DragScrolling", "Flick", "DragScrollFlickTime", "MouseDown",
//      "@panorama_dragscroll_minflickvelocity" and its three siblings (registered at 0x72280..0x72340).
// Recipe: panorama area, 14.29.30148 valve /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <float.h>
#include <math.h>
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama/iuiwindow.h"
#include "source2/panorama/multiple_base_delegate.h"
#include "source2/panorama/scroll_bar.h"
#include "source2/panorama_panel2d.h"
#include "source2/client_panorama_html_events.h"
#include "source2/tier1/convar.h"
#include "source2/panorama/transition_properties.h"

extern ConVar panorama_dragscroll_minflickvelocity;    // src: client.dll:0x1123f90
extern ConVar panorama_dragscroll_maxflickvelocity;    // src: client.dll:0x1124020
extern ConVar panorama_dragscroll_minflickvelocity_vr; // src: client.dll:0x11240b0
extern ConVar panorama_dragscroll_maxflickvelocity_vr; // src: client.dll:0x1124140

namespace panorama {

extern CPanoramaSymbol g_symPanelType_CBaseScrollBar; // src: client.dll:0x104d2f8
extern CStyleSymbol g_SymTransform;                   // src: client.dll:0x112301b, registered with "transform"

// Event descriptors. s_symEvent and s_EventType are the same global: the registry takes the symbol, a new event its id.
struct ScrollFlickTimeout {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d308
    static CUIEventType s_EventType;   // src: client.dll:0x104d308
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct ScrollInertiaTimeout {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d30c
    static CUIEventType s_EventType;   // src: client.dll:0x104d30c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// guess: names of the enumerators except Percent; the units of CUILength.
enum { k_EUILengthPixels = 1, k_EUILengthPercent = 2 };

// src: public SDK mathlib/mathlib.h clamp( float, float, float )
inline float clamp(float val, float minVal, float maxVal) {
    return val > maxVal ? maxVal : (val < minVal ? minVal : val);
}

// src: public SDK tier0/basetypes.h
template <class T> inline T Min(T a, T b) { return a < b ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

// guess: names. The time an inertia movement takes and the longest step of it.
const float k_flInertiaTime = 0.4f;
const float k_flInertiaMaxStep = 0.1f;

// client.dll:0xbaaba0. Not recorded: the shipped copy of its own clears m_bNoFlick after the other members, the copy expanded in
// client.dll:0xbaad00 clears it first (five forms tried).
CBaseScrollBar::CBaseScrollBar(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID, 1), m_bNoFlick(false)
{
    m_flLastScrollTime = 0.0;
    m_flRangeMin = 0.0f;
    m_flRangeMax = 0.0f;
    m_flWindowSize = 0.0f;
    m_flScrollPos = 0.0f;
    m_bLastMoveImmediate = false;
    m_eTransitionTimingFunction = k_EAnimationTimingFunctionNone;
    m_flTransitionDuration = 0.0;
    m_flFlickTime = 0.0f;
    m_flInertiaVelocity = 0.0f;
    m_flInertiaPos = 0.0f;
    m_flInertiaLastTime = 0.0f;
    m_flInertiaStartTime = 0.0f;

    if (!UIEngine()->HaveEventHandlersRegisteredForType(g_symPanelType_CBaseScrollBar)) {
        if (UIEngine())
            UIEngine()->RegisterPanelTypeEventHandler(ScrollFlickTimeout::s_symEvent, g_symPanelType_CBaseScrollBar,
                                                      MakeMultipleBaseDelegate(static_cast<CBaseScrollBar*>(nullptr), &CBaseScrollBar::EventScrollFlickTimeout), false);
        if (UIEngine())
            UIEngine()->RegisterPanelTypeEventHandler(ScrollInertiaTimeout::s_symEvent, g_symPanelType_CBaseScrollBar,
                                                      MakeMultipleBaseDelegate(static_cast<CBaseScrollBar*>(nullptr), &CBaseScrollBar::EventScrollInertiaTimeout), false);
    }
}

// client.dll:0xbaad00 (488 B)
CScrollBar::CScrollBar(CPanel2D* pParent, const char* pchPanelID) : CBaseScrollBar(pParent, pchPanelID)
{
    m_pThumb = new CPanel2D(this, "ScrollThumb");
    m_pThumb->m_pPanel->AddClass("ScrollThumb");
    m_bDragging = false;
    m_bDragStartPending = false;
    m_flMousePosition = 0.0f;
    m_flDragStartMouse = 0.0f;
    m_flDragStartScroll = 0.0f;
    m_pPanel->SetMouseTracking(true);
    m_pPanel->SetAcceptsInput(true);
}

// client.dll:0xbaaef0 (26 B, a leaf)
CBaseScrollBar::~CBaseScrollBar() {}

// client.dll:0xaf6420 (23 B)
IUIPanelClient* IUIScrollBar::ClientPtr()
{
    return UIPanel()->ClientPtr();
}

// client.dll:0xaff020 (129 B)
void CBaseScrollBar::SetRange(float flMin, float flMax)
{
    if (m_flRangeMin != flMin || m_flRangeMax != flMax) {
        m_flRangeMin = flMin;
        m_flRangeMax = flMax;
        if (GetParentClient())
            GetParentClient()->m_pPanel->InvalidatePosition();
        OnScrollBarStateChanged(false, true);
    }
}

// client.dll:0xaff0d0 (118 B)
void CBaseScrollBar::SetWindowSize(float flSize)
{
    if (m_flWindowSize != flSize) {
        m_flWindowSize = flSize;
        if (GetParentClient())
            GetParentClient()->m_pPanel->InvalidatePosition();
        OnScrollBarStateChanged(false, true);
    }
}

// client.dll:0xaf9eb0 (36 B)
EAnimationTimingFunction CBaseScrollBar::GetTransitionTimingFunction()
{
    if (m_eTransitionTimingFunction == k_EAnimationTimingFunctionNone)
        UpdateTransition();
    return m_eTransitionTimingFunction;
}

// client.dll:0xaf9e70 (52 B)
double CBaseScrollBar::GetTransitionDuration()
{
    if (m_flTransitionDuration == 0.0)
        UpdateTransition();
    return m_flTransitionDuration;
}

// client.dll:0xbab2b0 (196 B). It matches beside OnDragScrollEnd (0xbab890), which does not match itself. Both send the flick event, so the
// compiler keeps DispatchEventAsync as a function and calls it here, as the shipped code does. Control without OnDragScrollEnd: this is
// the only caller, the call is expanded and the function grows to 396 B.
// Slot 127 of the parent asks whether its content still moves.
bool CBaseScrollBar::EventScrollFlickTimeout(const CPanelPtr<IUIPanel>& pPanel)
{
    if (m_pPanel->HasClass("Flick") && GetParentClient()->UIPanel()->Unk_127()) {
        DispatchEventAsync(0.1f, ScrollFlickTimeout(), this);
        return true;
    }
    if (m_pPanel->HasClass("Flick")) {
        m_pPanel->RemoveClass("Flick");
        m_pPanel->ApplyStyles(true);
        SyncScrollPosition();
    }
    return true;
}

// client.dll:0xbab380 (487 B)
bool CBaseScrollBar::EventScrollInertiaTimeout(const CPanelPtr<IUIPanel>& pPanel)
{
    double flNow = UIEngine()->GetCurrentFrameTime();
    double flStep = flNow - m_flInertiaLastTime;
    m_flInertiaLastTime = static_cast<float>(flNow);
    double flElapsed = flNow - m_flInertiaStartTime;
    bool bContinue = flElapsed < k_flInertiaTime;
    if (m_pPanel->HasClass("DragScrolling"))
        bContinue = false;
    float flRemaining = static_cast<float>((k_flInertiaTime - flElapsed) / k_flInertiaTime);
    m_flInertiaPos += static_cast<float>(sqrtf(Max(flRemaining, 0.0f)) * Min<double>(flStep, k_flInertiaMaxStep)) * m_flInertiaVelocity;
    if (bContinue) {
        SetScrollPosition(m_flInertiaPos, true);
        DispatchEventAsync(0.01f, ScrollInertiaTimeout(), this);
    } else {
        SyncScrollPosition();
    }
    return true;
}

// client.dll:0xbab590 (307 B). guess: the first named parent was an argument of a message that the release build drops.
void CBaseScrollBar::UpdateTransition()
{
    const TransitionProperties_t* pTransition = m_pPanel->AccessIUIStyle()->GetTransitionProperties(g_SymTransform);
    if (pTransition) {
        m_eTransitionTimingFunction = static_cast<EAnimationTimingFunction>(pTransition->m_eTimingFunction);
        m_flTransitionDuration = pTransition->m_flDuration;
        if (m_eTransitionTimingFunction == k_EAnimationTimingFunctionCubicBezier) {
            for (int i = 0; i < 4; i++) {
                m_flTransitionCurve[i][0] = pTransition->m_curve.m_vecPoints[i].x;
                m_flTransitionCurve[i][1] = pTransition->m_curve.m_vecPoints[i].y;
            }
        }
    } else {
        CPanel2D* pParent = GetParentClient();
        while (pParent && !pParent->m_pPanel->GetID())
            pParent = pParent->GetParentClient();
        if (pParent)
            pParent->m_pPanel->GetID();
        m_eTransitionTimingFunction = k_EAnimationTimingFunctionEaseOut;
        m_flTransitionDuration = 0.2;
    }
    m_flFlickTime = GetLayoutDefineFloat("DragScrollFlickTime", 1.0f);
}

// client.dll:0xbabaf0 (249 B)
bool CBaseScrollBar::OnDragScroll(int nPos, int nStart)
{
    if (!m_pPanel->HasClass("DragScrolling")) {
        m_pPanel->AddClass("DragScrolling");
        if (m_pPanel->HasClass("Flick")) {
            m_pPanel->RemoveClass("Flick");
            m_pPanel->ApplyStyles(true);
            SyncScrollPosition();
        }
    }

    int nCurrent = static_cast<int>(GetDisplayedScrollPos());
    int nMax = static_cast<int>(GetRangeMax() - GetWindowSize());
    int nTarget = nCurrent + (nPos - nStart);
    if (nTarget >= 0 && nTarget < nMax)
        SetScrollPosition(static_cast<float>(nTarget), true);
    return true;
}

// client.dll:0xbab890 (594 B). Not recorded, does not match: 625 B. The shipped code forms the pointer to the whole object before the three
// flick steps, ours only for the event. The text has only calls that the shipped function makes. It matters for EventScrollFlickTimeout.
// Draft: work/nearmiss/client.dll/0xbab890_CBaseScrollBar_OnDragScrollEnd.cpp.
bool CBaseScrollBar::OnDragScrollEnd(int nPos, float flVelocity)
{
    int nCurrent = static_cast<int>(GetDisplayedScrollPos());
    int nMax = static_cast<int>(GetRangeMax() - GetWindowSize());
    m_pPanel->RemoveClass("DragScrolling");

    float flMinVelocity = m_pPanel->GetParentWindow()->BIsVRWindow() ? panorama_dragscroll_minflickvelocity_vr.GetFloat()
                                                                    : panorama_dragscroll_minflickvelocity.GetFloat();
    if (m_bNoFlick)
        flMinVelocity = FLT_MAX;
    float flFlickTime = m_flFlickTime;
    float flMaxVelocity = m_pPanel->GetParentWindow()->BIsVRWindow() ? panorama_dragscroll_maxflickvelocity_vr.GetFloat()
                                                                    : panorama_dragscroll_maxflickvelocity.GetFloat();
    flVelocity = clamp(flVelocity, -flMaxVelocity, flMaxVelocity);
    if (flVelocity > flMinVelocity || flVelocity < -flMinVelocity) {
        float flTarget = static_cast<float>(nCurrent);
        m_pPanel->AddClass("Flick");
        m_pPanel->ApplyStyles(true);
        DispatchEventAsync(0.1f, ScrollFlickTimeout(), this);
        flTarget = clamp(flTarget - flFlickTime * flVelocity, 0.0f, static_cast<float>(nMax));
        MoveTo(flTarget, false, false);
    }
    return true;
}

// client.dll:0xbabbf0 (430 B)
void CBaseScrollBar::MoveTo(float flPos, bool bImmediate, bool bStopFlick)
{
    if (bStopFlick && m_pPanel->HasClass("Flick")) {
        m_pPanel->RemoveClass("Flick");
        m_pPanel->ApplyStyles(true);
        SyncScrollPosition();
    }
    if (m_flScrollPos != flPos) {
        m_flScrollPos = flPos;
        m_flLastScrollTime = UIEngine()->GetCurrentFrameTime();
        if (GetParentClient()) {
            if (GetParentClient()->m_pPanel->IsChildPositionValid() && GetParentClient()->m_pPanel->IsPositionValid()) {
                OnScrollBarStateChanged(bImmediate, true);
            } else {
                OnScrollBarStateChanged(bImmediate, false);
                m_bLastMoveImmediate = bImmediate;
            }
            GetParentClient()->m_pPanel->InvalidatePosition();
            GetParentClient()->m_pPanel->OnScrollPositionChanged();
        }
    }
}

// client.dll:0xafbd30 (63 B)
bool CScrollBar::OnMouseButtonUp(const MouseData_t& code)
{
    if (code.m_nButton != 0)
        return false;
    m_bDragging = false;
    UpdateDrag();
    m_pPanel->RemoveClass("MouseDown");
    return true;
}

// client.dll:0xaf8f20 (67 B)
float CHorizontalScrollBar::GetContentLength()
{
    return GetParentClient()->m_pPanel->GetContentWidth();
}

// client.dll:0xaf8f70 (67 B)
float CVerticalScrollBar::GetContentLength()
{
    return GetParentClient()->m_pPanel->GetContentHeight();
}

// client.dll:0xaf8ff0 (56 B)
float CHorizontalScrollBar::GetDisplayedScrollPos()
{
    return -GetParentClient()->m_pPanel->GetScrollOffsetX();
}

// client.dll:0xaf9030 (56 B)
float CVerticalScrollBar::GetDisplayedScrollPos()
{
    return -GetParentClient()->m_pPanel->GetScrollOffsetY();
}

// client.dll:0xbabda0 (83 B)
void CHorizontalScrollBar::SyncScrollPosition()
{
    float flPos = GetParentClient()->UIPanel()->GetScrollPosX();
    SetScrollPosition(flPos, true);
}

// client.dll:0xbabe00 (83 B)
void CVerticalScrollBar::SyncScrollPosition()
{
    float flPos = GetParentClient()->UIPanel()->GetScrollPosY();
    SetScrollPosition(flPos, true);
}

// client.dll:0xb863d0 (326 B)
void CHorizontalScrollBar::UpdateThumb(bool bImmediate)
{
    CUILength zero;
    zero.m_flValue = 0.0f;
    zero.m_eType = k_EUILengthPixels;
    if (GetRangeSize() >= 0.001f) {
        float flPos = (GetScrollPos() - GetRangeMin()) / GetRangeSize() * 100.0f;
        CUILength length;
        length.m_flValue = flPos;
        length.m_eType = k_EUILengthPercent;
        if (bImmediate)
            m_pThumb->SetPositionWithoutTransition(length, zero, zero, false);
        else
            m_pThumb->SetPosition(length, zero, zero, false);
        length.m_flValue = GetWindowSize() / GetRangeSize() * 100.0f;
        m_pThumb->m_pPanel->AccessIUIStyleDirty()->SetWidth(length);
        length.m_flValue = 100.0f;
        m_pThumb->m_pPanel->AccessIUIStyleDirty()->SetHeight(length);
        m_bLastMoveImmediate = bImmediate;
    }
}

// client.dll:0xb86520 (326 B)
void CVerticalScrollBar::UpdateThumb(bool bImmediate)
{
    CUILength zero;
    zero.m_flValue = 0.0f;
    zero.m_eType = k_EUILengthPixels;
    if (GetRangeSize() >= 0.001f) {
        float flPos = (GetScrollPos() - GetRangeMin()) / GetRangeSize() * 100.0f;
        CUILength length;
        length.m_flValue = flPos;
        length.m_eType = k_EUILengthPercent;
        if (bImmediate)
            m_pThumb->SetPositionWithoutTransition(zero, length, zero, false);
        else
            m_pThumb->SetPosition(zero, length, zero, false);
        length.m_flValue = GetWindowSize() / GetRangeSize() * 100.0f;
        m_pThumb->m_pPanel->AccessIUIStyleDirty()->SetHeight(length);
        length.m_flValue = 100.0f;
        m_pThumb->m_pPanel->AccessIUIStyleDirty()->SetWidth(length);
        m_bLastMoveImmediate = bImmediate;
    }
}

} // namespace panorama
