#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/client_deferred_light_object.h"

static void BuildWorldToLight(const DeferredLightParams_t& params, const Vector& origin, VMatrix& worldToLight) {
    VMatrix basis;
    const Vector right(-params.m_vecLeft.x, -params.m_vecLeft.y, -params.m_vecLeft.z);
    basis[0][0] = right.x;
    basis[1][0] = right.y;
    basis[2][0] = right.z;

    const Vector up(params.m_vecUp.x, params.m_vecUp.y, params.m_vecUp.z);
    basis[0][1] = up.x;
    basis[1][1] = up.y;
    basis[2][1] = up.z;

    const Vector forward(params.m_vecForward.x, params.m_vecForward.y, params.m_vecForward.z);
    basis[0][2] = forward.x;
    basis[1][2] = forward.y;
    basis[2][2] = forward.z;

    // Only the rotation block participates in the inverse translation.
    VMatrix view;
    view = basis.Transpose();
    Vector translation;
    Vector3DMultiply(view, origin, translation);
    translation *= -1.0f;
    view[0][3] = translation.x;
    view[1][3] = translation.y;
    view[2][3] = translation.z;
    view[3][0] = view[3][1] = view[3][2] = 0.0f;
    view[3][3] = 1.0f;

    constexpr float nearPlane = 4.0f;
    VMatrix projection, combined;
    MatrixBuildPerspective(projection, params.m_flSpotFoV, params.m_flSpotFoV, nearPlane, params.m_flRadius);
    MatrixMultiply(projection, view, combined);
    worldToLight = combined;
}

// src: RTTI CDeferredLightObject, client.dll:0x5c4b90
// src: guess - fill the shader constants used by UpdateConstants.
void CDeferredLightObject::FillConstants(const DeferredLightParams_t* pParams, DeferredLightConstants_t* pConstants) {
    constexpr float radiansPerDegree = 3.14159265358979323846f / 180.0f;
    pConstants->m_vecOrigin = m_Light.m_vecOrigin;
    pConstants->m_flRadius = pParams->m_flRadius;
    memcpy(pConstants->m_flColor, m_Light.m_flColor, sizeof(m_Light.m_flColor));
    pConstants->m_nUnk20 = pParams->m_nUnk08;
    pConstants->m_flSpotRadius = pParams->m_flRadius * V_sinf(pParams->m_flSpotFoV * 0.5f * radiansPerDegree);
    pConstants->m_flOneMinusStartFalloff = 1.0f - pParams->m_flStartFalloff;
    pConstants->m_flOneMinusDistanceFalloff = 1.0f - pParams->m_flDistanceFalloff;
    pConstants->m_vecForward = Vector(pParams->m_vecForward.x, pParams->m_vecForward.y, pParams->m_vecForward.z);
    pConstants->m_flCosRotation = V_cosf(pParams->m_flRotation);
    pConstants->m_flSinRotation = V_sinf(pParams->m_flRotation);
    pConstants->m_nUnk44[0] = pParams->m_nUnk3C[0];
    pConstants->m_nUnk44[1] = pParams->m_nUnk3C[1];
    pConstants->m_nUnk44[2] = pParams->m_nUnk3C[2];

    constexpr int texturedSpot = DEFERRED_LIGHT_COMBO_SPOT | DEFERRED_LIGHT_COMBO_TEXTURE;
    if ((m_nShaderCombo & texturedSpot) == texturedSpot)
        BuildWorldToLight(*pParams, m_Light.m_vecOrigin, pConstants->m_matWorldToLight);
}
