// src: RTTI .?AVCDACCameraManager@@ (called by its slot 2, client.dll:0x63b432)
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_dac_camera_manager.h"
#include "source2/client_simple_camera.h"
#include <math.h>

// src: public Source SDK mathlib.h
template <class T>
inline T clamp(T const& val, T const& minVal, T const& maxVal) {
    if (val < minVal)
        return minVal;
    else if (val > maxVal)
        return maxVal;
    else
        return val;
}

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

// guess: name. The part of the timer that has passed, 0..1; a timer that was not started counts as finished.
static inline float GetElapsedFraction(const CountdownTimer& timer) {
    if (timer.HasStarted()) {
        const float flFraction = (timer.Now() - timer.m_timestamp + timer.m_duration) / timer.m_duration;
        if (flFraction < 0.0f)
            return 0.0f;
        if (flFraction > 1.0f)
            return 1.0f;
        return flFraction;
    }
    return 1.0f;
}

// client.dll:0x63b8f0
void CDACCameraManager::UpdateView() {
    CSimpleCamera* pCamera = static_cast<CSimpleCamera*>(GetActiveCamera());
    if (CDACCameraView* pView = GetView(m_nCurrentView))
        pView->ApplyToCamera(pCamera);

    if (!m_ViewTimer.IsElapsed()) {
        const float flFraction = clamp(1.0f - GetRemainingFraction(m_ViewTimer), 0.0f, 1.0f);
        const float flSquared = flFraction * flFraction;
        DACCameraParams params;
        params.SetFromCamera(pCamera);
        BlendDACCameraParams(m_Blender.m_Params, params, 3.0f * flSquared - 2.0f * flSquared * flFraction, &params);
        ApplyDACCameraParams(pCamera, params);
    }
    if (m_TrackingTimer.HasStarted()) {
        DACCameraParams params;
        params.SetFromCamera(pCamera);
        float flFraction = clamp(GetElapsedFraction(m_TrackingTimer), 0.0f, 1.0f);
        switch (m_eTrackingEase) {
        case 1:
            flFraction = flFraction * flFraction;
            break;
        case 2:
            flFraction = sqrtf(flFraction);
            break;
        case 3:
            flFraction = flFraction * flFraction * (3.0f - 2.0f * flFraction);
            break;
        }
        DACCameraParams blended;
        BlendDACCameraParams(params, m_TrackingParams, flFraction, &blended);
        ApplyDACCameraParams(pCamera, blended);
    }
}
