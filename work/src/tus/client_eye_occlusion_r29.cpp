// src: str "EyeOcclusionRT.vtex" / "EyeOcclusionPingPongRT.vtex" / "EyeOcclusionDS.vtex"
// client.dll:0x7d2940 (1233 B, build 552) - creates eye occlusion scene object and render targets

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/resource_strong_handle.h"
#include "source2/tier1/utlvector.h"
#include "source2/interfaces/irenderdevice.h"
#include "source2/client_dynamic_face_occlusion.h"

static inline void AddSceneObjectFlag(CDynamicFaceOcclusionRendererObject* pObj, uint64_t nFlag) {
    uint64_t nNew = pObj->m_nRenderFlags | nFlag;
    if (pObj->m_nRenderFlags != nNew) {
        pObj->m_nRenderFlags = nNew;
        g_pSceneSystem->UpdateSceneObjectFlags(pObj);
    }
}

static inline void SetTextureHandle(
    CStrongHandle<InfoForResourceTypeCTextureBase>& h,
    const HRenderTexture& rhs) {
    ResourceHandle_t pNew = rhs.m_pBinding;
    if (h.m_pBinding && g_pResourceHandleUtils) {
        if (h.m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
            g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(
                h.m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(&h));
        --h.m_pBinding->m_nRefCount;
        if (g_pResourceHandleUtils && h.m_pBinding->m_nRefCount == 0)
            g_pResourceHandleUtils->DeleteResource(h.m_pBinding);
        h.m_pBinding = nullptr;
    }
    h.m_pBinding = pNew;
    if (pNew) {
        if (pNew->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
            g_pResourceHandleUtils->ResourceReferenceLeakTracking_AddRef(
                pNew, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(&h));
        _InterlockedIncrement(&h.m_pBinding->m_nRefCount.m_value);
    }
}

CDynamicFaceOcclusionRendererObject* CreateEyeOcclusionSceneObject(ISceneWorld* pWorld, float flWidth, float flHeight) {
    CDynamicFaceOcclusionRendererObject* pObj = static_cast<CDynamicFaceOcclusionRendererObject*>(g_pSceneSystem->CreateSceneObject(&g_DynamicFaceOcclusionDesc, nullptr, pWorld, 0));
    pObj->m_nTypeFlags |= 1;
    AddSceneObjectFlag(pObj, 0x4ULL);
    AddSceneObjectFlag(pObj, 0x2000000000000000ULL);

    float flW = flWidth * 48.0f;
    float flH = flHeight * 48.0f;
    float flScale = 512.0f / flW;
    float flScaleY = 512.0f / flH;
    if (flScaleY < flScale) flScale = flScaleY;
    if (flScale > 1.0f) flScale = 1.0f;

    int nW = static_cast<int>(floorf(flScale * flW));
    if (nW < 32) nW = 32;
    else if (nW > 512) nW = 512;
    pObj->m_nWidth = nW & ~7;

    int nH = static_cast<int>(floorf(flScale * flH));
    if (nH < 32) nH = 32;
    else if (nH > 512) nH = 512;
    pObj->m_nHeight = nH & ~7;

    TextureCreateDesc_t desc;
    memset(&desc, 0, sizeof(desc));
    desc.m_nWidth = static_cast<uint16_t>(pObj->m_nWidth);
    desc.m_nHeight = static_cast<uint16_t>(pObj->m_nHeight);
    desc.m_nDepth = 1;
    desc.m_nNumMipLevels = 1;
    desc.m_nFlags = 0;
    desc.m_nField30 = 0;
    desc.m_nImageFormat = 9;
    desc.m_flClearColor[0] = 1.0f;
    desc.m_flClearColor[1] = 1.0f;
    desc.m_flClearColor[2] = 1.0f;
    desc.m_flClearColor[3] = 1.0f;
    desc.m_nField34 = 4;
    desc.m_nField38 = 0;

    SetTextureHandle(pObj->m_hRT, g_pRenderDevice->CreateTexture("EyeOcclusionRT.vtex", true, &desc, nullptr, nullptr, 0, false));

    SetTextureHandle(pObj->m_hPingPongRT, g_pRenderDevice->CreateTexture("EyeOcclusionPingPongRT.vtex", false, &desc, nullptr, nullptr, 0, false));

    desc.m_nFlags = 0x3c;
    desc.m_nImageFormat = 1;
    SetTextureHandle(pObj->m_hDS, g_pRenderDevice->CreateTexture("EyeOcclusionDS.vtex", true, &desc, nullptr, nullptr, 0, false));

    return pObj;
}
