// src: public Source SDK game/server/util.cpp UTIL_EntitiesInPVS.
#include "source2/server_entity_iteration.h"
#include "source2/server_pvs_manager.h"

#define MAX_PVS_BYTES 0x200 // guess: name (public Source SDK: MAX_MAP_CLUSTERS/8)

// src: server.dll:0x806340; public Source SDK collisionproperty.h CCollisionProperty::WorldSpaceSurroundingBounds
void CollisionProp_WorldSpaceSurroundingBounds(CCollisionProperty* pCollision, Vector* pVecMins, Vector* pVecMaxs);

// guess: name. The bounds of an entity, its origin when it has no collision property.
inline void GetSurroundingBounds(CBaseEntity* pEntity, Vector* pVecMins, Vector* pVecMaxs) {
    if (!pEntity->GetCollisionProp()) {
        *pVecMins = pEntity->m_pGameSceneNode->GetAbsOrigin();
        *pVecMaxs = *pVecMins;
    } else {
        CollisionProp_WorldSpaceSurroundingBounds(pEntity->GetCollisionProp(), pVecMins, pVecMaxs);
    }
}

// server.dll:0x98bcc0 (898 B)
CBaseEntity* UTIL_EntitiesInPVS(CBaseEntity* pPVSEntity, CBaseEntity* pStartingEntity) {
    Vector org;
    static uint8_t pvs[MAX_PVS_BYTES];
    static vis_info_t pvsInfo(pvs, sizeof(pvs));
    static Vector lastOrg(0, 0, 0);

    if (!pPVSEntity)
        return nullptr;

    if (!pStartingEntity) {
        org = pPVSEntity->EyePosition();
        int clusterIndex = g_pPVSManager->GetClusterForOrigin(g_pWorldSpawnGroupMgr->GetDefaultSpawnGroupHandle(), org);
        g_pPVSManager->GetPVSInfoForCluster(g_pWorldSpawnGroupMgr->GetDefaultSpawnGroupHandle(), clusterIndex, &pvsInfo);
    }

    for (CBaseEntity* pEntity = NextEnt(pStartingEntity); pEntity; pEntity = NextEnt(pEntity)) {
        CBaseEntity* pParent = pEntity->GetRootMoveParent();

        Vector vecSurroundMins, vecSurroundMaxs;
        GetSurroundingBounds(pParent, &vecSurroundMins, &vecSurroundMaxs);
        if (!g_pPVSManager->CheckBoxInPVS(g_pWorldSpawnGroupMgr->GetDefaultSpawnGroupHandle(), vecSurroundMins, vecSurroundMaxs, pvsInfo))
            continue;

        return pEntity;
    }

    return nullptr;
}
