// src: RTTI .?AVCSource2Client@@, vtable client.dll:0xe82b28 slots 83 and 85; vec3_origin and vec3_angle for an index without entity
#include "../../include/source2/client_entity_by_index.h"

extern CGameEntitySystem* g_pGameEntitySystem; // src: client.dll:0x111b040
extern QAngle vec3_angle;                      // src: client.dll:0x111d0c0

static inline C_BaseEntity* EntityOf(CEntityIndex nEntity) {
    return ClientEntityByIndex(&g_pGameEntitySystem->m_EntityList, nEntity);
}

// client.dll:0x818e40 (199 B)
bool CSource2Client::GetEntityOrigin(CEntityIndex nEntity, Vector& vecOrigin) {
    const CConcreteEntityList* pList = &g_pGameEntitySystem->m_EntityList;
    if (ClientIdentityByIndex(pList, nEntity)) {
        C_BaseEntity* pEntity = ClientEntityByIndex(pList, nEntity);
        if (pEntity) {
            vecOrigin = pEntity->m_pGameSceneNode->GetAbsOrigin();
            return true;
        }
    }
    vecOrigin = vec3_origin;
    return false;
}

// client.dll:0x818f90 (195 B)
void CSource2Client::GetEntityAngles(CEntityIndex nEntity, QAngle& angles) {
    const CConcreteEntityList* pList = &g_pGameEntitySystem->m_EntityList;
    if (ClientIdentityByIndex(pList, nEntity)) {
        C_BaseEntity* pEntity = ClientEntityByIndex(pList, nEntity);
        if (pEntity) {
            angles = pEntity->m_pGameSceneNode->GetAbsAngles();
            return;
        }
    }
    angles = vec3_angle;
}

