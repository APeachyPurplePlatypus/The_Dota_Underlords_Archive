// src: guess - Normalize matrix3x4_t and convert to CTransform (client.dll:0xc24f50, server.dll:0xc00140)
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/mathlib_types.h"

struct TransformAligned {
    __m128 pos;
    __m128 q;
};

extern Vector MatrixNormalize(const matrix3x4_t& in, matrix3x4_t& out);
extern void MatrixQuaternion(const matrix3x4_t& mat, Quaternion& q);

static void ConvertNormalized(const matrix3x4_t& norm, TransformAligned& out) {
    Quaternion q;
    MatrixQuaternion(norm, q);
    out.q = _mm_setr_ps(q.x, q.y, q.z, q.w);
    out.pos = _mm_set_ps(0.0f, norm[2][3], norm[1][3], norm[0][3]);
}

// src: guess - Normalize matrix3x4_t and return TransformAligned with translation and quaternion orientation
TransformAligned MatrixToCTransform(const matrix3x4_t& in) {
    matrix3x4_t norm;
    {
        MatrixNormalize(in, norm);
    }
    TransformAligned out;
    ConvertNormalized(norm, out);
    return out;
}
