// src: schema CGameSceneNode; callers server.dll:0x3ac9b4, 0x3ac9d6 (CBaseEntity::FollowEntity);
//      public Source SDK baseentity.cpp SetLocalAngles / SetAbsAngles.
//      Siblings SetLocalOrigin/SetLocalScale/SetAbsOrigin/SetAbsScale live in 0x758fb0_CGameSceneNode_Setters.cpp.
//      Uses cross-FP LTCG with mathlib_vec_compare_precise.cpp (0x0b4970 operator!=, 0x0a3960 operator==).
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"
#include "source2/server_entities.h"
#include "source2/mathlib_types.h"
#include "source2/collision_property_inlines.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_flSimulationTime)
NETWORK_VAR_CHANGER_PATH_FIRST(CGameSceneNode, m_angRotation)

void AngleMatrix(const QAngle& angles, const Vector& vecPosition, float flScale, matrix3x4_t& matrix); // src: server.dll:0xb889f0
void MatrixInverseGeneral(const matrix3x4_t& in, matrix3x4_t& out);                                    // src: server.dll:0xb8c8c0
void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out);               // src: server.dll:0xb8ad30
void MatrixAngles(const matrix3x4_t& matrix, QAngle& angles);                                          // src: server.dll:0xb8c030
bool operator!=(const QAngle& a, const QAngle& b);                                                     // src: server.dll:0x0b4970

template <class Changer, class Type>
inline void SetNetworkVarFrom(Type& var, const Type& val) {
    if (var != val) {
        Changer::NetworkStateChanged(&var);
        var = val;
    }
}

enum SceneNodeChange_t {
    SCENE_NODE_ORIGIN_CHANGED = 0x1,
    SCENE_NODE_ANGLES_CHANGED = 0x2,
    SCENE_NODE_SCALE_CHANGED = 0x4,
    SCENE_NODE_ABS_UP_TO_DATE = 0x100,
};

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

inline void UpdateOwnerSimulationTime(CGameSceneNode* pNode) {
    float flSimulationTime = CurTime();
    CBaseEntity* pEntity = static_cast<CBaseEntity*>(pNode->m_pOwner);
    const bool bFixedTime = gpGlobals && gpGlobals->m_nMaxClients == 1 && pEntity->m_bSimulatedEveryTick;
    if (bFixedTime)
        flSimulationTime = 0.0f;
    SetNetworkVar<CBaseEntity_NetworkVar_m_flSimulationTime>(pEntity->m_flSimulationTime, flSimulationTime);
}

inline matrix3x4_t& NodeToWorld(CGameSceneNode* pNode) { return reinterpret_cast<matrix3x4_t&>(pNode->m_mNodeToWorld); }

inline void CopyLocalToWorld(CGameSceneNode* pNode) {
    pNode->m_vecAbsOrigin = pNode->m_vecOrigin.m_vecValue;
    pNode->m_angAbsRotation = pNode->m_angRotation;
    pNode->m_flAbsScale = pNode->m_flScale;
    AngleMatrix(pNode->m_angAbsRotation, pNode->m_vecAbsOrigin, pNode->m_flAbsScale, NodeToWorld(pNode));
}

inline void StoreLocalAngles(CGameSceneNode* pNode, const QAngle& angLocal) {
    QAngle angRotation = angLocal;
    if (pNode->m_angRotation != angRotation) {
        SetNetworkVarFrom<CGameSceneNode_NetworkVar_m_angRotation>(pNode->m_angRotation, angLocal);
        UpdateOwnerSimulationTime(pNode);
    }
}

// server.dll:0x7598b0 (424 B)
void CGameSceneNode::SetLocalAngles(const QAngle& angles) {
    QAngle angRotation = angles;
    if (m_angRotation != angRotation) {
        SetNetworkVarFrom<CGameSceneNode_NetworkVar_m_angRotation>(m_angRotation, angles);

        int nChangeFlags = SCENE_NODE_ANGLES_CHANGED;
        if (m_nHierarchyType == 0) {
            m_angAbsRotation = m_angRotation;
            nChangeFlags |= SCENE_NODE_ABS_UP_TO_DATE;
            CopyLocalToWorld(this);
        }
        UpdateOwnerSimulationTime(this);
        InvalidateRecursive(nChangeFlags);
    }
}

// server.dll:0x759ea0 (602 B)
void CGameSceneNode::SetAbsAngles(const QAngle& angles) {
    if (GetAbsAngles() == angles)
        return;

    m_angAbsRotation = angles;
    AngleMatrix(angles, m_vecAbsOrigin, m_flAbsScale, NodeToWorld(this));

    QAngle angLocal;
    if (!m_pParent) {
        angLocal = angles;
    } else if (m_angAbsRotation == m_pParent->GetAbsAngles()) {
        angLocal.Init();
    } else {
        CGameSceneNode* pParent = m_pParent;
        pParent->UpdateWorldSpace();
        matrix3x4_t worldToParent, localMatrix;
        MatrixInverseGeneral(NodeToWorld(pParent), worldToParent);
        ConcatTransforms(worldToParent, NodeToWorld(this), localMatrix);
        MatrixAngles(localMatrix, angLocal);
    }

    StoreLocalAngles(this, angLocal);
    InvalidateRecursive(SCENE_NODE_ANGLES_CHANGED | SCENE_NODE_ABS_UP_TO_DATE);
}
