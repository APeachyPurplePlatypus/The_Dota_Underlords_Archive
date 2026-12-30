// src: str "CRagdollProp::Teleport( ) for ragdoll without root object\n" @ server.dll:0xf570f8;
//      vtable CRagdollProp slot 134 (0xf46448, 0xf46cf0, 0xf475f8);
//      public Source SDK 2013 game/server/physics_prop_ragdoll.cpp CRagdollProp::Teleport
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/server_entities.h"
#include "source2/ragdoll_shared.h"
#include "source2/mathlib_vecmat.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
void AngleMatrix(const QAngle& angles, matrix3x4_t& matrix);                             // src: server.dll:0xb88850
void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out); // src: server.dll:0xb8ad30
void MatrixAngles(const matrix3x4_t& matrix, QAngle& angles);                            // src: server.dll:0xb8c030
void MatrixInverseGeneral(const matrix3x4_t& in, matrix3x4_t& out);                      // src: server.dll:0xb8c8c0; not MatrixInvert (0xb8cb30)
void MatrixCopy(const matrix3x4_t& in, matrix3x4_t& out);                                // src: server.dll:0xb8c8a0
void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode);                            // src: server.dll:0x0b49a0

// src: public Source SDK CBaseEntity::EntityToWorldTransform; the transform lives in the scene node
inline const matrix3x4_t& EntityToWorldTransform(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return reinterpret_cast<const matrix3x4_t&>(pNode->m_mNodeToWorld);
}

// src: public Source SDK mathlib.h MatrixSetColumn / MatrixGetColumn
inline void MatrixSetColumn(const Vector& in, int column, matrix3x4_t& out) {
    out.m_flMatVal[0][column] = in.x;
    out.m_flMatVal[1][column] = in.y;
    out.m_flMatVal[2][column] = in.z;
}

inline void MatrixGetColumn(const matrix3x4_t& in, int column, Vector& out) {
    out.x = in.m_flMatVal[0][column];
    out.y = in.m_flMatVal[1][column];
    out.z = in.m_flMatVal[2][column];
}

// server.dll:0x8c2140 (495 B, 3 chunks: 0x8c2140, 0x8c21a1, 0x8c2316)
void CRagdollProp::Teleport(const Vector* newPosition, const QAngle* newAngles, const Vector* newVelocity) {
    if (!RagdollElementObject(m_ragdoll, 0)) {
        static int s_nWarnings = 0;
        if (s_nWarnings < 1) {
            ++s_nWarnings;
            Warning("CRagdollProp::Teleport( ) for ragdoll without root object\n");
        }
        return;
    }

    matrix3x4_t oldToEntity, newTransform, xform;
    MatrixInverseGeneral(EntityToWorldTransform(this), oldToEntity);
    MatrixCopy(EntityToWorldTransform(this), newTransform);
    if (newAngles) {
        AngleMatrix(*newAngles, newTransform);
    }
    if (newPosition) {
        MatrixSetColumn(*newPosition, 3, newTransform);
    }
    ConcatTransforms(newTransform, oldToEntity, xform);

    matrix3x4_t rootObjMat = RagdollElementObject(m_ragdoll, 0)->GetTransform();
    matrix3x4_t newRootMat;
    ConcatTransforms(xform, rootObjMat, newRootMat);

    QAngle angles;
    Vector origin;
    MatrixAngles(newRootMat, angles);
    MatrixGetColumn(newRootMat, 3, origin);
    CBaseAnimating::Teleport(&origin, &angles, newVelocity);

    for (int i = 1; i < m_ragdoll.list.m_Size; ++i) {
        if (RagdollElementObject(m_ragdoll, i)) {
            matrix3x4_t objMat = RagdollElementObject(m_ragdoll, i)->GetTransform();
            matrix3x4_t newObjMat;
            ConcatTransforms(xform, objMat, newObjMat);
            RagdollElementObject(m_ragdoll, i)->SetTransform(newObjMat);
        }
    }

    ActivateRagdoll();
}
