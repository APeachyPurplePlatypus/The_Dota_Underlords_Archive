// src: RTTI .?AVCItem@@ slot 264; str "Item %s fell out of level at %f,%f,%f"; public Source SDK game/server/item_world.cpp
//      CItem::CreateItemVPhysicsObject
#define GAME_DLL
#include "source2/server_collision_vphysics_init.h"
#include "source2/server_item_generic.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_usSolidFlags)

class CGameEntitySystem;
extern CGameEntitySystem* g_pGameEntitySystem;                                    // src: server.dll:0x12538a0
void Server_RemoveEntity(CGameEntitySystem* pEntitySystem, CBaseEntity* pEntity); // src: server.dll:0xb2b7e0
int UTIL_DropToFloor(CBaseEntity* pEntity); // src: server.dll:0x988bd0, public Source SDK util.cpp; reads the entity only
extern "C" __declspec(dllimport) void Warning(const char* pszFormat, ...); // imp:tier0.dll (server.dll:0xc4c5d0)

enum {
    SF_ITEM_START_CONSTRAINED = 1 << 0, // public Source SDK items.h
    FSOLID_NOT_STANDABLE = 1 << 0,      // guess: which flag of the public list is bit 0 here
    FSOLID_USE_TRIGGER_BOUNDS = 1 << 1,
    COLLISION_GROUP_ITEM = 14, // guess: name
};

template <class Changer, class Type>
static inline const Type& SetNetworkVarRef(Type& var, const Type& val) {
    if (var != val) {
        Changer::NetworkStateChanged(&var);
        var = val;
    }
    return var;
}

inline void CollisionProp_SetSolidFlags(CCollisionProperty* pCollision, uint8_t nFlags) {
    int nOldFlags = pCollision->m_usSolidFlags;
    SetNetworkVarRef<CCollisionProperty_NetworkVar_m_usSolidFlags>(pCollision->m_usSolidFlags, nFlags);
    if (nOldFlags == pCollision->m_usSolidFlags) {
        return;
    }
    if ((nOldFlags & FSOLID_USE_TRIGGER_BOUNDS) != (pCollision->m_usSolidFlags & FSOLID_USE_TRIGGER_BOUNDS)) {
        MarkSurroundingBoundsDirty(pCollision);
    }
}

inline void CollisionProp_AddSolidFlags(CCollisionProperty* pCollision, int nFlags) {
    CollisionProp_SetSolidFlags(pCollision, static_cast<uint8_t>(pCollision->m_usSolidFlags | nFlags));
}

// src: public Source SDK CBaseEntity::GetSolidFlags, asked through the virtual accessor
inline int GetSolidFlags(CBaseEntity* pEntity) {
    return !pEntity->GetCollisionProp() ? 0 : pEntity->GetCollisionProp()->m_usSolidFlags;
}

// src: public Source SDK CBaseEntity::HasSpawnFlags
inline bool HasSpawnFlags(const CBaseEntity* pEntity, uint32_t nFlags) { return (pEntity->m_spawnflags & nFlags) != 0; }

inline bool HasModel(CBaseEntity* pEntity) { // guess: name
    CSkeletonInstance* pSkeleton =
        static_cast<CSkeletonInstance*>(GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode->GetSkeletonForAnim());
    return pSkeleton && pSkeleton->m_modelState.m_hModel;
}

inline IPhysicsBody* VPhysicsGetObject(const CBaseEntity* pEntity) { // public Source SDK CBaseEntity::VPhysicsGetObject
    CBodyComponentServer* pBody = pEntity->m_CBodyComponent;
    CSkeletonInstance* pSkeleton = pBody ? static_cast<CSkeletonInstance*>(pBody->m_pSceneNode->GetSkeletonForAnim()) : nullptr;
    IPhysAggregateInstance* pPhysics =
        pSkeleton ? reinterpret_cast<IPhysAggregateInstance*>(pSkeleton->m_modelState.m_pVPhysicsAggregate) : nullptr;
    return pPhysics && pPhysics->GetPartCount() > 0 ? pPhysics->GetPart(0) : nullptr;
}

// server.dll:0x872d60 (632 B)
bool CItem::CreateItemVPhysicsObject() {
    int nSolidFlags = GetSolidFlags(this) | FSOLID_NOT_STANDABLE;
    if (!HasModel(this))
        return true;

    CollisionProp_SetSolidFlags(&m_Collision, static_cast<uint8_t>(nSolidFlags));
    int nMotionType = HasSpawnFlags(this, SF_ITEM_START_CONSTRAINED) ? MOTION_TYPE_KEYFRAMED : MOTION_TYPE_DYNAMIC;
    IPhysAggregateInstance* pPhysics =
        static_cast<IPhysAggregateInstance*>(CollisionProp_SetSolidParams(&m_Collision, nMotionType, COLLISION_GROUP_ITEM, false));

    if (!VPhysicsGetObject(this)) {
        CollisionProp_SetSolid(&m_Collision, SOLID_BBOX);
        pPhysics = CollisionProp_VPhysicsInitBBox(
            &m_Collision, MOTION_TYPE_KEYFRAMED, COLLISION_GROUP_ITEM, m_Collision.m_vecMins, m_Collision.m_vecMaxs);

        // If it's not physical, drop it to the floor
        if (UTIL_DropToFloor(this) == 0) {
            Warning("Item %s fell out of level at %f,%f,%f\n", m_pEntity->GetClassname(), m_pGameSceneNode->GetAbsOrigin().x,
                m_pGameSceneNode->GetAbsOrigin().y, m_pGameSceneNode->GetAbsOrigin().z);
            Server_RemoveEntity(g_pGameEntitySystem, this);
            return false;
        }
    }

    if (pPhysics && m_bPhysStartAsleep)
        pPhysics->PutToSleep();
    return true;
}
