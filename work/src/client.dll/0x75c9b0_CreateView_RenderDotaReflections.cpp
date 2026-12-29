// src: guess - registered as "Reflection" by client.dll:0x75cb20.
#include "source2/client_dota_scene_view_factories.h"
#include "source2/client_reflection_views.h"

void CreateView_RenderDotaReflections(ISceneView* context, CRenderAttributes* parent) {
    constexpr uint32_t kReflectionPipeline = 0xa1645e22;
    CreateReflectionView(context, parent, kReflectionPipeline);
}
