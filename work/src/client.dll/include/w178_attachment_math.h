#pragma once
// src: str "C:\buildworker\dac_rel_win64\build\src\mathlib\mathlib.cpp" (mathlib), public/mathlib/mathlib.h
// matrix3x4_t and the inline MatrixAngles(matrix, angles, position) overload used by
// C_BaseEntity attachment queries. The matrix body is ODR-identical with
// work/include/source2/mathlib_types.h, which cannot be included next to client_entities.h
// (both define Vector / QAngle).
#include "../../../include/source2/client_entities.h"

// src: RTTI matrix3x4_t (public/mathlib/mathlib.h, 3x4 row-major float matrix)
struct matrix3x4_t {
    float m_flMatVal[3][4];
    float* operator[](int i) { return m_flMatVal[i]; }
    const float* operator[](int i) const { return m_flMatVal[i]; }
};
static_assert(sizeof(matrix3x4_t) == 0x30, "matrix3x4_t size");

// src: client.dll:0xad9950 (mathlib MatrixAngles(const matrix3x4_t&, QAngle&))
void MatrixAngles(const matrix3x4_t& matrix, QAngle& angles);

// public/mathlib/mathlib.h inline helpers
inline void MatrixGetColumn(const matrix3x4_t& in, int column, Vector& out)
{
    out.x = in[0][column];
    out.y = in[1][column];
    out.z = in[2][column];
}

inline void MatrixPosition(const matrix3x4_t& matrix, Vector& position)
{
    MatrixGetColumn(matrix, 3, position);
}

inline void MatrixAngles(const matrix3x4_t& matrix, QAngle& angles, Vector& position)
{
    MatrixAngles(matrix, angles);
    MatrixPosition(matrix, position);
}
