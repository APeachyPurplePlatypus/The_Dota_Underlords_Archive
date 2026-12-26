// src: public/mathlib/camera.h ComputeViewMatrix (client.dll:0xae5b90, 289 B)
//      callees: AngleMatrix (0xad5770), MatrixBuildRotationAboutAxis (0xade640),
//      MatrixMultiply (0xadead0), MatrixInverseGeneral (0xada1e0).
// Compiler: MSVC 14.29.30148 (`--profile valve --toolset 14.29.30148 -- /fp:fast /Iwork/include`)

#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include <string.h>

#include "source2/mathlib_types.h"
#include "source2/mathlib_vmatrix.h"

struct Camera_t {
    Vector m_origin; // +0x00
    QAngle m_angles; // +0x0c
};

void AngleMatrix(const QAngle& angles, const Vector& position, matrix3x4_t& matrix); // src: client.dll:0xad5770
void MatrixBuildRotationAboutAxis(VMatrix& dst, const Vector& vAxisOfRot, float angleDegrees); // src: client.dll:0xade640
void MatrixMultiply(const VMatrix& src1, const VMatrix& src2, VMatrix& dst); // src: client.dll:0xadead0
void MatrixInverseGeneral(const matrix3x4_t& in, matrix3x4_t& out); // src: client.dll:0xada1e0

static inline VMatrix VMatrixFrom3x4(const matrix3x4_t& m3x4) {
    VMatrix out;
    memcpy(out.m, &m3x4, sizeof(matrix3x4_t));
    out[3][0] = 0.0f;
    out[3][1] = 0.0f;
    out[3][2] = 0.0f;
    out[3][3] = 1.0f;
    return out;
}

// client.dll:0xae5b90 (289 B)
void ComputeViewMatrix(VMatrix* pViewMatrix, const Camera_t& camera) {
    matrix3x4_t mat;
    AngleMatrix(camera.m_angles, camera.m_origin, mat);

    VMatrix viewMatrix = VMatrixFrom3x4(mat);

    VMatrix matRotateZ;
    MatrixBuildRotationAboutAxis(matRotateZ, Vector(0.0f, 0.0f, 1.0f), -90.0f);
    MatrixMultiply(viewMatrix, matRotateZ, viewMatrix);

    VMatrix matRotateX;
    MatrixBuildRotationAboutAxis(matRotateX, Vector(1.0f, 0.0f, 0.0f), 90.0f);
    MatrixMultiply(viewMatrix, matRotateX, viewMatrix);

    memcpy(&mat, viewMatrix.m, sizeof(matrix3x4_t));
    matrix3x4_t invMat;
    MatrixInverseGeneral(mat, invMat);

    memcpy(pViewMatrix->m, &invMat, sizeof(matrix3x4_t));
    (*pViewMatrix)[3][0] = (*pViewMatrix)[3][1] = (*pViewMatrix)[3][2] = 0.0f;
    (*pViewMatrix)[3][3] = 1.0f;
}
