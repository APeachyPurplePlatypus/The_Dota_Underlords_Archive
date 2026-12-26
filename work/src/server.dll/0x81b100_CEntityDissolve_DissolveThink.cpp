// src: name from the data description of CEntityDissolve (server.dll:0x819d30); public Source SDK game/server/EntityDissolve.cpp
#define GAME_DLL
#include "source2/server_entity_dissolve.h"
#include "source2/networkvar.h"
#include "source2/server_collision_attribute_change.h"
#include "source2/server_local_player.h"
#include "source2/server_entity_take_damage.h"
#include "source2/server_think_context.h"
#include "source2/takedamageinfo_ctor_inlines.h"

enum { COLLISION_GROUP_DISSOLVING = 19 }; // public Source SDK const.h has this group; the number is this build's
enum { FL_TRANSRAGDOLL = 1 << 29 };       // public Source SDK const.h

void FUN_00b2b7e0(CGameEntitySystem* pEntitySystem, CEntityInstance* pEntity); // server.dll:0xb2b7e0
extern CGameEntitySystem* g_pGameEntitySystem;                                 // server.dll:0x12538a0

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

inline void UTIL_Remove(CBaseEntity* pEntity) { FUN_00b2b7e0(g_pGameEntitySystem, pEntity); }

inline CBaseEntity* GetMoveParent(const CBaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}

// guess: name; the model name of the skeleton
inline const char* GetEntityModelName(const CBaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode->GetSkeletonForAnim());
    return pSkeleton ? pSkeleton->m_modelState.m_ModelName.m_pString : nullptr;
}

// src: public Source SDK ToBasePlayer
inline CBasePlayer* ToBasePlayer(CBaseEntity* pEntity) {
    if (!pEntity)
        return nullptr;
    return pEntity->IsPlayer() ? static_cast<CBasePlayer*>(pEntity) : nullptr;
}

// src: public Source SDK game/server/util.cpp UTIL_PlayerByIndex
inline CBasePlayer* UTIL_PlayerByIndex(int nIndex) {
    if (nIndex < 1 || !gpGlobals || nIndex > gpGlobals->m_nMaxClients)
        return nullptr;
    return ToBasePlayer(FindWorldEntityByIndex(g_pWorldEntitySystem, nIndex));
}

inline void SetRenderColorA(CBaseModelEntity* pEntity, uint8_t a) {
    if (pEntity->m_clrRender[3] != a) {
        pEntity->NetworkStateChanged(offsetof(CBaseModelEntity, m_clrRender), -1, ChangeAccessorFieldPathIndex_t());
        pEntity->m_clrRender[3] = a;
    }
}

inline void DissolveSetNextThink(CBaseEntity* pEntity, float flTime) { EntitySetNextThink(pEntity, flTime, ThinkContextHash_t()); }

// server.dll:0x81b100 (1099 B)
void CEntityDissolve::DissolveThink() {
    CBaseAnimating* pTarget = GetMoveParent(this) ? GetMoveParent(this)->GetBaseAnimating() : nullptr;

    if (!GetEntityModelName(this) && !pTarget)
        return;

    if (!pTarget) {
        UTIL_Remove(this);
        return;
    }

    // Turn them into debris
    CollisionProp_SetCollisionGroup(&pTarget->m_Collision, COLLISION_GROUP_DISSOLVING);

    if (pTarget && (pTarget->m_fFlags & FL_TRANSRAGDOLL))
        SetRenderColorA(this, 0);

    float dt = CurTime() - m_flStartTime;

    if (dt < m_flFadeInStart) {
        DissolveSetNextThink(this, m_flStartTime + m_flFadeInStart);
        return;
    }

    // If we're done fading, then kill our target entity and us
    if (dt >= m_flFadeOutStart + m_flFadeOutLength) {
        // Necessary to cause it to do the appropriate death cleanup
        CBasePlayer* pPlayer = UTIL_PlayerByIndex(1);
        int iNoPhysicsForce = g_pGameRules->Damage_GetNoPhysicsForce();
        CTakeDamageInfo info(pPlayer, pPlayer, 10000.0f, iNoPhysicsForce | DMG_REMOVENORAGDOLL);
        pTarget->TakeDamage(info);

        if (pTarget != pPlayer)
            UTIL_Remove(pTarget);
        UTIL_Remove(this);
        return;
    }

    DissolveSetNextThink(this, CurTime() + gpGlobals->m_flTickInterval);
}
