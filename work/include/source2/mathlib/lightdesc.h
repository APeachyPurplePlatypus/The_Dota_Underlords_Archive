#pragma once
// src: public/mathlib/lightdesc.h (public Source SDK): LightType_t, LightDesc_t with m_Color, m_Range .. m_Phi, m_ThetaDot, m_PhiDot and
//      RecalculateDerivedValues. The Source 2 struct is longer; its offsets come from client.dll:0x837cb0 (every field from a light state),
//      0x849cd0 and 0x269880 (constructor expanded) and 0xae6880 (derived values). guess: names marked so.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <float.h>
#include <xmmintrin.h>

#include "vector_inlines.h"

enum LightType_t {
    MATERIAL_LIGHT_DISABLE = 0,
    MATERIAL_LIGHT_POINT = 1,
    MATERIAL_LIGHT_DIRECTIONAL = 2,
    MATERIAL_LIGHT_SPOT = 3,       // client.dll:0x837d48, and the type whose cone 0xae6880 computes
    MATERIAL_LIGHT_ENV_PROBE = 5,  // guess: name; client.dll:0x269a54
};

struct LightDesc_t {
    LightType_t m_Type;             // +0x00
    Vector m_Color;                 // +0x04
    Vector m_BounceColor;           // +0x10 guess: name; the same colour as m_Color in client.dll:0x837cb0
    float m_Range;                  // +0x1c
    float m_Falloff;                // +0x20
    float m_Attenuation0;           // +0x24
    float m_Attenuation1;           // +0x28
    float m_Attenuation2;           // +0x2c
    float m_Theta;                  // +0x30
    float m_Phi;                    // +0x34
    int32_t m_nUnk38;               // +0x38 client.dll:0x837ecc
    int32_t m_nUnk3c;               // +0x3c
    int32_t m_nShadowWidth;         // +0x40 guess: name
    bool m_bCastShadows;            // +0x44 guess: name
    void* m_pShadowTexture;         // +0x48 guess: name
    int32_t m_nShadowCascades;      // +0x50 guess: name
    float m_flUnk54[8];             // +0x54 guess: type; cleared as one block // RULE-EXCEPTION: filler-member, eight numbers whose meaning is unknown
    bool m_bUnk74;                  // +0x74
    int32_t m_nUnk78;               // +0x78
    float m_flUnk7c;                // +0x7c
    float m_flUnk80;                // +0x80
    bool m_bRenderDiffuse;          // +0x84 guess: name
    bool m_bRenderSpecular;         // +0x85 guess: name
    bool m_bUnk86;                  // +0x86
    int32_t m_nUnk88;               // +0x88 client.dll:0x837ec0
    int32_t m_nUnk8c;               // +0x8c
    float m_flUnk90[4];             // +0x90 guess: type // RULE-EXCEPTION: filler-member, four numbers whose meaning is unknown
    int32_t m_nUnka0;               // +0xa0 cleared apart from the four numbers before it
    float m_flUnka4;                // +0xa4
    float m_flUnka8;                // +0xa8
    Vector m_Position;              // +0xac
    Vector m_Direction;             // +0xb8
    Vector m_Up;                    // +0xc4
    float m_ThetaDot;               // +0xd0
    float m_PhiDot;                 // +0xd4
    float m_TanPhi;                 // +0xd8 guess: name
    float m_OneOverThetaDotMinusPhiDot; // +0xdc
    float m_RangeSquared;           // +0xe0
    uint32_t m_Flags;               // +0xe4
    int32_t m_nCubemapIndex;        // +0xe8 guess: name; client.dll:0x2699e3
    Vector m_vecBoundsMins;         // +0xec client.dll:0x848544 hands both to ISceneSystem::SetObjectBounds
    Vector m_vecBoundsMaxs;         // +0xf8

    LightDesc_t();
    void InitSpot(const Vector& point, const Vector& color, const Vector& point_at, float inner_cone_boundary, float outer_cone_boundary);
    void SetupOldStyleAttenuation(float fQuadraticAttn, float fLinearAttn, float fConstantAttn); // src: client.dll:0xae7740
    void RecalculateDerivedValues(float flCutoff); // src: client.dll:0xae6880 guess: the parameter
};
static_assert(offsetof(LightDesc_t, m_Range) == 0x1c, "LightDesc_t::m_Range");
static_assert(offsetof(LightDesc_t, m_nShadowCascades) == 0x50, "LightDesc_t::m_nShadowCascades");
static_assert(offsetof(LightDesc_t, m_nUnk88) == 0x88, "LightDesc_t::m_nUnk88");
static_assert(offsetof(LightDesc_t, m_Position) == 0xac, "LightDesc_t::m_Position");
static_assert(offsetof(LightDesc_t, m_nCubemapIndex) == 0xe8, "LightDesc_t::m_nCubemapIndex");
static_assert(sizeof(LightDesc_t) == 0x108, "LightDesc_t size");

extern Vector vec3_invalid; // src: client.dll:0x104a860; public/mathlib/vector.h (three times FLT_MAX, as in .data)

// The order of the assignments is the order of the stores at client.dll:0x849cec..0x849dc0.
inline LightDesc_t::LightDesc_t() {
    m_Type = MATERIAL_LIGHT_DISABLE;
    m_Color = Vector(0, 0, 0);
    m_BounceColor = Vector(0, 0, 0);
    m_Range = 0;
    m_Falloff = 0;
    m_Attenuation0 = 0;
    m_Attenuation1 = 0;
    m_Attenuation2 = 0;
    m_Theta = 0;
    m_Phi = 0;
    m_nUnk38 = 0;
    m_nUnk3c = 0;
    m_nShadowWidth = 0;
    m_bCastShadows = true;
    m_pShadowTexture = nullptr;
    m_nShadowCascades = 1;
    memset(m_flUnk54, 0, sizeof(m_flUnk54));
    m_nUnk78 = -1;
    m_flUnk7c = 1.0f;
    m_flUnk80 = 0;
    m_bUnk74 = true;
    m_bRenderDiffuse = true;
    m_bRenderSpecular = true;
    m_bUnk86 = true;
    m_nUnk88 = 0;
    m_nUnk8c = 0;
    m_flUnk90[0] = 0;
    m_flUnk90[1] = 0;
    m_flUnk90[2] = 0;
    m_flUnk90[3] = 0;
    m_nUnka0 = 0;
    m_flUnka4 = 1.0f;
    m_flUnka8 = 1.0f;
    m_Position = Vector(0, 0, 0);
    m_Direction = Vector(0, 0, 0);
    m_ThetaDot = 0;
    m_PhiDot = 0;
    m_TanPhi = 0;
    m_OneOverThetaDotMinusPhiDot = 0;
    m_RangeSquared = 0;
    m_Flags = 0;
    m_Up = Vector(0, 0, 0);
    m_nCubemapIndex = 0;
    m_vecBoundsMins = vec3_invalid;
    m_vecBoundsMaxs = vec3_invalid;
}

// src: public/mathlib/math_pfns.h (FastRSqrt), public/mathlib/vector.h (VectorNormalizeFast)
inline float LightDescFastRSqrt(float a) {
    __m128 xx = _mm_load_ss(&a);
    __m128 xr = _mm_rsqrt_ss(xx);
    float rroot;
    _mm_store_ss(&rroot, xr);
    rroot = (0.5f * rroot) * (3.0f - (a * rroot) * rroot);
    return rroot;
}

// src: public/mathlib/lightdesc.h; expanded at client.dll:0x837d10..0x837e33
inline void LightDesc_t::InitSpot(const Vector& point, const Vector& color, const Vector& point_at, float inner_cone_boundary,
                                  float outer_cone_boundary) {
    m_Type = MATERIAL_LIGHT_SPOT;
    m_Color = color;
    m_BounceColor = color;
    m_Position = point;
    m_Direction = point_at;
    m_Direction -= point;
    m_Direction *= LightDescFastRSqrt(FLT_EPSILON + DotProduct(m_Direction, m_Direction));
    m_Falloff = 5.0f; // linear angle falloff
    m_Theta = inner_cone_boundary;
    m_Phi = outer_cone_boundary;
    m_Range = 0;
    m_Attenuation0 = 1.0f;
    m_Attenuation1 = 0;
    m_Attenuation2 = 0;
    RecalculateDerivedValues(0.001f);
}
