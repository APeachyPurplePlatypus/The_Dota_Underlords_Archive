#pragma once
// src: RTTI (.?AVCTemplateSceneViewFactory_RenderDotaReflectionStencils@@,
//            .?AVCTemplateSceneViewFactory_RenderDotaReflections@@,
//            .?AVCTemplateSceneViewFactory_RenderDotaRefractions@@ in client.dll:0x75c960, 0x75cb20, 0x75cd30)
//      str ("ReflectionStencil", "Reflection", "Refraction" @ client.dll:0xe5c468/0xe5c4b8/0xe5c4c8)
// Canonical Source 2 Dota scene view factory header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

#include "post_connect_callback.h"
#include "interfaces/iscenesystem.h"

extern void CreateView_RenderDotaReflectionStencils(ISceneView* context, CRenderAttributes* parent); // src: client.dll:0x75c7f0
extern void CreateView_RenderDotaReflections(ISceneView* context, CRenderAttributes* parent);        // src: client.dll:0x75c9b0
extern void CreateView_RenderDotaRefractions(ISceneView* context, CRenderAttributes* parent);        // src: client.dll:0x75cb70
extern void InvokeView_RenderDotaCommon(SceneViewFactoryFn create, ISceneView* context, CRenderAttributes* parent);  // src: client.dll:0x778920

class CTemplateSceneViewFactory_RenderDotaReflectionStencils : public CPostConnectCallback {
public:
    CTemplateSceneViewFactory_RenderDotaReflectionStencils() : CPostConnectCallback(0) {} // expanded in the initialisers client.dll:0x3d020..0x3d080
    int32_t Init() override; // src: client.dll:0x75c960
};

class CTemplateSceneViewFactory_RenderDotaReflections : public CPostConnectCallback {
public:
    CTemplateSceneViewFactory_RenderDotaReflections() : CPostConnectCallback(0) {} // expanded in the initialisers client.dll:0x3d020..0x3d080
    int32_t Init() override; // src: client.dll:0x75cb20
};

class CTemplateSceneViewFactory_RenderDotaRefractions : public CPostConnectCallback {
public:
    CTemplateSceneViewFactory_RenderDotaRefractions() : CPostConnectCallback(0) {} // expanded in the initialisers client.dll:0x3d020..0x3d080
    int32_t Init() override; // src: client.dll:0x75cd30
};
