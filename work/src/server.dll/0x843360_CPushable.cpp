// src: RTTI (.?AVCPushable@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_pushable.h & server_breakable.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPushable methods (3 RVAs / 296 B):
//   ApplyDamageScales (0x843360, 68 B), CreateVPhysics (0x8447d0, 125 B),
//   VPhysicsCollision (0x844870, 103 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_pushable.h"

// server.dll:0x843360 (68 B)
void CPushable::ApplyDamageScales(CTakeDamageInfo& info) {
    info.m_flDamage = GetBreakableDamage(info, this);
    m_iPrevHealth = m_iHealth;
}

// server.dll:0x8447d0 (125 B)
bool CPushable::CreateVPhysics() {
    Server_PushableSetSolid(&m_Collision, 1, 4, 0);
    if (m_CBodyComponent) {
        void* pSkelRaw = m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim();
        if (pSkelRaw) {
            IPushablePhysGroup* pGroup = static_cast<CPushableAnimSkeletonView*>(pSkelRaw)->m_pPhysGroup;
            if (pGroup && pGroup->GetBodyCount() > 0) {
                IPushablePhysBody* pBody = pGroup->GetBody(0);
                if (pBody) {
                    pBody->SetMass(30.0f);
                }
            }
        }
    }
    return true;
}

// server.dll:0x844870 (103 B)
void CPushable::VPhysicsCollision(int index, gamevcollisionevent_t* pEvent) {
    CBaseEntity* pOther = pEvent->pEntities[!index];
    if (pOther->IsPlayer()) {
        CBaseEntity::VPhysicsCollision(index, pEvent);
    } else {
        BaseClass::VPhysicsCollision(index, pEvent);
    }
}
