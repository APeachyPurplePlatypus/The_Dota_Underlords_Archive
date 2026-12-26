// Link-time (/GL) group: client.dll:0x276e40 C_EnvSky::UpdateOnRemove (321 B) and 0x2d2ee0 CRenderCallbackManager::Remove,
// whose register use the caller knows (r11 stays live over the call) and whose object argument the link drops.
// src: RTTI vtable slot 10 of C_EnvSky; Source SDK name.
#define CLIENT_DLL
#include "source2/client_env_sky.h"
#include "source2/client_glow_object_manager.h"
#include "source2/interfaces/iscenesystem.h"
#include "source2/client_render_callbacks.h"

void C_EnvSky::UpdateOnRemove() {
    if (m_hRenderCallback) {
        UnregisterRenderCallback(GetRenderComponent(this), m_hRenderCallback);
        m_hRenderCallback = nullptr;
        g_pSceneSystem->DeleteSceneObject(m_pSkySceneObject);
        m_pSkySceneObject = nullptr;
    }
    if (m_bGlowRegistered) {
        uint32_t hEntity = GetEntityRefEHandle(this).m_Index;
        if (g_pGlowObjectManager)
            g_pGlowObjectManager->UnregisterGlowObject(hEntity);
    }
    C_BaseEntity::UpdateOnRemove();
}
