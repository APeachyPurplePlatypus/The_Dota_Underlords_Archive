// src: guess - expand parent skeleton bounds by the child's box diagonal, then transform to node space.
// server.dll:0x78c6c0, client.dll:0x771ca0. CGameSceneNode layout from both schemas.
#include "source2/client_entities.h"
#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"

void GetSkeletonWorldBounds(CSkeletonInstance* skeleton, Vector& mins, Vector& maxs); // src: guess - 0x78c500 / 0x771a80
void MatrixInverseGeneral(const matrix3x4_t& in, matrix3x4_t& out); // 0xb8c8c0 / 0xada1e0
void TransformAABB(const matrix3x4_t& transform, const Vector& mins, const Vector& maxs,
                   Vector& outMins, Vector& outMaxs); // 0xb8ec20 / 0xadc9b0

void ExpandBoundsForParentSkeleton(CGameSceneNode* node, Vector& mins, Vector& maxs)
{
    if (node->m_nHierarchyType != 1 || !node->m_pParent)
        return;

    Vector parentMins, parentMaxs;
    auto skeleton = static_cast<CSkeletonInstance*>(node->m_pParent->GetSkeletonForAnim());
    GetSkeletonWorldBounds(skeleton, parentMins, parentMaxs);

    const float radius = (maxs - mins).Length();
    const Vector extent(radius, radius, radius);
    const Vector worldMins = parentMins - extent;
    const Vector worldMaxs = parentMaxs + extent;

    node->UpdateWorldSpace();
    matrix3x4_t inverse;
    MatrixInverseGeneral(*reinterpret_cast<const matrix3x4_t*>(node->m_mNodeToWorld), inverse);
    alignas(16) const matrix3x4_t worldToNode = inverse;
    TransformAABB(worldToNode, worldMins, worldMaxs, mins, maxs);
}
