#pragma once

#include "client_rendering_pipelines.h"
#include "render_attributes.h"
#include "scene_view.h"

// src: guess - client.dll:0x75c82f initializes these options for pipeline slot zero.
struct ReflectionViewOptions_t {
    int32_t width;
    int32_t height;
    int32_t layer;
    bool enabled = true;
};

class ISceneViewPipeline {
public:
    virtual void CreateView(ISceneView* context, const SceneViewParameters_t& view,
                            const ReflectionViewOptions_t& options, CRenderAttributes& attributes) = 0;
};

inline void InheritRenderAttributes(CRenderAttributes& attributes, CRenderAttributes* parent) {
    attributes.m_pAllocator = parent;
    attributes.m_Vec4Attrs.m_pOverflowTail = parent ? &parent->m_Vec4Attrs : nullptr;
    attributes.m_MatrixAttrs.m_pOverflowTail = parent ? &parent->m_MatrixAttrs : nullptr;
    attributes.m_ScalarAttrs.m_pOverflowTail = parent ? &parent->m_ScalarAttrs : nullptr;
    attributes.m_TextureAttrs.m_pOverflowTail = parent ? &parent->m_TextureAttrs : nullptr;
    attributes.m_BufferAttrs.m_pOverflowTail = parent ? &parent->m_BufferAttrs : nullptr;
    attributes.m_ResourceAttrs.m_pOverflowTail = parent ? &parent->m_ResourceAttrs : nullptr;
    attributes.m_PointerAttrs.m_pOverflowTail = parent ? &parent->m_PointerAttrs : nullptr;
    attributes.m_StringAttrs.m_pOverflowTail = parent ? &parent->m_StringAttrs : nullptr;
}

inline void CreateReflectionView(ISceneView* context, CRenderAttributes* parent, uint32_t pipelineID) {
    auto* pipeline = g_pPipelineSceneRegistry->FindPipeline(pipelineID);
    if (!pipeline)
        return;

    const auto& view = context->m_View;
    ReflectionViewOptions_t options;
    options.layer = 0;
    options.width = view.width;
    options.height = view.height;
    CRenderAttributes attributes;
    InheritRenderAttributes(attributes, parent);
    pipeline->CreateView(context, view, options, attributes);
}
