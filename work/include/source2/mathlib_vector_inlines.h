#pragma once
// src: public/mathlib/vector.h, public/mathlib/mathlib.h, public/tier0/basetypes.h (Source SDK 2013): the inline
//      vector helpers mathlib/mathlib_base.cpp uses (bodies unchanged; debug validity checks compile to nothing).

#include <math.h>
#include "mathlib_types.h"
#include "mathlib/vector_inlines.h" // VectorAdd / VectorSubtract / VectorMultiply / VectorScale / VectorLerp and the rest of the Vector helpers

template <class T>
inline void V_swap(T& x, T& y) {
    T temp = x;
    x = y;
    y = temp;
}

inline float FloatMakePositive(vec_t f) { return fabsf(f); }

inline vec_t DotProduct(const vec_t* v1, const vec_t* v2) { return v1[0] * v2[0] + v1[1] * v2[1] + v1[2] * v2[2]; }

void VectorIRotate(const float* in1, const matrix3x4_t& in2, float* out); // mathlib/mathlib_base.cpp

inline void VectorIRotate(const Vector& in1, const matrix3x4_t& in2, Vector& out) { VectorIRotate(&in1.x, in2, &out.x); }

void VectorRotate(const float* in1, const matrix3x4_t& in2, float* out); // mathlib/mathlib_base.cpp

inline void VectorRotate(const Vector& in1, const matrix3x4_t& in2, Vector& out) { VectorRotate(&in1.x, in2, &out.x); }

inline void MatrixSetColumn(const Vector& in, int column, matrix3x4_t& out) {
    out[0][column] = in.x;
    out[1][column] = in.y;
    out[2][column] = in.z;
}
