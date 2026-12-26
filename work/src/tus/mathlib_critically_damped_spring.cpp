// src: server.dll:0xb8af80, client.dll:0xad82c0 (mathlib, between the splines and Gain); called at server.dll:0x6fe43d
extern "C" __declspec(dllimport) float V_expf(float x);

// guess: name. Moves the value towards the target with a critically damped spring (closed solution of one step).
void CriticallyDampedSpring(const float& flTarget, float& flValue, float& flVelocity, float flDeltaTime, float flSpring) {
    float flOffset = flValue - flTarget;
    if (flDeltaTime != 0.0f) {
        flDeltaTime = flDeltaTime > 0.0f ? flDeltaTime : 0.0f;
        if (flSpring >= 0.0001f) {
            float flDecay = V_expf(-(flDeltaTime * flSpring));
            float flSlope = flOffset * flSpring + flVelocity;
            flOffset = (flSlope * flDeltaTime + flOffset) * flDecay;
            flVelocity = flSlope * flDecay - flOffset * flSpring;
        }
    }
    flValue = flTarget + flOffset;
}
