// src: disasm server.dll:0x787f10 (428 B), client.dll:0x76b020 (428 B);
//      schema CModelState (m_hModel +0xa0), CSkeletonInstance (m_modelState +0x170).
// Computes the union of the model's mesh bounds and expands for a parent skeleton when attached.
#include "source2/client_entities.h"
#include "source2/render_mesh.h"
#include "source2/studio_hdr.h"

static inline float MeshBoundMin(float a, float b) {
    return (a < b) ? a : b;
}

static inline float MeshBoundMax(float a, float b) {
    return (a > b) ? a : b;
}

static inline Vector VectorMinValue(const Vector& a, const Vector& b) {
    return Vector(MeshBoundMin(a.x, b.x), MeshBoundMin(a.y, b.y), MeshBoundMin(a.z, b.z));
}

static inline Vector VectorMaxValue(const Vector& a, const Vector& b) {
    return Vector(MeshBoundMax(a.x, b.x), MeshBoundMax(a.y, b.y), MeshBoundMax(a.z, b.z));
}

void CModelState::GetMeshBounds(Vector& mins, Vector& maxs) const {
    mins = maxs = vec3_origin;

    const CModel* pModel = m_hModel ? *static_cast<const CModel* const*>(m_hModel) : nullptr;
    if (!pModel)
        return;

    if (pModel->GetNumMeshes() == 0)
        return;

    const CRenderMesh* pMesh0 = pModel->GetMesh(0);
    if (!pMesh0)
        return;

    mins = pMesh0->m_vMinBounds;
    maxs = pMesh0->m_vMaxBounds;

    for (int i = 1; i < pModel->GetNumMeshes(); ++i) {
        const CRenderMesh* pMesh = pModel->GetMesh(i);
        if (pMesh) {
            mins = VectorMinValue(mins, pMesh->m_vMinBounds);
            maxs = VectorMaxValue(maxs, pMesh->m_vMaxBounds);
        }
    }

    CSkeletonInstance* pSkeleton = reinterpret_cast<CSkeletonInstance*>(
        reinterpret_cast<uint8_t*>(const_cast<CModelState*>(this)) - offsetof(CSkeletonInstance, m_modelState));
    ExpandBoundsForParentSkeleton(pSkeleton, mins, maxs);
}
