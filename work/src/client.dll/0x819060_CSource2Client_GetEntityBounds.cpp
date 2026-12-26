// src: RTTI .?AVCSource2Client@@, vtable client.dll:0xe82b28 slots 84 and 86; vec3_origin for an index without entity
#include "../../include/source2/client_entity_by_index.h"

extern CGameEntitySystem* g_pGameEntitySystem; // src: client.dll:0x111b040

void CollisionWorldSpaceAABB(CCollisionProperty* pCollision, Vector* pMins, Vector* pMaxs); // src: client.dll:0x735e70 guess: name

static inline C_BaseEntity* EntityOf(CEntityIndex nEntity) {
    return ClientEntityByIndex(&g_pGameEntitySystem->m_EntityList, nEntity);
}

// client.dll:0x818f10 (127 B)
float CSource2Client::GetEntityScale(CEntityIndex nEntity) {
    C_BaseEntity* pEntity = EntityOf(nEntity);
    if (!pEntity)
        return 1.0f;
    return pEntity->m_pGameSceneNode->GetAbsScale();
}

// client.dll:0x819060 (359 B)
bool CSource2Client::GetEntityBounds(CEntityIndex nEntity, Vector& vecMins, Vector& vecMaxs) {
    const CConcreteEntityList* pList = &g_pGameEntitySystem->m_EntityList;
    if (!ClientIdentityByIndex(pList, nEntity)) {
        vecMins = vec3_origin;
        vecMaxs = vec3_origin;
        return false;
    }
    C_BaseEntity* pEntity = ClientEntityByIndex(pList, nEntity);
    if (pEntity) {
        if (!pEntity->GetCollisionProp()) {
            vecMins = pEntity->m_pGameSceneNode->GetAbsOrigin();
            vecMaxs = vecMins;
        } else {
            CollisionWorldSpaceAABB(pEntity->GetCollisionProp(), &vecMins, &vecMaxs);
        }
    }
    return true;
}
