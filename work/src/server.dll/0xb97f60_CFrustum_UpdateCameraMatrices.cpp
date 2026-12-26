// src: disasm server.dll:0xb97f60 (206 B) and its client twin; called by the view set-up code server.dll:0x8f58d0; callees
//      AngleMatrix (0xb889b0), the 3x4 concatenation (0xb8ad30) and the 3x4 inversion (0xb8c8c0) of mathlib.cpp.
// guess: all names. Class and members follow the role of the fields (camera position and angles, basis vectors, matrices).
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include <stddef.h>
#include "source2/mathlib/camera.h"

void AngleMatrix(const QAngle& angles, const Vector& position, matrix3x4_t& matrix);
void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out); // server.dll:0xb8ad30
void MatrixInverseGeneral(const matrix3x4_t& in, matrix3x4_t& out);                      // server.dll:0xb8c8c0; not MatrixInvert (0xb8cb30)
extern matrix3x4_t g_ViewAlignMatrix; // server.dll:0x1135a98 { 0 0 -1 0, -1 0 0 0, 0 1 0 0 }

inline void MatrixGetColumn(const matrix3x4_t& in, int column, Vector& out) {
    out = Vector(in[0][column], in[1][column], in[2][column]);
}

// public Source SDK mathlib/camera.h ComputeViewMatrix(pWorldToView, pCameraToWorld, camera); inlined in the shipped code
inline void ComputeViewMatrix(matrix3x4_t* pWorldToView, matrix3x4_t* pCameraToWorld, const Camera_t& camera) {
    AngleMatrix(camera.m_angles, camera.m_origin, *pCameraToWorld);

    matrix3x4_t matViewToWorld;
    ConcatTransforms(*pCameraToWorld, g_ViewAlignMatrix, matViewToWorld);
    MatrixInverseGeneral(matViewToWorld, *pWorldToView);
}

// The basis vectors of a transform (forward, left, up); public Source SDK mathlib.h has the same helper as MatrixVectors, which
// also negates the second column. guess: name
inline void MatrixVectorsFLU(const matrix3x4_t& matrix, Vector* pForward, Vector* pLeft, Vector* pUp) {
    MatrixGetColumn(matrix, 0, *pForward);
    MatrixGetColumn(matrix, 1, *pLeft);
    MatrixGetColumn(matrix, 2, *pUp);
}

// server.dll:0xb97f60 (206 B)
void CFrustum::UpdateCameraMatrices() {
    ComputeViewMatrix(&m_matWorldToView, &m_matCameraToWorld, m_camera);

    MatrixVectorsFLU(m_matCameraToWorld, &m_vecForward, &m_vecLeft, &m_vecUp);

    UpdateProjection();
}
