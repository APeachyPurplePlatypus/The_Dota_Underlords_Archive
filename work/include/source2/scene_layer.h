#pragma once
// src: guess - scene view layer layout from client.dll:0x748f30 and the portrait view builder at 0x74aab6.
#include <stddef.h>
#include <stdint.h>

#include "source2/interfaces/iscenesystem.h"
#include "source2/simd_token_map.h"
#include "source2/tier1/kv3.h"

struct SceneBufferBinding_t {
    void* m_pBuffer;
    int32_t m_nOffset;
};
static_assert(sizeof(SceneBufferBinding_t) == 0x10, "SceneBufferBinding_t size");

struct SceneTextureBinding_t {
    void* m_pTexture;
    int32_t m_nSlice;
};
static_assert(sizeof(SceneTextureBinding_t) == 0x10, "SceneTextureBinding_t size");

// src: guess - client.dll:0x201cd0 and 0x08fc20 take scene bindings by reference.
template <class V, int SIZE>
class CSceneAttrTokenMap : public CSimdTokenMap<V, SIZE> {
public:
    void Set(uint32_t nKey, const V& value);
};

struct alignas(16) CSceneLayerRenderAttributes {
    void SetTexture(uint32_t nKey, const SceneDefaultHandle_t& texture)
    {
        constexpr int kDefaultSlice = -1;
        SceneTextureBinding_t binding{ texture.m_pHandle, kDefaultSlice };
        m_TextureAttrs.Set(nKey, binding);
    }

    CSimdTokenMap<Vector4D, 8> m_Vec4Attrs;                      // +0x000 (size 0xb0)
    CSimdTokenMap<Vector4D, 4> m_ExtraVec4Attrs;                 // +0x0b0 (size 0x60)
    CSimdTokenMap<int, 12> m_IntAttrs;                           // +0x110 (size 0x70)
    CSceneAttrTokenMap<SceneTextureBinding_t, 8> m_TextureAttrs; // +0x180 (size 0xb0)
    CSceneAttrTokenMap<SceneBufferBinding_t, 4> m_BufferAttrs;   // +0x230 (size 0x60)
};
static_assert(offsetof(CSceneLayerRenderAttributes, m_IntAttrs) == 0x110, "m_IntAttrs offset");
static_assert(offsetof(CSceneLayerRenderAttributes, m_TextureAttrs) == 0x180, "m_TextureAttrs offset");
static_assert(offsetof(CSceneLayerRenderAttributes, m_BufferAttrs) == 0x230, "m_BufferAttrs offset");

class CSceneLayer;

class CSceneLayerBase {
public:
    virtual ~CSceneLayerBase();                           // slot 0  (+0x00)
    virtual void LayerSlot01();                           // slot 1  (+0x08)
    virtual void LayerSlot02();                           // slot 2  (+0x10)
    virtual void LayerSlot03();                           // slot 3  (+0x18)
    virtual void LayerSlot04();                           // slot 4  (+0x20)
    virtual void LayerSlot05();                           // slot 5  (+0x28)
    virtual void SetParentLayer(CSceneLayer* pLayer);     // slot 6  (+0x30)
    virtual void LayerSlot07();                           // slot 7  (+0x38)
    virtual void LayerSlot08();                           // slot 8  (+0x40)
    virtual void LayerSlot09();                           // slot 9  (+0x48)
    virtual void LayerSlot10();                           // slot 10 (+0x50)
    virtual void LayerSlot11();                           // slot 11 (+0x58)
    virtual void LayerSlot12();                           // slot 12 (+0x60)
    virtual void LayerSlot13();                           // slot 13 (+0x68)
    virtual void LayerSlot14();                           // slot 14 (+0x70)
    virtual void LayerSlot15();                           // slot 15 (+0x78)
    virtual void LayerSlot16();                           // slot 16 (+0x80)
    virtual void LayerSlot17();                           // slot 17 (+0x88)
    virtual void LayerSlot18();                           // slot 18 (+0x90)
    virtual void AddDependencyLayer(CSceneLayer* pLayer); // slot 19 (+0x98)

    void* m_pView;                                 // +0x08
    const char* m_pszName;                         // +0x10
    void* m_pRenderTarget;                         // +0x18
    void* m_pDepthTarget;                          // +0x20
    void* m_pWorld;                                // +0x28
    uint64_t m_nSortKey;                           // +0x30
    uint64_t m_nLayerFlags;                        // +0x38
    uint32_t m_nObjectTypeMask;                    // +0x40
    uint32_t m_nReserved44;                        // +0x44
    uint32_t m_nClearFlags;                        // +0x48
    uint32_t m_nReserved4C;                        // +0x4c
    uint64_t m_nRenderPassFlags;                   // +0x50
    uint64_t m_nViewportData[7];                   // +0x58..+0x90
    bool m_bHasOverrideMaterial;                   // +0x90
    void* m_pOverrideMaterial;                     // +0x98
    void* m_pReservedHandles[6];                   // +0xa0..+0xd0
};
static_assert(sizeof(CSceneLayerBase) == 0xd0, "CSceneLayerBase size");

class CSceneLayer : public CSceneLayerBase {
public:
    void ConfigureLayerDependencies(CSceneLayer* pParentLayer, CSceneLayer* pFirstDependency, CSceneLayer* pSecondDependency, void* pBuffer);

    CSceneLayerRenderAttributes m_RenderAttributes; // +0xd0
};
static_assert(offsetof(CSceneLayer, m_nLayerFlags) == 0x38, "m_nLayerFlags offset");
static_assert(offsetof(CSceneLayer, m_RenderAttributes) == 0xd0, "m_RenderAttributes offset");
static_assert(offsetof(CSceneLayer, m_RenderAttributes) + offsetof(CSceneLayerRenderAttributes, m_TextureAttrs) == 0x250, "m_TextureAttrs offset");
static_assert(offsetof(CSceneLayer, m_RenderAttributes) + offsetof(CSceneLayerRenderAttributes, m_BufferAttrs) == 0x300, "m_BufferAttrs offset");
