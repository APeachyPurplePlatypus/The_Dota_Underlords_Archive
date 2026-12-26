// src: RTTI (.?AVCTriggerDetectExplosion@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_trigger_detect_explosion.h);
//      reads server_trigger.h read-only.
// Reconstructed Source 2 server CTriggerDetectExplosion methods (2 RVAs / 178 B):
//   UpdateOnRemove (0x986d70, 86 B)
//   Spawn          (0x986d10, 92 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_trigger_detect_explosion.h"

// forceinline: CEventDispatcher unregister helper expanded inline inside UpdateOnRemove (server.dll:0x986d70)
static __forceinline void UnregisterExplosionListener(CTriggerDetectExplosion* pSelf) {
    CExplosionEventCallback cb;
    cb.m_pfnMethod = &Server_DetectExplosionOnEvent;
    cb.m_pTarget = Server_DetectExplosionGetTarget(pSelf);
    g_pExplosionEventDispatcher->RemoveListener(static_cast<IExplosionEventSubscriber*>(pSelf), &cb, g_pExplosionEventId);
}

// server.dll:0x986d70 (86 B)
void CTriggerDetectExplosion::UpdateOnRemove() {
    UnregisterExplosionListener(this);
    Server_DetectExplosionBaseUpdateOnRemove(this);
}

// server.dll:0x986d10 (92 B)
void CTriggerDetectExplosion::Spawn() {
    Server_DetectExplosionBaseSpawn(this);
    CExplosionEventCallback cb;
    cb.m_pfnMethod = &Server_DetectExplosionOnEvent;
    cb.m_pTarget = Server_DetectExplosionGetTarget(this);
    g_pExplosionEventDispatcher->AddListener(static_cast<IExplosionEventSubscriber*>(this), &cb, g_pExplosionEventId, 0);
}
