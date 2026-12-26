// src: RTTI .?AVCPhysThruster@@ slot 211; Source SDK game/server/physics... physobj/physforce CPhysThruster::OnActivate.
#include "source2/server_phys_force.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/mathlib_vecmat.h"
#include "source2/mathlib/vector_inlines.h"

void MatrixInverseGeneral(const matrix3x4_t& in, matrix3x4_t& out);                        // src: server.dll:0xb8c8c0; not MatrixInvert (0xb8cb30): the result is scaled
void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out);   // src: server.dll:0xb8ad30
void MatrixAngles(const matrix3x4_t& matrix, QAngle& angles);                              // src: server.dll:0xb8c030
void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0

// src: public Source SDK CBaseEntity::EntityToWorldTransform; the transform lives in the scene node
inline const matrix3x4_t& EntityToWorldTransform(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return reinterpret_cast<const matrix3x4_t&>(pNode->m_mNodeToWorld);
}

inline void MatrixGetColumn(const matrix3x4_t& in, int column, Vector& out) {
    out.x = in.m_flMatVal[0][column];
    out.y = in.m_flMatVal[1][column];
    out.z = in.m_flMatVal[2][column];
}

// src: public Source SDK baseentity.h HasSpawnFlags
inline bool HasSpawnFlags(const CBaseEntity* pEntity, uint32_t nFlags) { return (pEntity->m_spawnflags & nFlags) != 0; }

// server.dll:0x89f770 (313 B)
void CPhysThruster::OnActivate() {
    CBaseEntity* pAttached = EntityInstanceFromHandle(g_pEntityList, reinterpret_cast<const CBaseHandle&>(m_attachedObject));
    if (pAttached) {
        matrix3x4_t worldToAttached, thrusterToAttached;

        MatrixInverseGeneral(EntityToWorldTransform(pAttached), worldToAttached);
        ConcatTransforms(worldToAttached, EntityToWorldTransform(this), thrusterToAttached);
        MatrixGetColumn(thrusterToAttached, 3, m_localOrigin);

        if (HasSpawnFlags(this, SF_THRUST_LOCAL_ORIENTATION)) {
            QAngle angles;
            MatrixAngles(thrusterToAttached, angles);
            SetLocalAngles(angles);
        }

        // maintain the local relationship with this entity
        // it may move before the thruster is activated
        if (HasSpawnFlags(this, SF_THRUST_IGNORE_POS))
            m_localOrigin.Init();
    }
}
