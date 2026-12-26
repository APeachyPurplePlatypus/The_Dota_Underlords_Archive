// src: RTTI (.?AVC_Sprite@@ in client.dll, vtable slot 10); schema C_Sprite (work/include/source2/client_sprite.h)
// C_Sprite::UpdateOnRemove (client.dll:0x89c750, 249 B): link-time (/GL) with CRenderCallbackManager::Remove (0x2d2ee0).

#define CLIENT_DLL
#include "source2/client_beam.h"
#include "source2/client_render_callbacks.h"
#include "source2/client_sprite.h"
#include "source2/entity_spawner.h"

// client.dll:0x89c750 (249 B)
void C_Sprite_UpdateOnRemove(C_Sprite* pSelf) {
    CRenderComponent* pRender = pSelf->m_CRenderComponent;
    if (pRender && pSelf->m_pSpriteSceneObject) {
        UnregisterRenderCallback(pRender, pSelf->m_pSpriteSceneObject);
        pSelf->m_pSpriteSceneObject = nullptr;
    }
    if (pSelf->m_bGlowRegistered) {
        uint32_t hEntity = GetEntityRefEHandle(pSelf).m_Index;
        if (g_pBeamGlowManager) {
            g_pBeamGlowManager->UnregisterGlowObject(hEntity);
        }
    }
    Beam_BaseUpdateOnRemove(pSelf);
}
