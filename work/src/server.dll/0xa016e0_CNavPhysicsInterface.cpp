// src: RTTI (.?AVCNavPhysicsInterface@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0xa016e0 via work/include/source2/server_nav_physics_interface.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CNavPhysicsInterface engine methods (1 RVA / 174 B):
//   GetEntityWorldBounds (0xa016e0, 174 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_nav_physics_interface.h"

// server.dll:0xa016e0 (174 B)
void CNavPhysicsInterface::GetEntityWorldBounds(CBaseEntity* pEntity, Vector* pMins, Vector* pMaxs) {
    if (!pMins || !pMaxs) {
        return;
    }
    if (!pEntity->GetCollisionProp()) {
        CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
        pNode->UpdateWorldSpace();
        pMins->x = pNode->m_vecAbsOrigin.x;
        pMins->y = pNode->m_vecAbsOrigin.y;
        pMins->z = pNode->m_vecAbsOrigin.z;
        pMaxs->x = pMins->x;
        pMaxs->y = pMins->y;
        pMaxs->z = pMins->z;
        return;
    }
    Server_NavPhysWorldSpaceBounds(pEntity->GetCollisionProp(), pMins, pMaxs);
}
