// src: RTTI (.?AVCTemplateSceneViewFactory_RenderDotaReflectionStencils@@,
//            .?AVCTemplateSceneViewFactory_RenderDotaReflections@@,
//            .?AVCTemplateSceneViewFactory_RenderDotaRefractions@@ in client.dll:0x75c960, 0x75cb20, 0x75cd30)
// Reconstructed Dota reflection/refraction scene view factory Init methods.

#include "../../include/source2/client_dota_scene_view_factories.h"

int32_t CTemplateSceneViewFactory_RenderDotaReflectionStencils::Init() {
    if (!g_pSceneSystem) {
        return 1;
    }
    SceneViewFactoryCallbacks_t cb;
    cb.m_pfnDestroy = &DestroyView_RenderDotaCommon;
    cb.m_pfnCreate = &CreateView_RenderDotaReflectionStencils;
    g_pSceneSystem->InstallTemplateViewFactory("ReflectionStencil", &cb);
    return 0;
}

int32_t CTemplateSceneViewFactory_RenderDotaReflections::Init() {
    if (!g_pSceneSystem) {
        return 1;
    }
    SceneViewFactoryCallbacks_t cb;
    cb.m_pfnDestroy = &DestroyView_RenderDotaCommon;
    cb.m_pfnCreate = &CreateView_RenderDotaReflections;
    g_pSceneSystem->InstallTemplateViewFactory("Reflection", &cb);
    return 0;
}

int32_t CTemplateSceneViewFactory_RenderDotaRefractions::Init() {
    if (!g_pSceneSystem) {
        return 1;
    }
    SceneViewFactoryCallbacks_t cb;
    cb.m_pfnDestroy = &DestroyView_RenderDotaCommon;
    cb.m_pfnCreate = &CreateView_RenderDotaRefractions;
    g_pSceneSystem->InstallTemplateViewFactory("Refraction", &cb);
    return 0;
}
