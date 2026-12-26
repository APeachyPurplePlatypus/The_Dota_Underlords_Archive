// src: called by the console commands "dac_scroll_camera_up" / "dac_scroll_camera_down" (client.dll:0x63c3c0, 0x63c3e0)
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_dac_camera_manager.h"
#include "source2/client_dac_input.h"

const int k_nDACCameraViewGame = 1;    // guess: name
const float k_flZoomPerScroll = 0.05f; // guess: name

// src: public Source SDK mathlib.h
inline float fpmin(float a, float b) { return (a < b) ? a : b; }
inline float fpmax(float a, float b) { return (a > b) ? a : b; }

// client.dll:0x63c2a0
void CDACCameraManager::ScrollCamera(int nDelta) {
    if (m_bHandlingInput || g_DACInput.m_nInputMode == 1)
        return;

    CDACCameraViewGame* pView = dynamic_cast<CDACCameraViewGame*>(GetView(k_nDACCameraViewGame));
    if (pView) {
        pView->m_flZoomStart = pView->GetZoom();
        pView->m_flZoom = fpmin(fpmax(pView->m_flZoom + nDelta * k_flZoomPerScroll, 0.0f), 1.0f);
        pView->m_ZoomTimer.Reset();
        m_TrackingTimer.Invalidate();
    }
}
