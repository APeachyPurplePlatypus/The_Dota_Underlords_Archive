// server.dll:0x3fe120 (276 B): the console line for a skeleton that is added to or taken from the physics updaters
// src: str "%s skel=%p agg=%p[%d] %s\n", "Remove updater ", "Install updater " (callers server.dll:0x787bf0, 0x7877c0);
//      console variables phys_log_updaters (dyninit 0x57640), phys_log_updaters_include (0x575c0), phys_log_updaters_exclude (0x57600)
#include "source2/server_physics_object.h"
#include "source2/physics_game_system.h"
#include "source2/studio_hdr.h"

extern ConVar phys_log_updaters;         // src: server.dll:0x1279560
extern ConVar phys_log_updaters_include; // src: server.dll:0x1279440
extern ConVar phys_log_updaters_exclude; // src: server.dll:0x12794d0

const char* FindListedWord(const char* pszName, const char* pszList); // src: server.dll:0x3fdfc0

inline const char* GetSkeletonModelName(const CSkeletonInstance* pSkeleton) { // guess: name; m_hModel is a resource handle
    CModel** ppModel = static_cast<CModel**>(pSkeleton->m_modelState.m_hModel);
    CModel* pModel = ppModel ? *ppModel : nullptr;
    return pModel ? pModel->pszName() : "NULL";
}

inline IPhysicsObjectAggregate* GetPhysicsAggregate(const CSkeletonInstance* pSkeleton) { // guess: name
    return reinterpret_cast<IPhysicsObjectAggregate*>(pSkeleton->m_modelState.m_pVPhysicsAggregate);
}

void CPhysicsGameSystem::LogUpdater(const char* pszAction, const CSkeletonInstance* pSkeleton) {
    if (!phys_log_updaters.GetInt())
        return;

    const char* pszModelName = GetSkeletonModelName(pSkeleton);
    if (!FindListedWord(pszModelName, phys_log_updaters_include.GetString()) &&
        FindListedWord(pszModelName, phys_log_updaters_exclude.GetString()))
        return;

    int nBodyCount = 0;
    if (GetPhysicsAggregate(pSkeleton))
        nBodyCount = GetPhysicsAggregate(pSkeleton)->GetBodyCount();
    Msg("%s skel=%p agg=%p[%d] %s\n", pszAction, pSkeleton, GetPhysicsAggregate(pSkeleton), nBodyCount, pszModelName);
}
