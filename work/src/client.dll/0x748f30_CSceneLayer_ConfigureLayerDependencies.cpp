#include "source2/scene_layer.h"

// src: guess - client.dll:0x748f30 links scene layers and binds the supplied buffer and default texture.
void CSceneLayer::ConfigureLayerDependencies(
    CSceneLayer* pParentLayer,
    CSceneLayer* pFirstDependency,
    CSceneLayer* pSecondDependency,
    void* pBuffer)
{
    constexpr int kBufferStartOffset = 0;
    constexpr int kDefaultResourceIndex = 0;
    constexpr uint64_t kHasDependencies = 0x400000ull;
    constexpr uint32_t kBufferToken = 0xbe07894du;
    constexpr uint32_t kTextureToken = 0x9a3effd3u;

    if (pParentLayer)
        SetParentLayer(pParentLayer);
    if (pFirstDependency)
        AddDependencyLayer(pFirstDependency);
    if (pSecondDependency)
        AddDependencyLayer(pSecondDependency);
    if (pFirstDependency || pSecondDependency)
        m_nLayerFlags |= kHasDependencies;

    if (!pBuffer)
        return;

    m_RenderAttributes.m_BufferAttrs.Set(kBufferToken, { pBuffer, kBufferStartOffset });
    m_RenderAttributes.SetTexture(kTextureToken, g_pSceneSystem->GetDefaultSceneResource(kDefaultResourceIndex));
}
