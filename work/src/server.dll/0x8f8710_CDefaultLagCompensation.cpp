// src: RTTI (.?AVCDefaultLagCompensation@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x8f8710 (169 B);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CDefaultLagCompensation method (1 RVA / 169 B):
//   IsEntityInViewCone (0x8f8710, 169 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_default_lag_compensation.h"

// server.dll:0x8f8710 (169 B)
bool CDefaultLagCompensation::IsEntityInViewCone(CBaseEntity* pEntity) {
    Vector vForward;
    AngleVectors(m_angViewAngles, &vForward, nullptr, nullptr);
    float flRadius = (!pEntity->GetCollisionProp() ? 0.0f : pEntity->GetCollisionProp()->m_flRadius) + 10.0f;
    return Server_IsSphereInCone(pEntity->WorldSpaceCenter(), flRadius, m_vViewOrigin, vForward, 0.34202f, 0.93969f);
}
