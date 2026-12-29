// src: schema CGameSceneNode; callers server.dll:0x3ac9b4, 0x3ac9d6 (CBaseEntity::FollowEntity); public Source SDK baseentity.cpp
//      CBaseEntity::SetLocalOrigin / SetAbsOrigin. SetLocalAngles (0x7598b0) and SetAbsAngles (0x759ea0) are drafts in work/nearmiss.
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"
#include "source2/server_entities.h"
#include "source2/mathlib_types.h"
#include <float.h>
#include <math.h>

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_flSimulationTime)
NETWORK_VAR_CHANGER_PATH_FIRST(CGameSceneNode, m_angRotation)
NETWORK_VAR_CHANGER_PATH_FIRST(CGameSceneNode, m_flScale)
NETWORK_VAR_CHANGER_PATH_FIRST(CGameSceneNode, m_hierarchyAttachName)
NETWORK_VAR_CHANGER_PATH_FIRST(CGameSceneNodeHandle, m_hOwner)
NETWORK_VAR_CHANGER_PATH_FIRST(CGameSceneNodeHandle, m_name)

CNetworkOriginCellCoordQuantizedVector& NetworkOrigin_Assign(CNetworkOriginCellCoordQuantizedVector& origin, const Vector& vecValue); // src: server.dll:0x76b210
void AngleMatrix(const QAngle& angles, const Vector& vecPosition, float flScale, matrix3x4_t& matrix); // src: server.dll:0xb889f0; guess: the overload with a scale
void VectorITransform(const Vector& in1, const matrix3x4_t& in2, Vector& out); // src: server.dll:0xb8f1e0
void MatrixAnglesAndScale(const matrix3x4_t& matrix, QAngle& angles, Vector& position, Vector& scale); // src: server.dll:0xb8c150; guess: name
bool AnglesAreEqual(float a, float b, float tolerance); // src: server.dll:0xb89160
bool operator==(const Vector& a, const Vector& b); // src: server.dll:0xa3960
bool operator!=(const QAngle& a, const QAngle& b); // src: server.dll:0xb4970
extern int LOG_ENTITY_SYSTEM; // src: server.dll:0x1253a4c

// src: public Source SDK CNetworkVarBase<Type, Changer>::Set takes the value by reference (SetNetworkVar passes it by value)
template <class Changer, class Type>
inline void SetNetworkVarFrom(Type& var, const Type& val) {
    if (var != val) {
        Changer::NetworkStateChanged(&var);
        var = val;
    }
}

// guess: names. What InvalidateRecursive is told about a change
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

// src: end of CBaseEntity::Activate (0x7d06f0). guess: name
inline void UpdateOwnerSimulationTime(CGameSceneNode* pNode) {
    float flSimulationTime = CurTime();
    CBaseEntity* pEntity = static_cast<CBaseEntity*>(pNode->m_pOwner);
    const bool bFixedTime = gpGlobals && gpGlobals->m_nMaxClients == 1 && pEntity->m_bSimulatedEveryTick;
    if (bFixedTime)
        flSimulationTime = 0.0f;
    SetNetworkVar<CBaseEntity_NetworkVar_m_flSimulationTime>(pEntity->m_flSimulationTime, flSimulationTime);
}

inline matrix3x4_t& NodeToWorld(CGameSceneNode* pNode) { return reinterpret_cast<matrix3x4_t&>(pNode->m_mNodeToWorld); }

// guess: name. A node without a parent has its place in the world in the local members.
inline void CopyLocalToWorld(CGameSceneNode* pNode) {
    pNode->m_vecAbsOrigin = pNode->m_vecOrigin.m_vecValue;
    pNode->m_angAbsRotation = pNode->m_angRotation;
    pNode->m_flAbsScale = pNode->m_flScale;
    AngleMatrix(pNode->m_angAbsRotation, pNode->m_vecAbsOrigin, pNode->m_flAbsScale, NodeToWorld(pNode));
}

// src: public Source SDK mathlib.h MatrixSetColumn
inline void MatrixSetColumn(const Vector& in, int column, matrix3x4_t& out) {
    out[0][column] = in.x;
    out[1][column] = in.y;
    out[2][column] = in.z;
}

template <class T> inline T Max(T a, T b) { return a > b ? a : b; } // public Source SDK

// guess: name and parameters. Equal up to a part of the larger value, or up to the smallest difference that counts
inline bool FloatsAreEqual(float a, float b, float flRelative, float flAbsolute) {
    return fabsf(a - b) <= Max(Max(fabsf(a), fabsf(b)) * flRelative, flAbsolute);
}

// guess: names
constexpr float ORIGIN_TOLERANCE = 1.0f / 256.0f;
constexpr float ORIGIN_RELATIVE_TOLERANCE = 2.0f * FLT_EPSILON;
constexpr float ANGLE_TOLERANCE = 0.001f;
constexpr float SCALE_TOLERANCE = 0.001f;
constexpr float SCALE_RELATIVE_TOLERANCE = 100.0f * FLT_EPSILON;

inline bool OriginsAreEqual(const Vector& a, const Vector& b) {
    return FloatsAreEqual(a.x, b.x, ORIGIN_RELATIVE_TOLERANCE, ORIGIN_TOLERANCE) && FloatsAreEqual(a.y, b.y, ORIGIN_RELATIVE_TOLERANCE, ORIGIN_TOLERANCE) &&
           FloatsAreEqual(a.z, b.z, ORIGIN_RELATIVE_TOLERANCE, ORIGIN_TOLERANCE);
}
inline bool QAnglesAreEqual(const QAngle& a, const QAngle& b) {
    return AnglesAreEqual(a.x, b.x, ANGLE_TOLERANCE) && AnglesAreEqual(a.y, b.y, ANGLE_TOLERANCE) && AnglesAreEqual(a.z, b.z, ANGLE_TOLERANCE);
}

#define MAX(a, b) (((a) > (b)) ? (a) : (b)) // src: public Source SDK tier0/basetypes.h

// guess: name
inline float LargestScale(const Vector& vecScale) {
    float x = fabsf(vecScale.x), y = fabsf(vecScale.y), z = fabsf(vecScale.z);
    return MAX(MAX(x, y), z);
}

// guess: name. The parts of a transform with one scale for all axes; a scale close to 1 becomes exactly 1
inline void DecomposeTransform(const matrix3x4_t& matrix, Vector& vecPosition, QAngle& angles, float& flScale) {
    Vector vecScale;
    MatrixAnglesAndScale(matrix, angles, vecPosition, vecScale);
    flScale = LargestScale(vecScale);
    if (fabsf(flScale - 1.0f) < 0.001)
        flScale = 1.0f;
}

// guess: name
inline void SetNodeToParent(CGameSceneNode* pNode, const matrix3x4_t& nodeToParent) {
    Vector vecOrigin;
    QAngle angles;
    float flScale;
    DecomposeTransform(nodeToParent, vecOrigin, angles, flScale);
    pNode->SetLocalTransform(vecOrigin, angles, flScale);
}

// guess: name
inline void SetSceneNodeHandle(CGameSceneNodeHandle& handle, uint32_t nOwner, int32_t nName) {
    SetNetworkVar<CGameSceneNodeHandle_NetworkVar_m_hOwner>(handle.m_hOwner.m_Index, nOwner);
    SetNetworkVar<CGameSceneNodeHandle_NetworkVar_m_name>(handle.m_name, CUtlStringToken(nName));
    handle.OnChanged();
}

// guess: name. The local value of a node whose place in the world was set
inline void StoreLocalOrigin(CGameSceneNode* pNode, const Vector& vecLocal) {
    if (pNode->m_vecOrigin.m_vecValue != vecLocal) {
        NetworkOrigin_Assign(pNode->m_vecOrigin, vecLocal);
        UpdateOwnerSimulationTime(pNode);
    }
}

// server.dll:0x758fb0 (647 B)
void CGameSceneNode::SetLocalTransform(const Vector& vecOrigin, const QAngle& angles, float flScale) {
    bool bChanged = false;
    if (!OriginsAreEqual(m_vecOrigin.m_vecValue, vecOrigin)) {
        NetworkOrigin_Assign(m_vecOrigin, vecOrigin);
        bChanged = true;
    }
    if (!QAnglesAreEqual(m_angRotation, angles)) {
        SetNetworkVarFrom<CGameSceneNode_NetworkVar_m_angRotation>(m_angRotation, angles);
        bChanged = true;
    }
    if (!FloatsAreEqual(m_flScale, flScale, SCALE_RELATIVE_TOLERANCE, SCALE_TOLERANCE)) {
        SetNetworkVar<CGameSceneNode_NetworkVar_m_flScale>(m_flScale, flScale);
        bChanged = true;
    }
    if (bChanged)
        UpdateOwnerSimulationTime(this);
}

// server.dll:0x759770 (308 B)
void CGameSceneNode::SetLocalOrigin(const Vector& vecOrigin) {
    if (m_vecOrigin.m_vecValue != vecOrigin) {
        NetworkOrigin_Assign(m_vecOrigin, vecOrigin);

        int nChangeFlags = SCENE_NODE_ORIGIN_CHANGED;
        if (m_nHierarchyType == 0) {
            m_vecAbsOrigin = m_vecOrigin.m_vecValue;
            MatrixSetColumn(m_vecAbsOrigin, 3, NodeToWorld(this));
            nChangeFlags |= SCENE_NODE_ABS_UP_TO_DATE;
        }
        UpdateOwnerSimulationTime(this);
        InvalidateRecursive(nChangeFlags);
    }
}

// server.dll:0x759a60 (355 B)
void CGameSceneNode::SetLocalScale(float flScale) {
    if (m_flScale != flScale) {
        SetNetworkVar<CGameSceneNode_NetworkVar_m_flScale>(m_flScale, flScale);

        int nChangeFlags = SCENE_NODE_SCALE_CHANGED;
        if (m_nHierarchyType == 0) {
            m_flAbsScale = m_flScale;
            nChangeFlags |= SCENE_NODE_ABS_UP_TO_DATE;
            CopyLocalToWorld(this);
        }
        UpdateOwnerSimulationTime(this);
        InvalidateRecursive(nChangeFlags);
    }
}

// server.dll:0x759bd0 (717 B)
void CGameSceneNode::SetAbsOrigin(const Vector& vecOrigin) {
    if (GetAbsOrigin() == vecOrigin)
        return;

    if (m_bDebugAbsOriginChanges && LoggingSystem_IsChannelEnabled(LOG_ENTITY_SYSTEM, LS_WARNING))
        LoggingSystem_Log(LOG_ENTITY_SYSTEM, LS_WARNING, "%s:  %d:%f - %s origin changed ( %8.3f, %8.3f, %8.3f ) to ( %8.3f, %8.3f, %8.3f )\n", "SV",
                          gpGlobals->m_nTickCount, CurTime(), "SERVER", m_vecAbsOrigin.x, m_vecAbsOrigin.y, m_vecAbsOrigin.z, vecOrigin.x, vecOrigin.y,
                          vecOrigin.z);

    m_vecAbsOrigin = vecOrigin;
    MatrixSetColumn(vecOrigin, 3, NodeToWorld(this));

    Vector vecLocal;
    if (!m_pParent) {
        vecLocal = vecOrigin;
        vecLocal.z -= m_flZOffset;
    } else {
        CGameSceneNode* pParent = m_pParent;
        pParent->UpdateWorldSpace();
        Vector vecWorld = vecOrigin;
        vecWorld.z -= m_flZOffset;
        VectorITransform(vecWorld, NodeToWorld(pParent), vecLocal);
    }

    StoreLocalOrigin(this, vecLocal);
    InvalidateRecursive(SCENE_NODE_ORIGIN_CHANGED | SCENE_NODE_ABS_UP_TO_DATE);
}

// server.dll:0x75a100 (475 B)
void CGameSceneNode::SetAbsScale(float flScale) {
    if (fabsf(GetAbsScale() - flScale) > FLT_EPSILON) {
        int nChangeFlags = SCENE_NODE_SCALE_CHANGED;
        m_flAbsScale = flScale;
        if (m_nHierarchyType == 0) {
            nChangeFlags |= SCENE_NODE_ABS_UP_TO_DATE;
            SetNetworkVarFrom<CGameSceneNode_NetworkVar_m_flScale>(m_flScale, m_flAbsScale);
            CopyLocalToWorld(this);
        } else {
            SetNetworkVar<CGameSceneNode_NetworkVar_m_flScale>(m_flScale, flScale / m_pParent->GetAbsScale());
        }
        UpdateOwnerSimulationTime(this);
        InvalidateRecursive(nChangeFlags);
    }
}

// server.dll:0x75b350 (375 B)
void CGameSceneNode::ClearParentHandle() {
    if (m_hParent.m_hOwner.m_Index == CBaseHandle::INVALID_EHANDLE_INDEX && m_hParent.m_name.m_nHashCode == 0)
        return;

    UpdateWorldSpace();
    SetSceneNodeHandle(m_hParent, CBaseHandle::INVALID_EHANDLE_INDEX, 0);
    SetNetworkVar<CGameSceneNode_NetworkVar_m_hierarchyAttachName>(m_hierarchyAttachName.m_Index, 0u);

    // Keep the place in the world
    UpdateWorldSpace();
    SetNodeToParent(this, NodeToWorld(this));
    PreParentChanged(false);
    PostParentChanged(false);
}
