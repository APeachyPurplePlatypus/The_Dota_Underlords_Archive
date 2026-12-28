// src: RTTI (.?AVCSlider@panorama@@, .?AVCSlottedSlider@panorama@@, .?AV?$CUIPanelEvent1@_N@panorama@@),
//      str "SliderFocusChanged" (client.dll:0x104cf50).
// panorama::CSlider / CSlottedSlider methods:
//   CSlider::EventActivated (client.dll:0xb74810, 348 B, 3 chunks)
//   CSlider::OnMouseButtonDown (client.dll:0xb750a0, 366 B, 3 chunks)
//   CSlottedSlider::OnLayoutTraverse (client.dll:0xb74ec0, 467 B, 5 chunks)
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_dispatch_event.h"
#include "source2/mathlib_types.h"
#include "source2/panorama/iuiwindow.h"
#include "source2/panorama/slider.h"

namespace panorama {

struct SliderFocusChanged {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104cf50
    static CUIEventType s_EventType;   // src: client.dll:0x104cf50
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool bSelected) {
        return new CUIPanelEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, bSelected);
    }
};

// client.dll:0xb74810 (348 B, 3 chunks)
bool CSlider::EventActivated(EPanelEventSource_t eSource) {
    if (eSource == static_cast<EPanelEventSource_t>(3)) {
        if (!m_pPanel->IsSelected()) {
            m_pPanel->AddStyleFlag(k_EStyleFlagSelected);
            m_flDragStartValue = m_flValue;
        }
    } else {
        if (m_pPanel->IsSelected()) {
            m_pPanel->RemoveStyleFlag(k_EStyleFlagSelected);
        } else {
            m_pPanel->AddStyleFlag(k_EStyleFlagSelected);
            m_flDragStartValue = m_flValue;
        }
    }
    bool bSelected = (m_pPanel->GetStyleFlags() & 0x40) != 0;
    DispatchEvent(SliderFocusChanged(), this, bSelected);
    return false;
}

// client.dll:0xb750a0 (366 B, 3 chunks)
bool CSlider::OnMouseButtonDown(const MouseData_t& code) {
    if (code.m_nButton != 0)
        return false;
    m_bMouseDown = true;
    m_flMouseDownTime = static_cast<float>(g_pUIEngine->GetCurrentFrameTime());
    IUIPanel* pHovered = m_pPanel->GetParentWindow()->UIWindowInput()->GetHoveredPanel();
    CPanel2D* pHoveredClient = pHovered ? static_cast<CPanel2D*>(pHovered->ClientPtr()) : nullptr;
    if (!m_bDragging && pHoveredClient == m_pSliderThumb) {
        m_bDragging = true;
        m_flDragOffset = m_flValue - GetValueFromPosition(m_flLastMouseX, m_flLastMouseY);
    } else {
        Vector2D pts[2];
        pts[0].x = 0.0f;
        pts[0].y = 0.0f;
        float flHalfW = m_pSliderThumb->m_pPanel->GetActualRenderWidth() * 0.5f;
        float flHalfH = m_pSliderThumb->m_pPanel->GetActualRenderHeight() * 0.5f;
        pts[1].x = flHalfW;
        pts[1].y = flHalfH;
        m_pSliderThumb->TransformPoints(this, pts, pts, 2);
        m_flDragOffset = GetValueFromPosition(pts[0].x, pts[0].y) - GetValueFromPosition(pts[1].x, pts[1].y);
    }
    float flVal = GetValueFromPosition(m_flLastMouseX, m_flLastMouseY) + m_flDragOffset;
    SetValue(flVal);
    return true;
}

// client.dll:0xb74ec0 (467 B, 5 chunks)
void CSlottedSlider::OnLayoutTraverse(float flFinalWidth, float flFinalHeight) {
    CSlider::OnLayoutTraverse(flFinalWidth, flFinalHeight);
    if (m_eDirection == 0)
        return;
    float flThumbW = m_pSliderThumb->m_pPanel->GetActualRenderWidth();
    float flTrackW = m_pSliderTrack->m_pPanel->GetActualLayoutWidth() - flThumbW;
    float flTrackX = m_pSliderTrack->m_pPanel->GetActualXOffset();
    for (int i = 0; i < m_nNumNotches; ++i) {
        float flNotchW = m_vecNotchPanels[i]->m_pPanel->GetActualRenderWidth();
        float flX = (static_cast<float>(i) / static_cast<float>(m_nNumNotches - 1)) * flTrackW + flTrackX +
                    (flThumbW - flNotchW) * 0.5f;
        float flH = m_vecNotchPanels[i]->m_pPanel->GetActualRenderHeight();
        float flW = m_vecNotchPanels[i]->m_pPanel->GetActualLayoutWidth();
        float flY = m_pSliderTrack->m_pPanel->GetActualYOffset();
        m_vecNotchPanels[i]->m_pPanel->LayoutTraverse(flX, flY, flW, flH);
    }
}

} // namespace panorama
