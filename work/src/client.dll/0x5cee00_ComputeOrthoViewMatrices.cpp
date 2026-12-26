// src: guess - build ortho view/projection/world-to-projection matrices with UV remap and optional VR scale (client.dll:0x5cee00, 428 B)
// callees: ComputeViewMatrix (0x5cec70), MatrixBuildOrtho (0xade040), MatrixSetIdentity (0xadef30), MatrixMultiply (0xadead0), g_pVRSystemB (0x111bcf8)
#include "source2/client_prop_vr_hand.h"
#include "source2/mathlib_vmatrix.h"

struct OrthoViewSetup_t {
    Vector m_vecOrigin;      // +0x00
    QAngle m_angAngles;      // +0x0c
    float m_flFov;           // +0x18
    float m_flZNear;         // +0x1c
    float m_flZFar;          // +0x20
    int32_t m_nX;            // +0x24
    int32_t m_nY;            // +0x28
    int32_t m_nWidth;        // +0x2c
    float m_flOrthoLeft;     // +0x30
    float m_flOrthoRight;    // +0x34
    float m_flOrthoTop;      // +0x38
    float m_flOrthoBottom;   // +0x3c
};
static_assert(offsetof(OrthoViewSetup_t, m_flZNear) == 0x1c, "OrthoViewSetup_t::m_flZNear");
static_assert(offsetof(OrthoViewSetup_t, m_flOrthoLeft) == 0x30, "OrthoViewSetup_t::m_flOrthoLeft");
static_assert(offsetof(OrthoViewSetup_t, m_flOrthoBottom) == 0x3c, "OrthoViewSetup_t::m_flOrthoBottom");

extern void ComputeViewMatrix(VMatrix* pViewMatrix, const Vector& origin, const QAngle& angles); // src: client.dll:0x5cec70
extern void MatrixBuildOrthoRH(VMatrix& dst, double left, double top, double right, double bottom, double zNear, double zFar); // src: guess - right-handed ortho builder, client.dll:0xade040
extern void MatrixSetIdentity(VMatrix& dst);                                                     // src: client.dll:0xadef30
extern void MatrixMultiply(const VMatrix& src1, const VMatrix& src2, VMatrix& dst);              // src: client.dll:0xadead0

// src: guess - build ortho world-to-view, view-to-projection, and UV-remapped world-to-projection matrices
void ComputeOrthoViewMatrices(VMatrix* pWorldToView, VMatrix* pViewToProjection, VMatrix* pWorldToProjection,
                              const OrthoViewSetup_t& view, bool bApplyVRScale, float flVRScaleX, float flVRScaleY) {
    ComputeViewMatrix(pWorldToView, view.m_vecOrigin, view.m_angAngles);
    MatrixBuildOrthoRH(*pViewToProjection, view.m_flOrthoLeft, view.m_flOrthoTop, view.m_flOrthoRight,
                       view.m_flOrthoBottom, view.m_flZNear, view.m_flZFar);
    (*pViewToProjection)[2][3] = 0.0f;

    VMatrix matTemp;
    VMatrix matTranslate;
    MatrixSetIdentity(matTranslate);
    matTranslate[0][3] = 1.0f;
    matTranslate[1][3] = -1.0f;
    matTranslate[2][3] = 0.0f;
    MatrixMultiply(matTranslate, *pViewToProjection, matTemp);

    VMatrix matScale;
    MatrixSetIdentity(matScale);
    matScale[0][0] = 0.5f;
    matScale[1][1] = -0.5f;
    matScale[2][2] = -1.0f;
    MatrixMultiply(matScale, matTemp, matTemp);

    if (g_pVRSystemB && g_pVRSystemB->IsActive() && bApplyVRScale) {
        VMatrix matVRScale;
        MatrixSetIdentity(matVRScale);
        matVRScale[0][0] = flVRScaleX;
        matVRScale[1][1] = flVRScaleY;
        MatrixMultiply(matVRScale, matTemp, matTemp);
    }

    MatrixMultiply(matTemp, *pWorldToView, *pWorldToProjection);
}
