// src: guess - conversion of a matrix into a transform (client.dll:0xadf710, 0xadf760; server.dll:0xb8f8a0, 0xb8f8f0). guess: names
// Canonical mathlib recipe: --profile valve --toolset 14.29.30148 -- /fp:fast /Iwork/include
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/mathlib_types.h"

struct TransformAligned {
    __m128 pos;
    __m128 q;
};

extern Vector MatrixDecomposeScale(const matrix3x4_t& in, matrix3x4_t& outRot);
extern void MatrixQuaternion(const matrix3x4_t& mat, Quaternion& q);

// client.dll:0xadf710, server.dll:0xb8f8a0 (70 B)
void MatrixToTransformNoScale(const matrix3x4_t& in, TransformAligned& out) {
    Quaternion q;
    MatrixQuaternion(in, q);
    out.q = _mm_setr_ps(q.x, q.y, q.z, q.w);
    out.pos = _mm_set_ps(0.0f, in[2][3], in[1][3], in[0][3]);
}

// client.dll:0xadf760, server.dll:0xb8f8f0 (112 B): the scale is taken out of the matrix first
void MatrixToTransform(const matrix3x4_t& in, TransformAligned& out, Vector& outScale) {
    matrix3x4_t rot;
    outScale = MatrixDecomposeScale(in, rot);
    MatrixToTransformNoScale(rot, out);
}
