// src: RTTI (.?AVCPhysicsGrab@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x96d8a0, 0x96d950 via work/include/source2/server_physics_grab.h);
//      reads tier1_containers.h read-only.
// Reconstructed Source 2 server CPhysicsGrab methods (2 RVAs / 267 B):
//   UpdateTarget (0x96d8a0, 162 B), Destroy (0x96d950, 105 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_physics_grab.h"

// server.dll:0x96d8a0 (162 B)
void CPhysicsGrab::UpdateTarget(const Vector& vPos) {
    if (!m_pBody) {
        return;
    }
    if (m_bClearAngularVelocity) {
        m_pBody->SetAngularVelocity(g_PhysGrabVecOrigin);
    }
    Vector vTmp;
    const Vector& vCur = m_pBody->GetAngularVelocity(&vTmp);
    Vector vDamped;
    vDamped.x = vCur.x * 0.98f;
    vDamped.y = vCur.y * 0.98f;
    vDamped.z = vCur.z * 0.98f;
    m_pBody->SetAngularVelocity(vDamped);
    m_pController->SetTargetPosition(vPos);
}

// server.dll:0x96d950 (105 B)
void CPhysicsGrab::Destroy(CPhysicsGrab* pSelf) {
    delete pSelf;
}
