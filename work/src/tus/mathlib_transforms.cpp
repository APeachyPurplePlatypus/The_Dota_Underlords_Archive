// Source 2 mathlib basis construction and SIMD frustum initialization TU.
// src: str "C:\buildworker\dac_rel_win64\build\src\mathlib\mathlib.cpp"
// Verified against server.dll (0xb88540, 0xb8f510, 0xb8f620) and client.dll (0xad5360, 0xadd610, 0xadd720)
// on canonical mathlib recipe 14.29.30037 --profile valve /fp:fast.

#include <math.h>
#include <string.h>
#include "source2/mathlib_types.h"

// src: server.dll:0xb88540, client.dll:0xad5360 (31 B)
Frustum_t::Frustum_t() {
    memset(this, 0, sizeof(Frustum_t));
}

// src: server.dll:0xb8f510, client.dll:0xadd610 (263 B)
void VectorVectors(const Vector& forward, Vector& right, Vector& up) {
    if (fabsf(forward.x) < 0.001 && fabsf(forward.y) < 0.001) {
        right.x = 0.0f;
        right.y = -1.0f;
        right.z = 0.0f;
        up.x = -forward.z;
        up.y = 0.0f;
        up.z = 0.0f;
    } else {
        right.x = forward.y;
        right.y = -forward.x;
        right.z = 0.0f;
        VectorNormalize(right);
        up.x = right.y * forward.z - right.z * forward.y;
        up.y = right.z * forward.x - right.x * forward.z;
        up.z = right.x * forward.y - right.y * forward.x;
        VectorNormalize(up);
    }
}

// src: server.dll:0xb8f620, client.dll:0xadd720 (261 B)
void VectorVectorsLeft(const Vector& forward, Vector& left, Vector& up) {
    if (fabsf(forward.x) < 0.001 && fabsf(forward.y) < 0.001) {
        left.x = 0.0f;
        left.y = 1.0f;
        left.z = 0.0f;
        up.x = -forward.z;
        up.y = 0.0f;
        up.z = 0.0f;
    } else {
        left.x = -forward.y;
        left.y = forward.x;
        left.z = 0.0f;
        VectorNormalize(left);
        up.x = forward.y * left.z - forward.z * left.y;
        up.y = forward.z * left.x - forward.x * left.z;
        up.z = forward.x * left.y - forward.y * left.x;
        VectorNormalize(up);
    }
}
