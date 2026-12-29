// src: RTTI (.?AVCAnimatedImageStrip@panorama@@ in client.dll:0xb64520, vtable slot 3);
//      event str "AdvanceAnimatedImageStripFrame" @ 0xcd0be0 (registered at 0x06f670 -> 0x104ce44);
//      RTTI .?AVCUIEventBase@panorama@@ (0xcbd5b0), .?AVCUIEvent0@panorama@@ (0xcbf4c0).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
// Reconstructed panorama::CAnimatedImageStrip::Paint (client.dll:0xb64520, 329 B, 5 chunks).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"
#include "include/panorama_dispatch_event.h"

namespace panorama {

struct AdvanceAnimatedImageStripFrame {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104ce44
    static CUIEventType s_EventType;   // src: client.dll:0x104ce44
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// client.dll:0xb64520 (329 B)
void CAnimatedImageStrip::Paint() {
    if (m_nCurrentFrame < 0)
        return;

    CImagePanel::Paint();

    if (!m_bStarted) {
        m_bStarted = true;
        if (m_bAnimating) {
            if (m_nCurrentFrame == m_nStopFrame) {
                m_bAnimating = false;
                m_nStopFrame = -1;
            } else {
                DispatchEventAsync(m_flFrameTime, AdvanceAnimatedImageStripFrame(), this);
            }
        }
    }
}

} // namespace panorama
