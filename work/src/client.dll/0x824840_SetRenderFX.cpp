// src: RTTI - CClientAlphaProperty, IClientAlphaProperty::SetRenderFX slot 2
#include "source2/client_precipitation.h"
#include <float.h>

// src: schema - RenderFx_t in client.dll
enum RenderFx_t : uint8_t {
    kRenderFxFadeSlow = 5,
    kRenderFxFadeFast = 6,
    kRenderFxSolidSlow = 7,
    kRenderFxSolidFast = 8,
    kRenderFxFadeOut = 15,
    kRenderFxFadeIn = 16,
};

void CClientAlphaPropertyConcrete::SetRenderFX(uint8_t nRenderFX, uint8_t nRenderMode,
                                               float flStartTime, float flDuration) {
    constexpr float slowDurationSeconds = 4.0f;
    constexpr float fastDurationSeconds = 1.0f;
    const bool useCurrentTime = flStartTime == FLT_MAX;
    const uint8_t previousFX = m_nRenderFX;
    switch (nRenderFX) {
    case kRenderFxFadeOut:
    case kRenderFxFadeIn:
        if (useCurrentTime)
            flStartTime = ReadClientCurTime();
        break;
    case kRenderFxFadeSlow:
    case kRenderFxSolidSlow:
        if (useCurrentTime)
            flStartTime = ReadClientCurTime();
        flDuration = slowDurationSeconds;
        break;
    case kRenderFxFadeFast:
    case kRenderFxSolidFast:
        if (useCurrentTime)
            flStartTime = ReadClientCurTime();
        flDuration = fastDurationSeconds;
        break;
    }

    m_nRenderMode = nRenderMode;
    m_nRenderFX = nRenderFX;
    if (previousFX != nRenderFX || !useCurrentTime) {
        m_flRenderFXStartTime = flStartTime;
        m_flRenderFXDuration = flDuration;
    }
}
