#pragma once
// src: RTTI .?AVCDACViewRender@@; client.dll:0x6d27c0 (fills both textures again when cl_globallight_shadow_mode changes), 0x6cf1d0
// (releases them); str "DotaSunLightShadowDepthTexture%dx%d", "DotaSunLightShadowColorTexture%dx%d". guess: member and method names.
#include <stddef.h>
#include <stdint.h>

#include "resource_strong_handle.h"

typedef CWeakHandle<InfoForResourceTypeCTextureBase> HRenderTexture; // src: str "HRenderTexture"

struct ConstantBufferHandle_t;
struct GlobalLightDesc_t;

class CDACViewRender {
public:
    uint64_t m_nBaseState[0x37b];                                           // +0x0000..+0x1bd8 // RULE-EXCEPTION: filler-member, opaque CDACViewRender prefix before +0x1bd8
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hSunShadowDepthTexture; // +0x1bd8
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hSunShadowColorTexture; // +0x1be0
    int32_t m_nSunShadowMode;                                               // +0x1be8

    void ReleaseHandles();                         // src: client.dll:0x6cf1d0
    void UpdateSunShadowTextures();                // src: client.dll:0x6d27c0
    HRenderTexture CreateSunShadowDepthTexture();  // src: client.dll:0x6d2940
    HRenderTexture CreateSunShadowColorTexture();  // src: client.dll:0x6d2c40

    ConstantBufferHandle_t* UpdateGlobalLightCB(const GlobalLightDesc_t& light); // src: client.dll:0x6cfa80
    ConstantBufferHandle_t* UpdateGlobalLightCBToDefaultValues();                // src: client.dll:0x6cff80

    inline HRenderTexture GetSunShadowDepthTexture(); // guess: name
};
static_assert(offsetof(CDACViewRender, m_hSunShadowDepthTexture) == 0x1bd8, "m_hSunShadowDepthTexture");
static_assert(offsetof(CDACViewRender, m_hSunShadowColorTexture) == 0x1be0, "m_hSunShadowColorTexture");
static_assert(offsetof(CDACViewRender, m_nSunShadowMode) == 0x1be8, "m_nSunShadowMode");
