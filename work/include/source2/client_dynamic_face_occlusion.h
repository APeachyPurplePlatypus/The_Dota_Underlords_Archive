#pragma once
// src: RTTI .?AVCDynamicFaceOcclusionRendererObject@@ (vtable client.dll:0xe626f0, size 0x460), .?AVCDynamicFaceOcclusionRendererObjectDesc@@
//      str "EyeOcclusionRT.vtex" (client.dll:0x7d2940). guess: the member names

#include "mathlib/camera.h"
#include "resource_strong_handle.h"
#include "scene_object_desc.h"
#include "tier1/utlvector.h"

class CDynamicFaceOcclusionRendererObject : public CSceneObject {
public:
    CDynamicFaceOcclusionRendererObject() {}

    CFrustum m_Frustum;                                                     // +0xb0, the view of the occlusion pass
    CUtlVector<uint8_t> m_Extra;                                            // +0x420
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hRT{nullptr};          // +0x438
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hDS{nullptr};          // +0x440
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hPingPongRT{nullptr};  // +0x448
    int32_t m_nWidth = 0;                                                   // +0x450
    int32_t m_nHeight = 0;                                                  // +0x454
};
static_assert(offsetof(CDynamicFaceOcclusionRendererObject, m_Extra) == 0x420, "m_Extra");
static_assert(offsetof(CDynamicFaceOcclusionRendererObject, m_hRT) == 0x438, "m_hRT");
static_assert(offsetof(CDynamicFaceOcclusionRendererObject, m_nWidth) == 0x450, "m_nWidth");
static_assert(sizeof(CDynamicFaceOcclusionRendererObject) == 0x460, "CDynamicFaceOcclusionRendererObject size");

class CDynamicFaceOcclusionRendererObjectDesc : public ISceneObjectDescBase<CDynamicFaceOcclusionRendererObject> {
public:
    const char* GetName() const override { return "CDynamicFaceOcclusionRendererObjectDesc"; }
};
extern CDynamicFaceOcclusionRendererObjectDesc g_DynamicFaceOcclusionDesc; // src: client.dll:0x1089728
