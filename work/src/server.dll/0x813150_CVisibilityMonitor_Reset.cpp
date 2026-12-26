// src: RTTI (.?AVCVisibilityMonitor@@ in server.dll, COL off=0x0);
//      reads server_entities.h and gameeventmanager.h read-only.
// Reconstructed Source 2 server CVisibilityMonitor method (1 RVA / 98 B):
//   Reset (0x813150, 98 B).
// Recipe: game area, 14.29.30148 valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include "../../include/source2/server_visibility_monitor.h"

// server.dll:0x813150 (98 B)
void CVisibilityMonitor::Reset() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    m_vecLastEyePos.x = 0.0f;
    m_vecLastEyePos.y = 0.0f;
    m_vecLastEyePos.z = 0.0f;
    float flCurTime = !pGlobals ? 0.0f : pGlobals->GetCurTime();
    m_flNextUpdateTime = flCurTime + g_pVisMonitorIntervalConVar->m_fValue;
}
