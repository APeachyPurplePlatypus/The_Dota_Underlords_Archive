// src: RTTI CDCGGameMovement (client.dll vtable 0xe57da8 slot 53 -> 0x85d270) = CGameMovement::ClipVelocity (the
// macOS CGameMovement vtable holds it); 2026-11-29 (cl1): moved onto the shared class header. Body is the
// Source SDK CGameMovement::ClipVelocity (gamemovement.cpp) with this build's adjust clamp.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.
#include "../../include/source2/client_gamemovement.h"

int CGameMovement::ClipVelocity(Vector& in, Vector& normal, Vector& out, float overbounce)
{
    float angle = normal[2];

    int blocked = 0x00;     // Assume unblocked.
    if (angle > 0)          // A plane with a positive z component is a floor.
        blocked |= 0x01;
    if (!angle)             // A plane with no z is a wall/step.
        blocked |= 0x02;

    // Determine how far along the plane to slide based on the incoming direction.
    float backoff = DotProduct(in, normal) * overbounce;
    for (int i = 0; i < 3; i++) {
        float change = normal[i] * backoff;
        out[i] = in[i] - change;
    }

    // Iterate once to make sure we aren't still moving through the plane.
    float adjust = DotProduct(out, normal);
    if (adjust < 1.0f) {
        adjust = MIN(adjust, -1.0f);
        out -= (normal * adjust);
    }

    return blocked;
}
