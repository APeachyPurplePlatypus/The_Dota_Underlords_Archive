// src: RTTI .?AVCDeferredLightObjectDesc@@ (vtable client.dll:0xe1aac0 slot 14)
// Link-time build (/GL): the load of g_pSceneSystem moves above the vptr store.
#include "source2/client_deferred_light_object.h"

// client.dll:0x5c5680 (287 B)
CSceneObject* CDeferredLightObjectDesc::CreateObject() {
    if (!m_pShaderBinding)
        m_pShaderBinding = g_pSceneSystem->GetStaticShaderBinding(4, 2);
    return new CDeferredLightObject();
}
