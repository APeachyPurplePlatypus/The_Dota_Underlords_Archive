// src: RTTI (.?AVCPanel2D@panorama@@, vtable slot 13). The analog stick scrolls a panel that has analog stick scrolling
//      enabled.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <math.h>
#include "source2/panorama_panel2d.h"
#include "source2/panorama/iuiinputengine.h"

namespace panorama {

const int k_eGamePadCode_ScrollStick = 0x1a; // guess: name
const float k_flAnalogScrollSpeed = 0.05f;

// src: public SDK
template <class T>
inline T Max(T const& val1, T const& val2) {
    return val1 > val2 ? val1 : val2;
}

// guess: name; the shipped code tests the engine pointer before the call.
inline IUIInputEngine* UIInputEngine() { return UIEngine() ? UIEngine()->UIInputEngine() : nullptr; }

// client.dll:0xafb8a0
bool CPanel2D::OnGamePadAnalog(const GamePadData_t& code) {
    // slot 322 is the bar of the vertical direction (see 0xafc3a0_CPanel2D_OnMove.cpp)
    IUIScrollBar* pVerticalBar = UIPanel()->GetHorizontalScrollBar();
    IUIScrollBar* pHorizontalBar = UIPanel()->GetVerticalScrollBar();
    if (m_pPanel->GetAnalogStickScrollingEnabled() && (pVerticalBar || pHorizontalBar)) {
        if (code.m_eCode == k_eGamePadCode_ScrollStick) {
            float flDeadZone = UIInputEngine()->GetAnalogDeadZone(code.m_eCode) * 0.5f;
            if (pVerticalBar && fabsf(code.m_flAnalogY) > flDeadZone) {
                float flPos = pVerticalBar->GetScrollPos() - code.m_flAnalogY * k_flAnalogScrollSpeed;
                if (flPos > pVerticalBar->GetRangeMax() - pVerticalBar->GetWindowSize())
                    flPos = pVerticalBar->GetRangeMax() - pVerticalBar->GetWindowSize();
                else
                    flPos = Max(pVerticalBar->GetRangeMin(), flPos);
                pVerticalBar->SetScrollPosition(flPos, false);
                pVerticalBar->OnScrollBarStateChanged(false, true);
            }
            if (pHorizontalBar && fabsf(code.m_flAnalogX) > flDeadZone) {
                float flPos = pHorizontalBar->GetScrollPos() - code.m_flAnalogX * k_flAnalogScrollSpeed;
                if (flPos > pHorizontalBar->GetRangeMax() - pHorizontalBar->GetWindowSize())
                    flPos = pHorizontalBar->GetRangeMax() - pHorizontalBar->GetWindowSize();
                else
                    flPos = Max(pHorizontalBar->GetRangeMin(), flPos);
                pHorizontalBar->SetScrollPosition(flPos, false);
                pHorizontalBar->OnScrollBarStateChanged(false, true);
            }
        }
    }
    return false;
}

} // namespace panorama
