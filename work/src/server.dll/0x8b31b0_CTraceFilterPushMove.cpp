// src: RTTI (.?AVCTraceFilterPushMove@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x8b31b0 (244 B);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CTraceFilterPushMove method (1 RVA / 244 B):
//   ShouldHitEntity (0x8b31b0, 244 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_trace_filter_push_move.h"

// forceinline: CBaseEntity::VPhysicsGetObject header inline expanded at both sites in server.dll:0x8b31b0
static __forceinline IPhysicsObjectPush* GetEntityPhysicsObject(CBaseEntity* pEntity) {
    CBodyComponentServer* pBody = pEntity->m_CBodyComponent;
    if (!pBody) {
        return nullptr;
    }
    CPhysSkeletonNodePush* pSkel = static_cast<CPhysSkeletonNodePush*>(pBody->m_pSceneNode->GetSkeletonForAnim());
    if (!pSkel) {
        return nullptr;
    }
    IPhysicsAggregatePush* pAgg = pSkel->m_modelState.m_pAggregate;
    if (!pAgg || pAgg->GetBodyCount() <= 0) {
        return nullptr;
    }
    return pAgg->GetBody(0);
}

// server.dll:0x8b31b0 (244 B)
bool CTraceFilterPushMove::ShouldHitEntity(CBaseEntity* pEntity) {
    if (Server_PushMoveShouldIgnore(m_pPusher, pEntity)) {
        return false;
    }
    if (pEntity->m_MoveType == 6) {
        if (GetEntityPhysicsObject(pEntity)) {
            if (GetEntityPhysicsObject(pEntity)->IsAsleep()) {
                return false;
            }
        }
    }
    return Server_TraceFilterSimpleShouldHit(this, pEntity);
}
