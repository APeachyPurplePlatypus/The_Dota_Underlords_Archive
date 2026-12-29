// src: str "ent_grab: found %s @{%g,%g,%g}\n", "ent_grab: this body is already grabbed\n" (caller server.dll:0x3ef1cd);
//      server.dll:0x3ee6a0 (693 B) / client.dll:0x2ae810 (693 B); destructor server.dll:0x3eeb20.
//      Constructs a physics grab helper binding an anchor body and spherical joint to a traced rigid body.
// Area: game | Canonical recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#include "source2/server_gamemovement.h"
#include "source2/logic_measure_movement.h"
#include "source2/physics_game_system.h"
#include "source2/phys_revolute_joint.h"

static inline IPhysicsJointWorld* GetWorldForHandle(const CBaseHandle& hEntity) {
    CBaseEntity* pEntity = EntityFromHandle(hEntity);
    if (!pEntity) {
        return nullptr;
    }
    uint32_t hSpawnGroup = pEntity->m_pEntity ? pEntity->m_pEntity->m_nFlagsHigh : 0u;
    return reinterpret_cast<IPhysicsJointWorld*>(
        g_pPhysicsGameSystem->GetWorld(pEntity->m_worldGroupId, hSpawnGroup)->m_pWorld);
}

// src: guess - physics grab controller object allocated (0x28 B) by ent_grab (server.dll:0x3ef31a)
class CEntGrabber {
public:
    CEntGrabber(CBaseHandle hPlayer, const CGameTrace& tr, bool bKeepSleeping);

    uint32_t m_hPlayer;               // +0x00
    float m_flGrabDistance;           // +0x04
    IPhysicsJointBody* m_pAnchorBody; // +0x08
    IPhysicsJointBody* m_pTargetBody; // +0x10
    void* m_pJoint;                   // +0x18
    bool m_bModifiedSleep;            // +0x20
    bool m_bKeepSleeping;             // +0x21
};
static_assert(sizeof(CEntGrabber) == 0x28, "CEntGrabber size");

// server.dll:0x3ee6a0 (693 B) / client.dll:0x2ae810 (693 B)
CEntGrabber::CEntGrabber(CBaseHandle hPlayer, const CGameTrace& tr, bool bKeepSleeping) {
    m_bKeepSleeping = bKeepSleeping;
    m_bModifiedSleep = false;
    m_hPlayer = hPlayer.m_Index;
    m_flGrabDistance = (tr.m_vEndPos - tr.m_vStartPos).Length();

    IPhysicsJointWorld* pWorld = GetWorldForHandle(hPlayer);
    m_pAnchorBody = pWorld->CreateBody();
    m_pAnchorBody->SetMotionType(1);
    m_pAnchorBody->SetTargetPosition(tr.m_vEndPos);

    m_pTargetBody = static_cast<IPhysicsJointBody*>(tr.m_hBody);
    m_pJoint = nullptr;

    if (IPhysicsJointWorld* pJointWorld = GetWorldForHandle(reinterpret_cast<const CBaseHandle&>(m_hPlayer))) {
        PhysSphericalJointDesc_t desc(m_pAnchorBody, m_pTargetBody, tr.m_vEndPos);
        m_pJoint = pJointWorld->AddSphericalJoint(desc);
    }

    if (!bKeepSleeping) {
        m_pTargetBody->SetSleepThreshold(0.001f);
        m_bModifiedSleep = true;
    }
}
