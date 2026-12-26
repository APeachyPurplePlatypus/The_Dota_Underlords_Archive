// src: schema C_DAC_Underlord::m_hScene; RTTI .?AVC_SceneEntity@@ (slot 205)
#include "include/w193_entity_lookup.h"
#include "source2/client_dac_underlord.h"
#include "source2/client_scene_entity.h"

// client.dll:0x631070
void C_DAC_Underlord::StopScene() {
    C_SceneEntity* pScene = static_cast<C_SceneEntity*>(EntityFromHandle(m_hScene));
    if (pScene) {
        pScene->StopClientOnlyScene();
        UTIL_Remove(EntityFromHandle(m_hScene));
        m_hScene = CBaseHandle();
    }
}
