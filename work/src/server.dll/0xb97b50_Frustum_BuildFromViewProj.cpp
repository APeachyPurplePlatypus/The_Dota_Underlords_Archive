// src: guess - build Frustum_t clip planes from view-projection VMatrix and origin offset (mathlib/camera.cpp; calls 0xb902e0 ExtractClipPlanesFromNonTransposedMatrix and 0xb8e9e0 Frustum_t::SetPlanes; server.dll:0xb97b50)
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include <stddef.h>
#include "source2/mathlib_types.h"
#include "source2/mathlib_vector_inlines.h"
#include "source2/mathlib_vmatrix.h"

struct VPlane {
    Vector m_Normal;
    float m_Dist;
};
static_assert(sizeof(VPlane) == 16, "VPlane size");

void ExtractClipPlanesFromNonTransposedMatrix(const VMatrix& viewProjMatrix, VPlane* pPlanes, bool bD3DClippingRange); // src: server.dll:0xb902e0
void FrustumSetPlanes(Frustum_t* pFrustum, const VPlane* pPlanes);                                                     // src: server.dll:0xb8e9e0

void GenerateFrustumFromViewProj(Frustum_t* pFrustum, const VMatrix& matViewProj, const Vector& vOriginOffset, bool bD3DClippingRange) {
    VPlane planes[6];
    ExtractClipPlanesFromNonTransposedMatrix(matViewProj, planes, bD3DClippingRange);

    Vector vNegOffset;
    vNegOffset.x = -vOriginOffset.x;
    vNegOffset.z = -vOriginOffset.z;
    vNegOffset.y = -vOriginOffset.y;

    planes[0].m_Dist += DotProduct(vNegOffset, planes[0].m_Normal);
    planes[1].m_Dist += DotProduct(vNegOffset, planes[1].m_Normal);
    planes[2].m_Dist += DotProduct(vNegOffset, planes[2].m_Normal);
    planes[3].m_Dist += DotProduct(vNegOffset, planes[3].m_Normal);
    planes[4].m_Dist += DotProduct(vNegOffset, planes[4].m_Normal);
    planes[5].m_Dist += DotProduct(vNegOffset, planes[5].m_Normal);

    FrustumSetPlanes(pFrustum, planes);
}
