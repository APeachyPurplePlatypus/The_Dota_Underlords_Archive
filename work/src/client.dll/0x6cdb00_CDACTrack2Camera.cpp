// src: RTTI (.?AVCDACTrack2Camera@@ in client.dll:0x6cdbc0)
// Reconstructed CDACTrack2Camera::Think.

#include "../../include/source2/client_dac_track2_camera.h"

void CDACTrack2Camera::Think() {
    float flNow = GetCurrentTime();
    float flPrev = m_flPrevTime;
    float flDelta = 0.0f;
    if (flPrev >= 0.0f) {
        flDelta = flNow - flPrev;
    }
    m_flDeltaTime = flDelta;
    m_flPrevTime = flNow;
    if (m_pTrackTargetA && m_pTrackTargetB) {
        UpdateTrackInternal();
    }
}
