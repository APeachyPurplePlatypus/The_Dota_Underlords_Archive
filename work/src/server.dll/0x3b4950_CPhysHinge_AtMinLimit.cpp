// src: RTTI CPhysHinge; schema CPhysHinge::m_bAtMinLimit (+0x578)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- (area recipe flag)
// Real CPhysHinge and ChangeAccessorFieldPathIndex_t from work/include/source2 (server_phys_hinge.h,
// server_entities.h). The accessors are free functions only because the shared header is frozen.
// guess: names; the shipped code sets the networked bool and notifies when it changes.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_phys_hinge.h"

// server.dll:0x3b4950 (57 B)
void CPhysHinge_SetAtMinLimit(CPhysHinge* pHinge) {
    if (pHinge->m_bAtMinLimit != true) {
        pHinge->NetworkStateChanged(offsetof(CPhysHinge, m_bAtMinLimit), -1, ChangeAccessorFieldPathIndex_t());
        pHinge->m_bAtMinLimit = true;
    }
}

// server.dll:0x3b4990 (57 B)
void CPhysHinge_ClearAtMinLimit(CPhysHinge* pHinge) {
    if (pHinge->m_bAtMinLimit != false) {
        pHinge->NetworkStateChanged(offsetof(CPhysHinge, m_bAtMinLimit), -1, ChangeAccessorFieldPathIndex_t());
        pHinge->m_bAtMinLimit = false;
    }
}
