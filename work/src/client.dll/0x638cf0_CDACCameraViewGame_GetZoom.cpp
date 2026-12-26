// src: RTTI .?AVCDACCameraViewGame@@; called by the view's own update (client.dll:0x639c20) and by the camera manager (0x63c2a0)
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_dac_camera_manager.h"

// src: public Source SDK mathlib.h
inline float Lerp(float flPercent, float A, float B) { return A + (B - A) * flPercent; }

// guess: name. The part of the timer that is left, 0..1.
static inline float GetRemainingFraction(const CountdownTimer& timer) {
    if (timer.HasStarted()) {
        const float flFraction = timer.GetRemainingTime() / timer.m_duration;
        if (flFraction < 0.0f)
            return 0.0f;
        if (flFraction > 1.0f)
            return 1.0f;
        return flFraction;
    }
    return 0.0f;
}

// client.dll:0x638cf0
float CDACCameraViewGame::GetZoom() const {
    const float flRemaining = GetRemainingFraction(m_ZoomTimer);
    const float flZoom = Lerp(flRemaining * flRemaining, m_flZoom, m_flZoomStart);
    if (flZoom > 1.0f)
        return 1.0f;
    if (flZoom < 0.0f)
        return 0.0f;
    return flZoom;
}
