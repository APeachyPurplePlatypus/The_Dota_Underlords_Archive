// src: RTTI .?AVC_DAC_Underlord@@ (client.dll vtable slot 10).
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w193_entity_lookup.h"
#include "../../include/source2/client_dac_underlord.h"
#include "../../include/source2/interfaces/iscenesystem.h"

// client.dll:0x62f890 (251 B)
void C_DAC_Underlord::UpdateOnRemove() {
    if (m_pEyeOcclusionSceneObject) {
        g_pSceneSystem->DeleteSceneObject(m_pEyeOcclusionSceneObject);
        m_pEyeOcclusionSceneObject = nullptr;
    }
    BaseUpdateOnRemove();
    CleanupParticles();
    if (C_BaseEntity* pScene = EntityFromHandle(m_hScene)) {
        reinterpret_cast<IUnderlordSceneEntity*>(pScene)->StopScene();
        UTIL_Remove(EntityFromHandle(m_hScene));
        m_hScene.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
    }
}
