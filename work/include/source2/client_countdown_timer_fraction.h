#pragma once
// How far a countdown timer has come. Expanded in client.dll:0x63b8f0, 0xa5720 and 0xa3c00
#include "source2/client_countdown_timer.h"

// guess: name. 0..1; a timer that was not started counts as finished.
inline float GetElapsedFraction(const CountdownTimer& timer) {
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

// guess: name. Slow start and slow end; expanded in client.dll:0xa5720 and 0xa3c00
inline float SmoothStep(float x) { return x * x * (3.0f - 2.0f * x); }
