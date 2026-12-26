// src: public Source SDK game/server/triggers.cpp CTriggerHurt::RadiationThink, util.cpp UTIL_FindClientInPVS,
//      collisionproperty.cpp CCollisionProperty::CalcDistanceFromPoint, player.h NotifyNearbyRadiationSource.
#include "source2/server_check_client.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_trigger_hurt.h"

// src: server.dll:0x806340; public Source SDK collisionproperty.h CCollisionProperty::WorldSpaceSurroundingBounds
void CollisionProp_WorldSpaceSurroundingBounds(CCollisionProperty* pCollision, Vector* pVecMins, Vector* pVecMaxs);
// src: server.dll:0x44f890; public Source SDK collisionproperty.h CCollisionProperty::WorldToCollisionSpace
const Vector& CollisionProp_WorldToCollisionSpace(const CCollisionProperty* pCollision, const Vector& in, Vector* pResult);
// src: server.dll:0xb89740; public Source SDK collisionutils.h
void CalcClosestPointOnAABB(const Vector& mins, const Vector& maxs, const Vector& point, Vector& closestOut);

inline CBaseEntity* UTIL_FindClientInPVS(const Vector& vecBoxMins, const Vector& vecBoxMaxs) {
    CBaseEntity* pEnt = EntityInstanceFromHandle(g_pEntityList, g_pCheckClient->m_hClient);
    if (!pEnt)
        return nullptr;

    uint32_t nWorldId = g_pWorldSpawnGroupMgr->GetDefaultSpawnGroupHandle();
    if (nWorldId != g_pCheckClient->m_ClientPVS.m_nWorldId)
        return nullptr;
    if (!g_pPVSManager->CheckBoxInPVS(nWorldId, vecBoxMins, vecBoxMaxs, g_pCheckClient->m_ClientPVS))
        return nullptr;

    return pEnt;
}

inline float CalcDistanceFromPoint(const CCollisionProperty* pCollision, const Vector& vecWorldPt) {
    // First, transform the point into the space of the OBB
    Vector vecLocalPt, vecLocalClamped;
    CollisionProp_WorldToCollisionSpace(pCollision, vecWorldPt, &vecLocalPt);
    CalcClosestPointOnAABB(pCollision->m_vecMins, pCollision->m_vecMaxs, vecLocalPt, vecLocalClamped);
    return (vecLocalPt - vecLocalClamped).Length() * static_cast<CBaseEntity*>(pCollision->m_pOuter)->m_pGameSceneNode->GetAbsScale();
}

inline void NotifyNearbyRadiationSource(CBasePlayer* pPlayer, float flRange) {
    // if player's current geiger counter range is larger than range to this trigger hurt, reset player's
    // geiger counter range
    if (pPlayer->m_flgeigerRange >= flRange)
        pPlayer->m_flgeigerRange = flRange;
}

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// server.dll:0x971820 (588 B)
void CTriggerHurt::RadiationThink() {
    // check to see if a player is in pvs
    // if not, continue
    Vector vecSurroundMins, vecSurroundMaxs;
    CollisionProp_WorldSpaceSurroundingBounds(&m_Collision, &vecSurroundMins, &vecSurroundMaxs);
    CBasePlayer* pPlayer = static_cast<CBasePlayer*>(UTIL_FindClientInPVS(vecSurroundMins, vecSurroundMaxs));

    if (pPlayer) {
        // get range to player;
        float flRange = CalcDistanceFromPoint(&m_Collision, pPlayer->WorldSpaceCenter());
        flRange *= 3.0f;
        NotifyNearbyRadiationSource(pPlayer, flRange);
    }

    float dt = CurTime() - m_flLastDmgTime;
    if (dt >= 0.5f)
        HurtAllTouchers(dt);

    SetNextThink(CurTime() + 0.25f, nullptr);
}
