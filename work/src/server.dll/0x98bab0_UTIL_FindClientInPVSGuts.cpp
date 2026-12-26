// src: public Source SDK game/server/util.cpp UTIL_FindClientInPVSGuts and CCheckClient; ConVar "sv_strict_notarget".
#include "source2/server_check_client.h"
#include "source2/navlib_volumes.h"

// src: public Source SDK mathlib.h
inline float fpmin(float a, float b) { return (a < b) ? a : b; }
inline float fpmax(float a, float b) { return (a > b) ? a : b; }

#define FL_NOTARGET (1 << 15) // public Source SDK const.h

extern ConVar* sv_strict_notarget;   // src: server.dll:0x128d828

// src: server.dll:0x721740; public Source SDK collisionproperty.h CCollisionProperty::WorldSpaceAABB
void CollisionProp_WorldSpaceAABB(CCollisionProperty* pCollision, Vector* pVecMins, Vector* pVecMaxs);

// server.dll:0x98bab0 (526 B)
CBaseEntity* UTIL_FindClientInPVSGuts(CBaseEntity* pEntity, const vis_info_t& pvs) {
    CBaseEntity* pPlayerEntity = EntityInstanceFromHandle(g_pEntityList, g_pCheckClient->m_hClient);
    if (!pPlayerEntity)
        return nullptr;

    if ((pPlayerEntity->m_fFlags & FL_NOTARGET) && sv_strict_notarget->m_nValue)
        return nullptr;

    // if current entity can't possibly see the check entity, return 0
    if (pEntity) {
        AABB_t bounds;
        if (!pEntity->GetCollisionProp()) {
            bounds.m_vMinBounds = pEntity->m_pGameSceneNode->GetAbsOrigin();
            bounds.m_vMaxBounds = bounds.m_vMinBounds;
        } else {
            CollisionProp_WorldSpaceAABB(pEntity->GetCollisionProp(), &bounds.m_vMinBounds, &bounds.m_vMaxBounds);
        }

        // A box around the eyes, cut to the bounds of the entity
        Vector view = pEntity->EyePosition();
        AABB_t box;
        box.m_vMinBounds.x = fpmax(view.x - 16.0f, bounds.m_vMinBounds.x);
        box.m_vMinBounds.y = fpmax(view.y - 16.0f, bounds.m_vMinBounds.y);
        box.m_vMinBounds.z = fpmax(view.z - 16.0f, bounds.m_vMinBounds.z);
        box.m_vMaxBounds.x = fpmin(view.x + 16.0f, bounds.m_vMaxBounds.x);
        box.m_vMaxBounds.y = fpmin(view.y + 16.0f, bounds.m_vMaxBounds.y);
        box.m_vMaxBounds.z = fpmin(view.z + 16.0f, bounds.m_vMaxBounds.z);

        if (g_pWorldSpawnGroupMgr->GetDefaultSpawnGroupHandle() != pvs.m_nWorldId)
            return nullptr;
        uint32_t nWorldId = g_pWorldSpawnGroupMgr->GetDefaultSpawnGroupHandle();
        if (!g_pPVSManager->CheckBoxInPVS(nWorldId, box.m_vMinBounds, box.m_vMaxBounds, pvs))
            return nullptr;
    }

    // might be able to see it
    return pPlayerEntity;
}
