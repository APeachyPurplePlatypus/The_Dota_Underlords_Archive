// src: guess - IVDebugOverlay::AddBoxTransformOverlay (server.dll:0x7218b0, client.dll:0x7362e0, 330 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN

#include <math.h>
#include <stdint.h>

#include "source2/mathlib_types.h"
#include "source2/debug_visualizer.h"
#include "source2/interfaces/idebugoverlay.h"

extern Vector MatrixNormalize(const matrix3x4_t& in, matrix3x4_t& out); // src: server.dll:0xb8cc70, client.dll:0xada880
extern void MatrixAngles(const matrix3x4_t& matrix, Vector& angles);    // src: server.dll:0xb8cdc0, client.dll:0xada9d0

static inline Vector ScaleVec(const Vector& v, float s) {
    Vector out;
    out.x = v.x * s;
    out.y = v.y * s;
    out.z = v.z * s;
    return out;
}

void AddBoxTransformOverlay(IVDebugOverlay* pOverlay, const matrix3x4_t& mat, const Vector& vMins, const Vector& vMaxs,
                            int r, int g, int b, int a, bool bNoDepthTest, double flDuration) {
    matrix3x4_t matNorm;
    float flScale;
    {
        Vector vecScale = MatrixNormalize(mat, matNorm);
        float fx = fabsf(vecScale.x);
        float fy = fabsf(vecScale.y);
        float fz = fabsf(vecScale.z);
        flScale = (fx > fy) ? fx : fy;
        flScale = (flScale > fz) ? flScale : fz;
    }

    Vector angles;
    MatrixAngles(matNorm, angles);

    Vector vecOrigin;
    vecOrigin.x = matNorm.m_flMatVal[0][3];
    vecOrigin.y = matNorm.m_flMatVal[1][3];
    vecOrigin.z = matNorm.m_flMatVal[2][3];
    pOverlay->AddBoxOverlayColor(
        vecOrigin,
        ScaleVec(vMins, flScale),
        ScaleVec(vMaxs, flScale),
        angles,
        ColorRGBA_t(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a)),
        bNoDepthTest,
        flDuration);
}
