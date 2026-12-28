// src: RTTI .?AVCPropVRTrackedObject@@ slot 272; schema names of the two members it writes.
#define GAME_DLL
#include "source2/server_prop_vr_tracked_object.h"

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0

inline const Vector& GetAbsOrigin(const CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}

inline const QAngle& GetAbsAngles(const CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_angAbsRotation;
}

// server.dll:0x91fe80 (307 B)
void CPropVRTrackedObject::StorePhysicallyConstrainedTransform() {
    m_vPhysicallyConstrainedPosition = GetAbsOrigin(this);
    m_qPhysicallyConstrainedAngles = GetAbsAngles(this);
}
