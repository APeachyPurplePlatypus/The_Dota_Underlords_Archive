// src: public Source SDK game/server/baseentity.cpp (BuildTeleportList_r, the list step of CBaseEntity::Teleport)
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/tier1/utlvector.h"

void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0

struct TeleportListEntry_t {
    CBaseEntity* pEntity;
    Vector prevAbsOrigin;
    QAngle prevAbsAngles;
};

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

// server.dll:0x7da9b0 (420 B)
void BuildTeleportList_r(CBaseEntity* pTeleport, CUtlVector<TeleportListEntry_t>& teleportList) {
    TeleportListEntry_t entry;
    entry.pEntity = pTeleport;
    entry.prevAbsOrigin = GetAbsOrigin(pTeleport);
    entry.prevAbsAngles = GetAbsAngles(pTeleport);
    teleportList.AddToTail(entry);

    for (CBaseEntity* pList = pTeleport->FirstMoveChild(); pList; pList = pList->NextMovePeer())
        BuildTeleportList_r(pList, teleportList);
}
