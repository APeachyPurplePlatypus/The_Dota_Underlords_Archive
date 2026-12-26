// src: RTTI .?AVC_FuncCombineBarrier@@ (client.dll vtable 0xd9be20, slot 10)
// Reconstructed Source 2 client C_FuncCombineBarrier method:
//   UpdateOnRemove (0x7f7070, 224 B; Source SDK name).

#include "../../include/source2/client_func_combine_barrier.h"
#define CLIENT_DLL
#include "../../include/source2/entity_spawner.h"

// client.dll:0x7f7070 (224 B)
void C_FuncCombineBarrier::UpdateOnRemove() {
    if (m_pSceneObject) {
        g_pBarrierPhysicsWorldMgr->GetWorld(m_worldGroupId, m_pEntity ? m_pEntity->m_nFlagsHigh : 0)->m_pWorld->DestroyObject(m_pSceneObject);
        m_pSceneObject = nullptr;
    }
    if (m_nAmbientEffect.m_Data != 0xffffffff) {
        g_pBarrierParticleMgr->DestroyParticleEffect(m_nAmbientEffect, false);
        m_nAmbientEffect.m_Data = 0xffffffff;
    }
    if (m_bGlowRegistered) {
        uint32_t hEntity = GetEntityRefEHandle(this).m_Index;
        if (g_pBarrierGlowManager) {
            g_pBarrierGlowManager->UnregisterGlowObject(hEntity);
        }
    }
    FuncCombineBarrier_BaseUpdateOnRemove(this);
}
