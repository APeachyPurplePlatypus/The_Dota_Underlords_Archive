// src: CGameMovement::CheckParameters call at client.dll:0x8580e4, server.dll twin 0x851e80.
#include <math.h>
#include "source2/client_gamemovement.h"

float CGameMovement::ComputeConstraintSpeedFactor()
{
    if (!mv || mv->m_flConstraintRadius == 0.0f)
        return 1.0f;

    const float distanceSqr = mv->GetAbsOrigin().DistToSqr(mv->m_vecConstraintCenter);
    const float innerRadius = mv->m_flConstraintRadius - mv->m_flConstraintWidth;
    if (distanceSqr <= innerRadius * innerRadius)
        return 1.0f;
    if (distanceSqr >= mv->m_flConstraintRadius * mv->m_flConstraintRadius && !mv->m_bConstraintPastRadius)
        return 1.0f;

    Vector forward, right, up;
    AngleVectors(mv->m_vecViewAngles, &forward, &right, &up);
    Vector wishDir = right * mv->m_flSideMove + forward * mv->m_flForwardMove + up * mv->m_flUpMove;
    if (wishDir.LengthSqr() == 0.0f)
        return 1.0f;

    Vector outward = mv->GetAbsOrigin() - mv->m_vecConstraintCenter;
    VectorNormalize(outward);
    VectorNormalize(wishDir);
    if (DotProduct(outward, wishDir) < 0.0f)
        return 1.0f;

    const float width = mv->m_flConstraintWidth;
    const float fraction = (sqrtf(distanceSqr) - (mv->m_flConstraintRadius - width)) / width;
    float factor = 1.0f + fraction * (mv->m_flConstraintSpeedFactor - 1.0f);
    constexpr float stopThreshold = 0.15f;
    if (factor < stopThreshold && mv->m_bConstraintPastRadius)
        factor = 0.0f;
    return factor;
}
