// src: guess - registered as "ReflectionStencil" by client.dll:0x75c960.
#include "source2/client_dota_scene_view_factories.h"
#include "source2/client_reflection_views.h"

void CreateView_RenderDotaReflectionStencils(ISceneView* context, CRenderAttributes* parent) {
    constexpr uint32_t kReflectionStencilPipeline = 0x12099382;
    CreateReflectionView(context, parent, kReflectionStencilPipeline);
}
