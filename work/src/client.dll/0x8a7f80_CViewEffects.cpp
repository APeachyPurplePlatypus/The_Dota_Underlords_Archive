// src: RTTI (.?AVCViewEffects@@ in client.dll; imp:tier0.dll!g_pMemAlloc)
//      public Source SDK 2013 game/client/view_effects.cpp.
//   ApplyTilt (0x8a7f80, 237 B), ClearAllFades (0x8a8e90, 113 B), destructor (0x8a6c00, 388 B), LevelInit (0x8a7380,
//   155 B), ClearFade (0x8a88e0, 150 B).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_vieweffects.h"

struct ViewMatrix3x4_t {
    float m[3][4];
};
static_assert(sizeof(ViewMatrix3x4_t) == 0x30, "ViewMatrix3x4_t size");

struct ViewMathHelpers {
    static bool VectorsEqual(const QAngle& a, const QAngle& b);                              // src: client.dll:0x08f040
    static void AngleMatrix(const QAngle& angles, ViewMatrix3x4_t& mat);                     // src: client.dll:0xad53e0
    static void AngleMatrixTranspose(const QAngle& angles, ViewMatrix3x4_t& mat);            // src: client.dll:0xad5540
    static void ConcatTransforms(const ViewMatrix3x4_t& in1, const ViewMatrix3x4_t& in2, ViewMatrix3x4_t& out); // src: client.dll:0xad80a0
    static void VectorRotate(const Vector& in1, const ViewMatrix3x4_t& in2, Vector& out);    // src: client.dll:0xadd570
    static void VectorAngles(const Vector& forward, const Vector& pseudoup, QAngle& angles); // src: client.dll:0xadcbe0
};

// client.dll:0x8a7f80 (237 B)
void CViewEffects::ApplyTilt(QAngle& angles) {
    if (!ViewMathHelpers::VectorsEqual(m_vecTiltAppliedAngle, QAngle{0.0f, 0.0f, 0.0f})) {
        ViewMatrix3x4_t tiltMat;
        ViewMatrix3x4_t viewMat;
        ViewMatrix3x4_t combinedMat;
        ViewMathHelpers::AngleMatrix(m_vecTiltAppliedAngle, tiltMat);
        ViewMathHelpers::AngleMatrixTranspose(angles, viewMat);
        ViewMathHelpers::ConcatTransforms(tiltMat, viewMat, combinedMat);

        Vector vecForward;
        Vector vecUp;
        ViewMathHelpers::VectorRotate(Vector{1.0f, 0.0f, 0.0f}, combinedMat, vecForward);
        ViewMathHelpers::VectorRotate(Vector{0.0f, 0.0f, 1.0f}, combinedMat, vecUp);

        QAngle outAngles;
        ViewMathHelpers::VectorAngles(vecForward, vecUp, outAngles);
        angles.x = outAngles.x;
        angles.y = outAngles.y;
        angles.z = outAngles.z;
    }
}

// client.dll:0x8a8e90 (113 B)
void CViewEffects::ClearAllFades() {
    for (int32_t i = m_FadeList.Count() - 1; i >= 0; --i) {
        delete m_FadeList[i];
    }
    m_FadeList.Purge();
}

// client.dll:0x8a6c00 (388 B)
CViewEffects::~CViewEffects()
{
    ClearAllFades();
}

// client.dll:0x8a7380 (155 B)
void CViewEffects::LevelInit()
{
    ClearAllShakes();
    ClearAllTilts();
    ClearAllFades();
}

// client.dll:0x8a88e0 (150 B)
bool CViewEffects::ClearFade(int nID)
{
    int iSize = m_FadeList.Count();
    for (int i = iSize - 1; i >= 0; i--) {
        screenfade_t* pFade = m_FadeList[i];
        if (pFade->m_nFadeID == nID) {
            m_FadeList.Remove(i);
            delete pFade;
            return true;
        }
    }
    return false;
}
