// server.dll:0x3fcdf0, client.dll:0x2bdb80 (464 B, client with /DCLIENT_DLL): a skeleton leaves the list and the constraint
// table of the physics game system
// src: caller server.dll:0x787bf0 (physics aggregate of a skeleton destroyed); str "Cannot create hierarchy constraint between
//      %s and %s" in server.dll:0x3fd180, which fills the table. guess: names
#include "source2/server_physics_object.h"
#include "source2/physics_game_system.h"

void CPhysicsGameSystem::RemoveHierarchyConstraint(CSkeletonInstance* pSkeleton) {
    m_vecHierarchyUpdaters.FindAndRemove(pSkeleton);

    int i = m_mapHierarchyConstraints.Find(pSkeleton);
    if (!m_mapHierarchyConstraints.IsValidHandle(i))
        return;

    void* pConstraint = m_mapHierarchyConstraints.Element(i);
    if (pConstraint) {
        const CBaseEntity* pOwner = static_cast<const CBaseEntity*>(pSkeleton->m_pOwner);
        CUtlStringToken hWorldGroup;
        hWorldGroup.m_nHashCode = pOwner ? pOwner->m_worldGroupId : 0;
        PhysicsWorld_t* pWorldEntry = FindSpawnGroupWorld(hWorldGroup);
        IPhysicsSpawnGroupWorld* pWorld = pWorldEntry ? pWorldEntry->m_pWorld : nullptr;
        pWorld->DestroyConstraint(pConstraint);
    }
    m_mapHierarchyConstraints.RemoveAt(i);
}
