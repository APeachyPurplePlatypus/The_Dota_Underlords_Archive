#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/model_state_physics.h"
#include "source2/physics_game_system.h"
#include "source2/physics_hierarchy_joint.h"

// server.dll:0x3fd660 (418 B), called by 0x78c1e0
void CPhysicsGameSystem::MoveHierarchyConstraint(CSkeletonInstance* pSkeleton, bool bTeleport) {
    int i = m_mapHierarchyConstraints.Find(pSkeleton);
    if (i == m_mapHierarchyConstraints.InvalidHandle())
        return;

    IPhysicsHierarchyJoint* pJoint = static_cast<IPhysicsHierarchyJoint*>(m_mapHierarchyConstraints.Element(i));
    if (!pJoint)
        return;
    CPhysicsJointAccess access(pJoint);
    if (!access.GetJoint())
        return;

    pJoint->ReadFrames();
    pJoint->SetEnabled(true);
    if (bTeleport && !pSkeleton->m_bUnnamedFlag3B2_4) {
        pSkeleton->m_bUnnamedFlag3B2_4 = true;
        m_vecHierarchyUpdaters.AddToTail(pSkeleton);
    }
}
