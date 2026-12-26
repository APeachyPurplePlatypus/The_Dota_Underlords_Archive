// src: caller server.dll:0xa55cf0 (nav area search by box): the box of the search, the sweep and the corner points of the area
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "../../include/source2/mathlib/vector.h"
#include "../../include/source2/interfaces/ivphysics2.h"

extern const matrix3x4_t g_matIdentity; // src: server.dll:0x1134bb0 guess: name

// guess: name. True when the box, grown by one unit on each side, touches the convex polygon.
// server.dll:0xbb7910
bool NavBoxTouchesPolygon(const Vector& vecMins, const Vector& vecMaxs, const Vector& vecSweep, const Vector* pCorners, int nCorners) {
    Vector vecBoxMins(vecMins.x - 1.0f, vecMins.y - 1.0f, vecMins.z - 1.0f);
    Vector vecBoxMaxs(vecMaxs.x + 1.0f, vecMaxs.y + 1.0f, vecMaxs.z + 1.0f);

    Vector vecPoints[8] = {
        Vector(vecBoxMins.x, vecBoxMins.y, vecBoxMins.z), Vector(vecBoxMaxs.x, vecBoxMins.y, vecBoxMins.z),
        Vector(vecBoxMins.x, vecBoxMaxs.y, vecBoxMins.z), Vector(vecBoxMaxs.x, vecBoxMaxs.y, vecBoxMins.z),
        Vector(vecBoxMins.x, vecBoxMins.y, vecBoxMaxs.z), Vector(vecBoxMaxs.x, vecBoxMins.y, vecBoxMaxs.z),
        Vector(vecBoxMins.x, vecBoxMaxs.y, vecBoxMaxs.z), Vector(vecBoxMaxs.x, vecBoxMaxs.y, vecBoxMaxs.z),
    };

    return !(g_pPhysics2->CastConvexPoints(&vecSweep, vecPoints, 8, &g_matIdentity, pCorners, nCorners) > 0.0f);
}
