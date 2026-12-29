// src: RTTI (.?AVCGameSceneNode@@ / .?AVCSkeletonInstance@@, vtable client.dll slot 20);
//      schema (CGameSceneNode::m_mNodeToWorld +0x10, m_pOwner +0x40, m_hParent +0x78, m_vecOrigin +0x88,
//              m_angRotation +0xf8, m_flScale +0x104, m_vecAbsOrigin +0x108, m_angAbsRotation +0x114,
//              m_flAbsScale +0x120, m_bForceParentToBeNetworked +0x128, m_nHierarchyType +0x12c,
//              m_flZOffset +0x14c);
//      client twin of server.dll:0x757d50 (public Source SDK name PostDataUpdate, client.dll:0x715480, 458 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/mathlib_types.h"

void ResetInterpolationHierarchy(C_BaseEntity* pEntity); // src: client.dll:0x7c3e40

// guess: names. Change bits passed to CGameSceneNode::InvalidateRecursive (same constants as 0x757d50_CGameSceneNode_PostDataUpdate.cpp)
enum SceneNodeChange_t {
    SCENE_NODE_ORIGIN_CHANGED = 0x1,
    SCENE_NODE_ANGLES_CHANGED = 0x2,
    SCENE_NODE_SCALE_CHANGED = 0x4,
    SCENE_NODE_ABS_UP_TO_DATE = 0x100,
};

static inline matrix3x4_t& NodeToWorld(CGameSceneNode* pNode) {
    return reinterpret_cast<matrix3x4_t&>(pNode->m_mNodeToWorld);
}

static inline void CopyLocalToWorld(CGameSceneNode* pNode) {
    pNode->m_vecAbsOrigin = pNode->m_vecOrigin.m_vecValue;
    pNode->m_vecAbsOrigin.z += pNode->m_flZOffset;
    pNode->m_angAbsRotation = pNode->m_angRotation;
    pNode->m_flAbsScale = pNode->m_flScale;
    AngleMatrix(pNode->m_angAbsRotation, pNode->m_vecAbsOrigin, pNode->m_flAbsScale, NodeToWorld(pNode));
}

// client.dll:0x715480 (458 B, vtable slot 20, chained 5 chunks)
void CGameSceneNode::PostDataUpdate(int nUpdateType) {
    m_bForceParentToBeNetworked[1] &= static_cast<uint8_t>(~0x20u);
    if (nUpdateType == 0) {
        m_bForceParentToBeNetworked[1] |= 0x1Cu;
        if (m_hParent.Get()) {
            m_bForceParentToBeNetworked[1] |= 0x01u;
        }
    }

    if (m_bForceParentToBeNetworked[1] & 0x01u) {
        m_bForceParentToBeNetworked[1] &= static_cast<uint8_t>(~0x01u);
        PreParentChanged(true);
        PostParentChanged(true);
        ResetInterpolationHierarchy(static_cast<C_BaseEntity*>(m_pOwner));
    }

    int nChangeFlags = 0;
    if (m_bForceParentToBeNetworked[1] & 0x04u) {
        nChangeFlags |= SCENE_NODE_ORIGIN_CHANGED;
        m_bForceParentToBeNetworked[1] &= static_cast<uint8_t>(~0x04u);
    }
    if (m_bForceParentToBeNetworked[1] & 0x08u) {
        nChangeFlags |= SCENE_NODE_ANGLES_CHANGED;
        m_bForceParentToBeNetworked[1] &= static_cast<uint8_t>(~0x08u);
    }
    if (m_bForceParentToBeNetworked[1] & 0x10u) {
        nChangeFlags |= SCENE_NODE_SCALE_CHANGED;
        m_bForceParentToBeNetworked[1] &= static_cast<uint8_t>(~0x10u);
    }

    if (nChangeFlags) {
        if (m_nHierarchyType == 0) {
            CopyLocalToWorld(this);
            nChangeFlags |= SCENE_NODE_ABS_UP_TO_DATE;
        }
        InvalidateRecursive(nChangeFlags);
    }
}
