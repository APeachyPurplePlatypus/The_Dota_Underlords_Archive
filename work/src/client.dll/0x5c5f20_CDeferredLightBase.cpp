// src: RTTI (.?AVCDeferredLightBase@@ in client.dll:0x5c5f20)
// Reconstructed CDeferredLightBase::~CDeferredLightBase.

#include "../../include/source2/client_deferred_light_base.h"

CDeferredLightBase::~CDeferredLightBase() {
    if (m_pSceneLightObject) {
        g_pSceneSystem->DeleteSceneObject(m_pSceneLightObject);
    }
    m_pSceneLightObject = nullptr;
}
