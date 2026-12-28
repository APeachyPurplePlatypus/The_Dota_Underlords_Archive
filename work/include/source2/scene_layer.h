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

// src: guess - client.dll:0x760de9, 0x760f20, 0x760f71 pass a 16-byte binding by value to client.dll:0x79e730.
struct SceneRenderTargetBinding_t {
    int64_t m_hTarget;
    uint8_t m_nFlags;
    uint32_t m_nState;
};
static_assert(sizeof(SceneRenderTargetBinding_t) == 0x10, "SceneRenderTargetBinding_t size");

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

    CSceneAttrTokenMap<Vector4D, 8> m_Vec4Attrs;                 // +0x000 (size 0xb0)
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
    virtual void LayerSlot08(CSceneLayer* pLayer);        // slot 8  (+0x40)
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
    uint8_t m_Opaque40[0x08];                      // +0x40..+0x48 // RULE-EXCEPTION: filler-member, opaque scene layer header span
    int32_t m_bHasTarget;                          // +0x48
    int64_t m_hTarget;                             // +0x50
    uint8_t m_Opaque58[0x38];                      // +0x58..+0x90 // RULE-EXCEPTION: filler-member, opaque scene layer span before enable flag
    bool m_bEnableFlag;                            // +0x90
    void* m_pUserData;                             // +0x98
    uint8_t m_OpaqueA0[0x30];                      // +0xa0..+0xd0 // RULE-EXCEPTION: filler-member, scenesystem owns +0xa0..+0xcf before render attributes
};
static_assert(offsetof(CSceneLayerBase, m_hTarget) == 0x50, "CSceneLayerBase::m_hTarget offset");
static_assert(offsetof(CSceneLayerBase, m_pUserData) == 0x98, "CSceneLayerBase::m_pUserData offset");
static_assert(sizeof(CSceneLayerBase) == 0xd0, "CSceneLayerBase size");

class CSceneLayer : public CSceneLayerBase {
public:
    void ConfigureLayerDependencies(CSceneLayer* pParentLayer, CSceneLayer* pFirstDependency, CSceneLayer* pSecondDependency, void* pBuffer);

    void SetRenderTarget(uint32_t nKey, int64_t hTarget)
    {
        if (hTarget != -1) {
            SceneRenderTargetBinding_t binding;
            binding.m_hTarget = hTarget;
            binding.m_nFlags = 0;
            binding.m_nState = 1;
            m_TargetAttrs.Set(nKey, binding);
        }
    }

    CSceneLayerRenderAttributes m_RenderAttributes;              // +0xd0..+0x360
    uint8_t m_Opaque360[0x100];                                  // +0x360..+0x460 // RULE-EXCEPTION: filler-member, opaque scene layer span before object flags
    uint64_t m_nObjectFlags460;                                  // +0x460
    uint64_t m_nObjectFlags468;                                  // +0x468
    uint8_t m_Opaque470[0x40];                                   // +0x470..+0x4b0 // RULE-EXCEPTION: filler-member, opaque scene layer span before target attribute map
    CSimdTokenMap<SceneRenderTargetBinding_t, 16> m_TargetAttrs; // +0x4b0..+0x600
    uint8_t m_Opaque600[0xd8];                                   // +0x600..+0x6d8 // RULE-EXCEPTION: filler-member, opaque scene layer span before layer token
    uint32_t m_nLayerToken;                                      // +0x6d8
    uint8_t m_Opaque6DC[0x11c];                                  // +0x6dc..+0x7f8 // RULE-EXCEPTION: filler-member, opaque scene layer span before depth target flag
    bool m_bHasDepthTarget;                                      // +0x7f8
};
static_assert(offsetof(CSceneLayer, m_nLayerFlags) == 0x38, "m_nLayerFlags offset");
static_assert(offsetof(CSceneLayer, m_RenderAttributes) == 0xd0, "m_RenderAttributes offset");
static_assert(offsetof(CSceneLayer, m_RenderAttributes) + offsetof(CSceneLayerRenderAttributes, m_TextureAttrs) == 0x250, "m_TextureAttrs offset");
static_assert(offsetof(CSceneLayer, m_RenderAttributes) + offsetof(CSceneLayerRenderAttributes, m_BufferAttrs) == 0x300, "m_BufferAttrs offset");
static_assert(offsetof(CSceneLayer, m_nObjectFlags460) == 0x460, "m_nObjectFlags460 offset");
static_assert(offsetof(CSceneLayer, m_TargetAttrs) == 0x4b0, "m_TargetAttrs offset");
static_assert(offsetof(CSceneLayer, m_nLayerToken) == 0x6d8, "m_nLayerToken offset");
static_assert(offsetof(CSceneLayer, m_bHasDepthTarget) == 0x7f8, "m_bHasDepthTarget offset");

class ISceneView {
public:
    virtual ~ISceneView();
    virtual CSceneLayer* AddLayer(const char* pszName, const void* pDesc, const uint32_t* pLayerType, void* pUnused) = 0;
};

struct SceneLayerSetupParams_t {
    ISceneView* m_pView;        // +0x00
    void* m_pExtra08;           // +0x08
    uint8_t m_Desc[0x20];       // +0x10..+0x30 // RULE-EXCEPTION: filler-member, opaque scene layer desc passed to ISceneView::AddLayer
    int64_t m_hTarget30;        // +0x30
    int64_t m_hTarget38;        // +0x38
    int64_t m_hTarget40;        // +0x40
    uint32_t m_nToken;          // +0x48
    bool m_bFlag4C;             // +0x4c
    bool m_bFlag4D;             // +0x4d
    bool m_bFlag4E;             // +0x4e
    bool m_bFlag4F;             // +0x4f
    bool m_bUseAltLayerType;    // +0x50
    bool m_bFlag51;             // +0x51
};
static_assert(offsetof(SceneLayerSetupParams_t, m_hTarget30) == 0x30, "m_hTarget30 offset");
static_assert(offsetof(SceneLayerSetupParams_t, m_bFlag51) == 0x51, "m_bFlag51 offset");

class ConVar;
extern ConVar r_dac_particle_desat_color;         // src: client.dll:0x11625e0 (str "r_dac_particle_desat_color" @ 0xe5c860)
extern ConVar r_dac_particle_desat_amount;        // src: client.dll:0x1162680 (str "r_dac_particle_desat_amount" @ 0xe5cc38)
extern ConVar r_dota_allow_wind_on_trees;         // src: client.dll:0x1162250 (str "r_dota_allow_wind_on_trees" @ 0xd4ab28)
extern ConVar r_dota_wind_min_high_freq_strength; // src: client.dll:0x1162370 (str "r_dota_wind_min_high_freq_strength" @ 0xe5c880)
extern uint32_t g_nSceneLayerTypeDefault;  // src: client.dll:0x10b3868
extern uint32_t g_nSceneLayerTypeAlt;      // src: client.dll:0x10b386c
extern void ApplySceneLayerPostSetup(CSceneLayer* pLayer, void* pExtra); // src: client.dll:0x75e120
