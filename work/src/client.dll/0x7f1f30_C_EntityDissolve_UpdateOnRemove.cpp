// src: RTTI C_EntityDissolve, client.dll:0x7f1f30
// src: guess - UpdateOnRemove releases physics and glow state before base entity removal.
#include "source2/client_entity_dissolve.h"
#define CLIENT_DLL
#include "source2/client_glow_object_manager.h"

void C_EntityDissolve::UpdateOnRemove() {
    if (m_pMotionController) {
        const uint32_t nSubId = m_pEntity ? m_pEntity->m_nFlagsHigh : 0;
        auto* pWorld = g_pDissolvePhysicsWorldMgr->GetWorld(m_worldGroupId, nSubId);
        pWorld->m_pEnv->DestroyMotionController(m_pMotionController);
        m_pMotionController = nullptr;
    }

    if (m_bGlowRegistered) {
        const uint32_t hEntity = GetEntityRefEHandle(this).m_Index;
        if (g_pGlowObjectManager)
            g_pGlowObjectManager->UnregisterGlowObject(hEntity);
    }

    Dissolve_BaseEntityUpdateOnRemove(this);
}
