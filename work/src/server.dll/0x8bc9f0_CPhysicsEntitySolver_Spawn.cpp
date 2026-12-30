// src: RTTI (.?AVCPhysicsEntitySolver@@ in server.dll, primary vtable slot 7 -> 0x8bc9f0);
//      schema (work/schemas/server.dll.json: CPhysicsEntitySolver 0x460);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      public Source SDK game/server/physics.cpp CPhysicsEntitySolver::Spawn;
//      callees server.dll:0xb38060 (CEntityKeyValues::HasKey), 0xb38390 (CEntityKeyValues::RemoveKey),
//              0x7d94a0 (CBaseEntity::Spawn), 0x3a5ac0 (CBaseEntity::SetNextThink),
//              0x8cdac0 (PhysDisableEntityCollisions), 0x3dfcf0 (VPhysicsCollisionAttribute_t::operator=),
//              0x806970 (CollisionProp_UpdateAttribute), 0x789bc0 (Skeleton_SetCollisionAttribute),
//              0x40fa70 (CCollisionAttributeChange::Finish).
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_physics_entity_solver.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

void EntityKeyValues_RemoveKey(const CEntityKeyValues* pKV, uint32_t nKeyHash); // src: server.dll:0xb38390
void PhysDisableEntityCollisions(CBaseEntity* pEntity0, CBaseEntity* pEntity1); // src: server.dll:0x8cdac0

enum {
    COLLISION_GROUP_DEFAULT = 4, // public Source SDK const.h
    COLLISION_GROUP_DEBRIS = 5,  // public Source SDK const.h
};

static inline int Entity_GetCollisionGroup(CBaseEntity* pEntity) {
    if (!pEntity->GetCollisionProp()) {
        return COLLISION_GROUP_DEFAULT;
    }
    return static_cast<int>(pEntity->GetCollisionProp()->m_CollisionGroup);
}

// server.dll:0x8bc9f0 (1011 B)
void CPhysicsEntitySolver::Spawn(const CEntityKeyValues* pKeyValues) {
    if (pKeyValues->HasKey(0xb20e433du)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        EntityKeyValues_RemoveKey(pKeyValues, 0xb20e433du);
    }
    if (pKeyValues->HasKey(0x158de25fu)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        EntityKeyValues_RemoveKey(pKeyValues, 0x158de25fu);
    }
    CBaseEntity::Spawn(pKeyValues);

    SetNextThink(CurTime() + m_separationDuration, CUtlStringToken());

    PhysDisableEntityCollisions(
        EntityInstanceFromHandle(g_pEntityList, m_hMovingEntity),
        EntityInstanceFromHandle(g_pEntityList, m_hPhysicsBlocker));

    m_savedCollisionGroup = Entity_GetCollisionGroup(EntityInstanceFromHandle(g_pEntityList, m_hPhysicsBlocker));

    if (EntityInstanceFromHandle(g_pEntityList, m_hPhysicsBlocker)->GetCollisionProp()) {
        m_savedInteractsAsMask =
            EntityInstanceFromHandle(g_pEntityList, m_hPhysicsBlocker)->GetCollisionProp()->m_collisionAttribute.m_nInteractsAs.m_Value;
        CollisionProp_SetCollisionGroup(
            EntityInstanceFromHandle(g_pEntityList, m_hPhysicsBlocker)->GetCollisionProp(),
            COLLISION_GROUP_DEBRIS);
    }
}
