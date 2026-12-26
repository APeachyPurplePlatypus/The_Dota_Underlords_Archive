// src: public Source SDK game/server/util.cpp UTIL_ParentToWorldSpace and UTIL_WorldToParentSpace (the quaternion forms)
#define GAME_DLL
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/server_entities.h"
#include "source2/mathlib_vecmat.h"
#include "source2/game_vector_element_types.h"

void AngleMatrix(const QAngle& angles, matrix3x4_t& matrix);                             // src: server.dll:0xb88850
void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out); // src: server.dll:0xb8ad30
void MatrixInverseGeneral(const matrix3x4_t& in, matrix3x4_t& out);                      // src: server.dll:0xb8c8c0
void MatrixAngles(const matrix3x4_t& matrix, QAngle& angles);                            // src: server.dll:0xb8c030
void QuaternionAngles(const Quaternion& q, QAngle& angles);                              // src: server.dll:0xb8d110
extern const matrix3x4a_t g_matIdentity;                                                 // src: server.dll:0x1134bb0 guess: name

// src: server.dll:0x758100; guess: name; the transform of the attachment or bone with this name
void SceneNode_GetAttachTransform(CGameSceneNode* pNode, CBaseHandle attachName, matrix3x4a_t& matAttach);

inline CBaseEntity* GetParent(CBaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}

inline const matrix3x4_t& EntityToWorldTransform(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return *reinterpret_cast<const matrix3x4_t*>(pNode->m_mNodeToWorld);
}

inline matrix3x4a_t& GetParentToWorldTransform(CBaseEntity* pEntity, matrix3x4a_t& tempMatrix) {
    CGameSceneNode* pParentNode = GetParent(pEntity)->m_CBodyComponent->m_pSceneNode;
    if (pParentNode)
        SceneNode_GetAttachTransform(pParentNode, pEntity->m_pGameSceneNode->m_hierarchyAttachName, tempMatrix);
    else
        tempMatrix = g_matIdentity;
    return tempMatrix;
}

inline void MatrixSetColumn(const Vector& in, int column, matrix3x4_t& out) {
    out[0][column] = in.x;
    out[1][column] = in.y;
    out[2][column] = in.z;
}

inline void MatrixGetColumn(const matrix3x4_t& in, int column, Vector& out) {
    out.x = in[0][column];
    out.y = in[1][column];
    out.z = in[2][column];
}

inline void UTIL_ParentToWorldSpace(CBaseEntity* pEntity, Vector& vecPosition, QAngle& vecAngles) {
    if (pEntity == nullptr)
        return;

    // Construct the entity-to-parent matrix
    matrix3x4a_t matEntityToParent;
    AngleMatrix(vecAngles, matEntityToParent);
    MatrixSetColumn(vecPosition, 3, matEntityToParent);

    // Concatenate with the parent's transform
    matrix3x4a_t matScratch, matResult, matParentToWorld;
    if (GetParent(pEntity) != nullptr)
        matParentToWorld = GetParentToWorldTransform(pEntity, matScratch);
    else
        matParentToWorld = EntityToWorldTransform(pEntity);
    ConcatTransforms(matParentToWorld, matEntityToParent, matResult);

    MatrixGetColumn(matResult, 3, vecPosition);
    MatrixAngles(matResult, vecAngles);
}

inline void UTIL_WorldToParentSpace(CBaseEntity* pEntity, Vector& vecPosition, QAngle& vecAngles) {
    if (pEntity == nullptr)
        return;

    // Construct the entity-to-world matrix
    matrix3x4a_t matEntityToWorld;
    AngleMatrix(vecAngles, matEntityToWorld);
    MatrixSetColumn(vecPosition, 3, matEntityToWorld);

    matrix3x4a_t matParentToWorld, matWorldToParent, matResult;
    if (GetParent(pEntity) != nullptr)
        GetParentToWorldTransform(pEntity, matParentToWorld);
    else
        matParentToWorld = EntityToWorldTransform(pEntity);
    MatrixInverseGeneral(matParentToWorld, matWorldToParent);
    ConcatTransforms(matWorldToParent, matEntityToWorld, matResult);

    MatrixGetColumn(matResult, 3, vecPosition);
    MatrixAngles(matResult, vecAngles);
}

// server.dll:0x98c240 (346 B)
void UTIL_ParentToWorldSpace(CBaseEntity* pEntity, Vector& vecPosition, Quaternion& quat) {
    if (pEntity == nullptr)
        return;
    QAngle vecAngles;
    QuaternionAngles(quat, vecAngles);
    UTIL_ParentToWorldSpace(pEntity, vecPosition, vecAngles);
    AngleQuaternion(vecAngles, quat);
}

// server.dll:0x98c3a0 (327 B)
void UTIL_WorldToParentSpace(CBaseEntity* pEntity, Vector& vecPosition, Quaternion& quat) {
    if (pEntity == nullptr)
        return;
    QAngle vecAngles;
    QuaternionAngles(quat, vecAngles);
    UTIL_WorldToParentSpace(pEntity, vecPosition, vecAngles);
    AngleQuaternion(vecAngles, quat);
}
