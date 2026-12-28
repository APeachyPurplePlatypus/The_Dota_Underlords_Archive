#pragma once
// src: public SDK mathlib/transform.h (CTransform, g_TransformIdentity) and mathlib/vector.h names; used by
//      server.dll:0xafffd0..0xb01aad (clabelleddebughelper.cpp)

#include <xmmintrin.h>

#include "vector.h"

struct matrix3x4_t;

struct alignas(16) VectorAligned { // guess: the SDK class is a Vector with a padding float
    __m128 m_Value;

    float GetX() const { return _mm_cvtss_f32(m_Value); }
    float GetY() const { return _mm_cvtss_f32(_mm_shuffle_ps(m_Value, m_Value, _MM_SHUFFLE(1, 1, 1, 1))); }
    float GetZ() const { return _mm_cvtss_f32(_mm_shuffle_ps(m_Value, m_Value, _MM_SHUFFLE(2, 2, 2, 2))); }
};

struct alignas(16) QuaternionAligned {
    QuaternionAligned() {}
    QuaternionAligned(float x, float y, float z, float w) : m_Value(_mm_setr_ps(x, y, z, w)) {}

    __m128 m_Value;

    float GetX() const { return _mm_cvtss_f32(m_Value); }
    float GetY() const { return _mm_cvtss_f32(_mm_shuffle_ps(m_Value, m_Value, _MM_SHUFFLE(1, 1, 1, 1))); }
    float GetZ() const { return _mm_cvtss_f32(_mm_shuffle_ps(m_Value, m_Value, _MM_SHUFFLE(2, 2, 2, 2))); }
    float GetW() const { return _mm_cvtss_f32(_mm_shuffle_ps(m_Value, m_Value, _MM_SHUFFLE(3, 3, 3, 3))); }
    matrix3x4_t ToMatrix(const VectorAligned& vPos) const; // src: client.dll:0xae04a0
};

struct CTransform {
    VectorAligned m_vPosition;       // +0x00
    QuaternionAligned m_orientation; // +0x10
};
static_assert(sizeof(CTransform) == 0x20, "CTransform size");

extern const CTransform g_TransformIdentity; // src: server.dll:0x12557c0
