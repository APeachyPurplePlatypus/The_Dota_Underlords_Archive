// src: client.dll:0x7615b0, called at 0x75788b (the function there renders the view's post processing). guess: all names, except the
//      render device and Vector4D.
#include <math.h>
#include <stdint.h>

#include "source2/interfaces/irenderdevice.h"

// src: public Source SDK mathlib/vector4d.h
class Vector4D {
public:
    Vector4D() {}
    Vector4D(float ix, float iy, float iz, float iw) : x(ix), y(iy), z(iz), w(iw) {}
    bool operator==(const Vector4D& other) const; // src: client.dll:0x79e600
    Vector4D& operator=(const Vector4D& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }

    float x, y, z, w;
};

struct PolarSampleParams_t {
    Vector4D m_vWeights;    // +0x00
    float m_flInnerRadius;  // +0x10
    float m_flOuterRadius;  // +0x14
    float m_flAngleStep;    // +0x18
    int32_t m_nWidth;       // +0x1c
    int32_t m_nHeight;      // +0x20
};

static const int k_nMaxPolarSamples = 256;

struct PolarSample_t {
    float m_flOffsetX;     // +0x00
    float m_flOffsetY;     // +0x04
    float m_flInnerRadius; // +0x08
    float m_flOuterRadius; // +0x0c
};

// What the shader gets.
struct PolarSampleConstants_t {
    float m_flTexelWidth;                         // +0x00
    float m_flTexelHeight;                        // +0x04
    float m_flUnused08;                            // +0x08
    float m_flUnused0c;                            // +0x0c
    float m_flAngleStep;                          // +0x10
    float m_flOuterRadius;                        // +0x14
    float m_flInnerRadius;                        // +0x18
    float m_flUnused1c;                           // +0x1c not written
    Vector4D m_vWeights;                          // +0x20
    PolarSample_t m_Samples[k_nMaxPolarSamples];  // +0x30
    int32_t m_nSamples;                           // +0x1030
};
static_assert(sizeof(PolarSampleConstants_t) == 0x1034, "PolarSampleConstants_t size");

// client.dll:0x7615b0 (796 B)
void UpdatePolarSampleConstants(ConstantBufferHandle_t** phConstants, const PolarSampleParams_t& params) {
    static float s_flOuterRadius; // src: client.dll:0x118da90
    static float s_flInnerRadius; // src: client.dll:0x118da94
    static float s_flAngleStep;   // src: client.dll:0x118da98
    static Vector4D s_vWeights(0.0f, 0.0f, 0.0f, 0.0f); // src: client.dll:0x119b4a8

    if (*phConstants && s_flInnerRadius == params.m_flInnerRadius && s_flOuterRadius == params.m_flOuterRadius &&
        s_flAngleStep == params.m_flAngleStep && s_vWeights == params.m_vWeights) {
        return;
    }
    s_flInnerRadius = params.m_flInnerRadius;
    s_flOuterRadius = params.m_flOuterRadius;
    s_flAngleStep = params.m_flAngleStep;
    s_vWeights = params.m_vWeights;

    if (*phConstants) {
        g_pRenderDevice->DestroyConstantBuffer(*phConstants);
        *phConstants = nullptr;
    }

    const float flTexelWidth = 1.0f / params.m_nWidth;
    const float flTexelHeight = 1.0f / params.m_nHeight;

    PolarSampleConstants_t constants;
    constants.m_flTexelWidth = flTexelWidth;
    constants.m_flTexelHeight = flTexelHeight;
    constants.m_flUnused08 = 0.0f;
    constants.m_flUnused0c = 0.0f;
    constants.m_flAngleStep = params.m_flAngleStep;
    constants.m_flOuterRadius = params.m_flOuterRadius;
    constants.m_flInnerRadius = params.m_flInnerRadius;
    constants.m_vWeights = params.m_vWeights;

    int nSamples = 0;
    float flAngle = 0.0f;
    for (float flRadius = params.m_flInnerRadius; flRadius < params.m_flOuterRadius; flRadius += params.m_flInnerRadius / flRadius) {
        if (nSamples >= k_nMaxPolarSamples) {
            return;
        }
        const float flSin = sinf(flAngle);
        const float flCos = cosf(flAngle);
        constants.m_Samples[nSamples].m_flOffsetX = flCos * flTexelWidth * flRadius;
        constants.m_Samples[nSamples].m_flOffsetY = flSin * flTexelHeight * flRadius;
        constants.m_Samples[nSamples].m_flInnerRadius = flRadius - 0.5f;
        constants.m_Samples[nSamples].m_flOuterRadius = flRadius + 0.5f;
        flAngle += params.m_flAngleStep;
        ++nSamples;
    }
    constants.m_nSamples = nSamples;
    *phConstants = g_pRenderDevice->CreateConstantBuffer(0, sizeof(constants), &constants, nullptr);
}
