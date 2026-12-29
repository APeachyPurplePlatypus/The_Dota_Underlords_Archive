// src: RTTI (.?AVC_BaseViewModel@@, vtable client.dll:0xe65c38 slot 263);
//      public Source SDK game/shared/baseviewmodel_shared.cpp CBaseViewModel::CalcViewModelLag
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_entities.h"
#include "source2/mathlib/vector_inlines.h"

void AngleVectors(const QAngle& angles, Vector* forward, Vector* right, Vector* up); // src: client.dll:0xad5b70

// client.dll:0x7b8190 (617 B, 5 chunks)
void C_BaseViewModel::CalcViewModelLag(Vector& origin, QAngle& angles, QAngle& original_angles) {
    // Calculate our drift
    Vector forward;
    AngleVectors(angles, &forward, nullptr, nullptr);

    if (g_pClientGlobalVars->m_flFrameTime != 0.0f) {
        Vector vDifference;
        VectorSubtract(forward, m_vecLastFacing, vDifference);

        float flSpeed = 5.0f;

        // If we start to lag too far behind, we'll increase the "catch up" speed.
        float flDiff = vDifference.Length();
        if (flDiff > 1.5f) {
            float flScale = flDiff / 1.5f;
            flSpeed *= flScale;
        }

        // FIXME: Needs to be predictable?
        VectorMA(m_vecLastFacing, flSpeed * g_pClientGlobalVars->m_flFrameTime, vDifference, m_vecLastFacing);
        // Make sure it doesn't grow out of control!!!
        VectorNormalize(m_vecLastFacing);
        VectorMA(origin, -5.0f, vDifference, origin);
    }

    Vector right, up;
    AngleVectors(original_angles, &forward, &right, &up);

    float pitch = original_angles[0];
    if (pitch > 180.0f)
        pitch -= 360.0f;
    else if (pitch < -180.0f)
        pitch += 360.0f;

    // Add a little bit of pitch lag
    origin += forward * (-pitch * 0.035f);
    origin += right * (-pitch * 0.03f);
    origin += up * (-pitch * 0.02f);
}
