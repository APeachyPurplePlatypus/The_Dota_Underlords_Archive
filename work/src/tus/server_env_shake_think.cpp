// src: public Source SDK game/server/envshake.cpp CEnvShake::Think
#include <math.h>
#include "source2/server_env_shake.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/vstdlib_random.h"

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// server.dll:0x833200 (749 B)
// Link-time build: the object build reads gpGlobals again after sinf and after the stores to m_maxForce; the shipped code keeps it.
void CEnvShake::Think() {
    if (CurTime() > m_nextShake) {
        // Higher frequency means we recalc the extents more often and perturb the display again
        m_nextShake = CurTime() + (1.0f / Frequency());

        // Compute random shake extents (the shake will settle down from this)
        for (int i = 0; i < 2; i++)
            m_maxForce[i] = random->RandomFloat(-1, 1);
        // make the force it point mostly up
        m_maxForce.z = 4;
        VectorNormalize(m_maxForce);
        m_maxForce *= m_currentAmp * 400; // amplitude is the acceleration of a 100kg object
    }

    float fraction = (m_stopTime - CurTime()) / Duration();

    if (fraction < 0) {
        m_pShakeController->ClearObjects();
        return;
    }

    float freq = 0;
    if (fraction)
        freq = (Frequency() / fraction);

    // square fraction to approach zero more quickly
    fraction *= fraction;

    // Sine wave that slowly settles to zero
    fraction = fraction * sinf(CurTime() * freq);

    // Add to view origin
    m_shakeCallback.m_force = m_maxForce * fraction;

    // Drop amplitude a bit, less for higher frequency shakes
    m_currentAmp -= m_currentAmp * (gpGlobals->m_flFrameTime / (Duration() * Frequency()));
    SetNextThink(CurTime(), nullptr);
}
