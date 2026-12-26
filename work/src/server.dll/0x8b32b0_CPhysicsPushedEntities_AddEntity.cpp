// src: RTTI (.?AVCPhysicsPushedEntities@@ in server.dll); called from CPushBlockerEnum::EnumElement
//      (server.dll:0x8b46f0) with each pushable entity found by the pusher's partition enumeration.
// Reconstructed Source 2 server CPhysicsPushedEntities::AddEntity (server.dll:0x8b32b0, 342 B).
// Area: game | Canonical recipe: 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast.

#include "include/w175_physics_pushed.h"

// server.dll:0x8b32b0 (342 B)
void CPhysicsPushedEntities::AddEntity(CBaseEntity* ent) {
    int i = m_rgMoved.AddToTail();
    m_rgMoved[i].m_pEntity = ent;
    const Vector& vecAbsOrigin = ent->m_pGameSceneNode->GetAbsOrigin();
    VectorCopy(vecAbsOrigin, m_rgMoved[i].m_vecStartAbsOrigin);
}
