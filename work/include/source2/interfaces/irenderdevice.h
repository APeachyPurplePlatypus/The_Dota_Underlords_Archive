#pragma once
// src: build 552 librendersystemvulkan.dylib CRenderDeviceVulkan (190 slots, RTTI verified) and CRenderDeviceBase ("RenderDevice003");
//      g_pRenderDevice = client.dll:0x111bd10. Slot 0 returns a constant: the interface has no IAppSystem part.
//      The named slots were read in the implementing module and compared with their call sites in client.dll.
// The slots without a name are named by their number only.

#include <stddef.h>
#include <stdint.h>

#include "../resource_strong_handle.h"
#include "../tier1/utlvector.h"
#include "samplerstatedesc.h"

typedef CWeakHandle<InfoForResourceTypeCTextureBase> HRenderTexture; // src: str "HRenderTexture"

struct ConstantBufferHandle_t;   // src: str "ConstantBufferHandle_t" (used by pointer here)
struct RenderInputLayout_t;      // src: str "const RenderInputLayout_t *"
struct RenderInputLayoutField_t; // src: str "RenderInputLayoutField_t"
struct RenderVertexBuffer_t;     // guess: name
struct RenderIndexBuffer_t;      // guess: name
struct TextureSheet_t;           // guess: name

// What a texture looks like. guess: names; the fields are read at client.dll:0x269750 and 0x8b6be5
struct CTextureDesc {
    int16_t m_nWidth;        // +0x00 read with movsx, client.dll:0x8b6c0a
    int16_t m_nHeight;       // +0x02
    int16_t m_nDepth;        // +0x04 number of slices
    uint16_t m_nNumMipLevels; // +0x06
    uint64_t m_nUnk08;       // +0x08
    uint32_t m_nUnk10;       // +0x10
    uint32_t m_nFlags;       // +0x14
};
static_assert(offsetof(CTextureDesc, m_nFlags) == 0x14, "CTextureDesc::m_nFlags");

// What CreateTexture gets. guess: names (moved from client_eye_occlusion_r29.cpp)
struct TextureCreateDesc_t {
    int16_t m_nWidth;               // +0x00 read with movsx, client.dll:0x6d2e6f
    int16_t m_nHeight;              // +0x02
    uint16_t m_nDepth;              // +0x04
    uint16_t m_nNumMipLevels;       // +0x06
    uint64_t m_nPad08;              // +0x08
    uint32_t m_nFlags;              // +0x10
    int32_t m_nImageFormat;         // +0x14
    uint64_t m_nReserved18;         // +0x18
    float m_flClearColor[4];        // +0x20
    uint32_t m_nField30;            // +0x30
    uint32_t m_nField34;            // +0x34
    uint32_t m_nField38;            // +0x38
    uint32_t m_nField3C;            // +0x3c
    CUtlVector<uint8_t> m_Extra;    // +0x40
};
static_assert(offsetof(TextureCreateDesc_t, m_nFlags) == 0x10, "m_nFlags");
static_assert(offsetof(TextureCreateDesc_t, m_nImageFormat) == 0x14, "m_nImageFormat");
static_assert(offsetof(TextureCreateDesc_t, m_flClearColor) == 0x20, "m_flClearColor");
static_assert(offsetof(TextureCreateDesc_t, m_nField34) == 0x34, "m_nField34");
static_assert(offsetof(TextureCreateDesc_t, m_Extra) == 0x40, "m_Extra");
static_assert(sizeof(TextureCreateDesc_t) == 0x58, "TextureCreateDesc_t");

class IRenderDevice {
public:
    virtual int GetRenderPlatform() = 0; // slot 0 (+0x0) guess: name; the Vulkan device returns 4, client.dll:0x6d2c67
    virtual void RdSlot1() = 0;
    virtual void RdSlot2() = 0;
    virtual void RdSlot3() = 0;
    virtual void RdSlot4() = 0;
    virtual void RdSlot5() = 0;
    virtual void RdSlot6() = 0;
    virtual void RdSlot7() = 0;
    virtual void RdSlot8() = 0;
    virtual void RdSlot9() = 0;
    virtual void RdSlot10() = 0;
    virtual void RdSlot11() = 0;
    virtual void RdSlot12() = 0;
    virtual void RdSlot13() = 0;
    virtual void RdSlot14() = 0;
    virtual void RdSlot15() = 0;
    virtual void RdSlot16() = 0;
    virtual void RdSlot17() = 0;
    virtual void RdSlot18() = 0;
    virtual void RdSlot19() = 0;
    virtual void RdSlot20() = 0;
    virtual void RdSlot21() = 0;
    virtual void RdSlot22() = 0;
    virtual void RdSlot23() = 0;
    virtual RenderInputLayout_t* CreateInputLayout(const char* pszName, int nFields, const RenderInputLayoutField_t* pFields) = 0; // slot 24 (+0xc0) guess: name; at most 16 fields, client.dll:0x748d56 "VGuiPaintSurfaceLayout"
    virtual void RdSlot25() = 0;
    virtual void ReleaseInputLayout(RenderInputLayout_t* pLayout) = 0; // slot 26 (+0xd0) guess: name; null-safe, drops one reference (count at +0x10); slot 25 adds one
    virtual void RdSlot27() = 0;
    virtual void RdSlot28() = 0;
    virtual void RdSlot29() = 0;
    virtual void RdSlot30() = 0;
    virtual RenderSamplerState_t* FindOrCreateSamplerState(const CSamplerStateDesc* pDesc) = 0; // slot 31 (+0xf8) guess: name; client.dll:0x75d92b
    virtual void RdSlot32() = 0;
    virtual void RdSlot33() = 0;
    virtual void RdSlot34() = 0;
    virtual void RdSlot35() = 0;
    virtual void DestroyVertexBuffer(RenderVertexBuffer_t* pBuffer) = 0; // slot 36 (+0x120) guess: names; null-safe; slot 34 creates it with its input layout ("vb_created_input")
    virtual void RdSlot37() = 0;
    virtual void DestroyIndexBuffer(RenderIndexBuffer_t* pBuffer) = 0; // slot 38 (+0x130) guess: names; null-safe; slot 37 creates it
    virtual void RdSlot39() = 0;
    virtual void RdSlot40() = 0;
    virtual void RdSlot41() = 0;
    virtual void RdSlot42() = 0;
    virtual void RdSlot43() = 0;
    virtual HRenderTexture CreateTexture(const char* pszName, bool bUnknown, const TextureCreateDesc_t* pDesc, const void* pData, const void* pUnknown, uint32_t nUnknown, bool bUnknown2) = 0; // slot 44 (+0x160) guess: name; renderdevicebase.cpp(1670), client.dll:0x6d2ee4
    virtual void RdSlot45() = 0;
    virtual void RdSlot46() = 0;
    virtual void RdSlot47() = 0;
    virtual void RdSlot48() = 0;
    virtual void RdSlot49() = 0;
    virtual void RdSlot50() = 0;
    virtual void RdSlot51() = 0;
    virtual void RdSlot52() = 0;
    // slot 53 (+0x1a8) guess: names; client.dll:0x8e375 (CRenderContextPtr) passes its own two numbers and 0
    virtual class IRenderContext* GetRenderContext(int nType, int nFlags, int nUnknown) = 0;
    virtual void RdSlot54() = 0;
    virtual void ReleaseRenderContext(class IRenderContext* pRenderContext) = 0; // slot 55 (+0x1b8) guess: name; client.dll:0x6d01ab
    virtual void RdSlot56() = 0;
    virtual void RdSlot57() = 0;
    virtual void RdSlot58() = 0;
    virtual ConstantBufferHandle_t* CreateConstantBuffer(int nType, uint32_t nSizeInBytes, const void* pData, const char* pszName) = 0; // slot 59 (+0x1d8) guess: name; renderdevicebase.cpp(1506), client.dll:0x5c4e57
    virtual void RdSlot60() = 0;
    virtual void DestroyConstantBuffer(ConstantBufferHandle_t* hBuffer) = 0; // slot 61 (+0x1e8) guess: name; null-safe, puts the buffer on the free list of its kind, client.dll:0x5c4f4a
    virtual void RdSlot62() = 0;
    virtual void RdSlot63() = 0;
    virtual void RdSlot64() = 0;
    virtual void RdSlot65() = 0;
    virtual void RdSlot66() = 0;
    virtual const TextureSheet_t* GetTextureSheet(HRenderTexture hTexture) = 0; // slot 67 (+0x218) guess: name; client.dll:0x69c36c
    virtual void RdSlot68() = 0;
    virtual void RdSlot69() = 0;
    virtual void RdSlot70() = 0;
    virtual void RdSlot71() = 0;
    virtual void RdSlot72() = 0;
    virtual void RdSlot73() = 0;
    virtual void RdSlot74() = 0;
    virtual void RdSlot75() = 0;
    virtual const CTextureDesc* GetTextureDesc(HRenderTexture hTexture) = 0; // slot 76 (+0x260) guess: names; client.dll:0x8b6be5
    virtual const CTextureDesc* GetOnDiskTextureDesc(HRenderTexture hTexture) = 0; // slot 77 (+0x268) guess: name; client.dll:0x269750
    virtual void RdSlot78() = 0;
    virtual bool ReadTexturePixels(HRenderTexture hTexture, int nSlice, void* pResult) = 0; // slot 79 (+0x278) guess: name; client.dll:0x269791, false for a texture without the flag 0x400
    virtual void RdSlot80() = 0;
    virtual void RdSlot81() = 0;
    virtual uint32_t GetTextureGroupId(const void* pTexture) = 0; // slot 82 (+0x290) guess: name; -1 without one, 63 with a resource, client.dll:0x2923e0
    virtual void RdSlot83() = 0;
    virtual void RdSlot84() = 0;
    virtual void RdSlot85() = 0;
    virtual void RdSlot86() = 0;
    virtual void RdSlot87() = 0;
    virtual void RdSlot88() = 0;
    virtual void RdSlot89() = 0;
    virtual void RdSlot90() = 0;
    virtual void RdSlot91() = 0;
    virtual void RdSlot92() = 0;
    virtual void RdSlot93() = 0;
    virtual void RdSlot94() = 0;
    virtual void RdSlot95() = 0;
    virtual void RdSlot96() = 0;
    virtual void RdSlot97() = 0;
    virtual void RdSlot98() = 0;
    virtual void RdSlot99() = 0;
    virtual void RdSlot100() = 0;
    virtual void RdSlot101() = 0;
    virtual void RdSlot102() = 0;
    virtual void RdSlot103() = 0;
    virtual void RdSlot104() = 0;
    virtual void RdSlot105() = 0;
    virtual void RdSlot106() = 0;
    virtual void RdSlot107() = 0;
    virtual void RdSlot108() = 0;
    virtual void RdSlot109() = 0;
    virtual void RdSlot110() = 0;
    virtual void RdSlot111() = 0;
    virtual int GetFeatureValue(uint32_t nFeature) = 0; // slot 112 (+0x380) guess: name; asks for a string token, 0 for an unknown one, client.dll:0x2698b5
};

extern IRenderDevice* g_pRenderDevice; // src: client.dll:0x111bd10
