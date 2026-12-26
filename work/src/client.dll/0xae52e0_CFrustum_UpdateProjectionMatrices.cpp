// src: public/mathlib/camera.h CFrustum (client.dll:0xae52e0, 164 B; ctor at 0xae47a0, BuildWorldToCameraMatrix at 0xae5390)
//      callees: VMatrix::operator* (0xadd860), VMatrix::operator= (0xadd830), MatrixInverseGeneral (0xaddf50).
// Compiler: MSVC 14.29.30148 (`--profile valve --toolset 14.29.30148 -- /fp:fast /Iwork/include`)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/mathlib/camera.h"

bool MatrixInverseGeneral(const VMatrix& src, VMatrix& dst); // src: client.dll:0xaddf50

struct VMatrixFrom3x4 : public VMatrix {
    explicit VMatrixFrom3x4(const matrix3x4_t& m3x4) {
        memcpy(m, &m3x4, sizeof(matrix3x4_t));
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        m[3][3] = 1.0f;
    }
};

// client.dll:0xae52e0 (164 B)
void CFrustum::UpdateProjectionMatrices() {
    m_matWorldToProjection = m_matViewToProjection * VMatrixFrom3x4(m_matWorldToView);
    MatrixInverseGeneral(m_matWorldToProjection, m_matProjectionToWorld);
    MatrixInverseGeneral(m_matViewToProjection, m_matProjectionToView);
}
