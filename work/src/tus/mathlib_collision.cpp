// src: Source 2 mathlib/collisionutils.cpp — IntersectRayWithBox (server.dll:0xb95150, client.dll:0xae42d0, 309 B, 2x exact-refs)
// Canonical recipe: area=mathlib (`14.29.30037`, `--profile valve`, `/fp:fast`).

#include "source2/mathlib_collision.h"

bool IntersectRayWithBox(
    const Vector& vecRayStart,
    const Vector& vecRayDelta,
    const Vector& boxMins,
    const Vector& boxMaxs,
    float flTolerance,
    BoxTraceInfo_t* pTrace)
{
    pTrace->t1 = -1.0f;
    pTrace->t2 = 1.0f;
    int hitside = -1;
    pTrace->startsolid = true;

    const float* pStart = &vecRayStart.x;
    const float* pDelta = &vecRayDelta.x;
    const float* pMins = &boxMins.x;
    const float* pMaxs = &boxMaxs.x;

    int i = 0;
    do {
        float d1, d2;
        if (i >= 3) {
            d1 = pStart[i - 3] - pMaxs[i - 3];
            d2 = d1 + pDelta[i - 3];
        } else {
            d1 = pMins[i] - pStart[i];
            d2 = d1 - pDelta[i];
        }

        if (d1 > 0.0f && d2 > 0.0f) {
            pTrace->startsolid = false;
            return false;
        }
        if (d1 <= 0.0f && d2 <= 0.0f) {
            continue;
        }
        if (d1 > 0.0f) {
            pTrace->startsolid = false;
        }

        float flInv = 1.0f / (d1 - d2);
        if (d1 > d2) {
            float f = d1 - flTolerance;
            if (f < 0.0f) {
                f = 0.0f;
            }
            f *= flInv;
            if (f > pTrace->t1) {
                pTrace->t1 = f;
                hitside = i;
            }
        } else {
            float f = (d1 + flTolerance) * flInv;
            if (f < pTrace->t2) {
                pTrace->t2 = f;
                if (hitside < 0) {
                    hitside = i;
                }
            }
        }
    } while (++i < 6);

    pTrace->hitside = hitside;
    return pTrace->startsolid || (pTrace->t1 < pTrace->t2 && pTrace->t1 >= 0.0f);
}
