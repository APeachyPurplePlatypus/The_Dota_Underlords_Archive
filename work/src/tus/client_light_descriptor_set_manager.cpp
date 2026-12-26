// src: RTTI .?AVCLightDescriptorSetManager@@, .?AVCDeferredLightObject@@; str "...\\game\\client\\c_env_deferred_light.cpp" (lines 0x52f, 0x560)
// Link-time (/GL) group: every caller passes the one global manager, so the link puts its address into the methods and drops `this`.
// Real neighbour that does NOT match yet and has no row: 0x5c9250 ReleaseTexture. Open point: in the expanded Unlink of the free list the
// shipped code (0x5c951b..0x5c9534) keeps m_Previous in a register, ours reads it twice. 0x5c99c0 does not match either: shipped leaves
// the home of its first parameter free.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

#include "source2/client_light_descriptor_set_manager.h"
#include "source2/client_deferred_light_object.h"

// A reference that no handle object stands for. guess: names
static inline void AddResourceReference(ResourceHandle_t hResource) {
    if (hResource->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
        g_pResourceHandleUtils->ResourceReferenceLeakTracking_AddRef(hResource, RLTG_GENERAL_REFERENCE, 0);
    ++hResource->m_nRefCount;
}

static inline void ReleaseResourceReference(const CLightDescriptorSetManager::HTexture& hTexture) {
    ResourceHandle_t hResource = hTexture.m_pBinding;
    if (hResource->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
        g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(hResource, RLTG_GENERAL_REFERENCE, 0);
    if (--hResource->m_nRefCount == 0)
        g_pResourceHandleUtils->DeleteResource(hResource);
}

// client.dll:0x5c9250 (955 B), does not match yet
void CLightDescriptorSetManager::ReleaseTexture(const HTexture& hTexture) {
    if (!hTexture.m_pBinding)
        return;
    if (!HasTextureArray())
        return;
    CLightDescriptorSetLock lock(m_Mutex, 0x560);
    int i = m_Slots.Find(g_pResourceSystem->GetResourceId(hTexture.m_pBinding).m_nId);
    if (!m_Slots.IsValidHandle(i))
        return;
    --m_Slots.m_table[i].m_KV.m_Data.m_nRefCount;
    if (m_Slots.m_table[i].m_KV.m_Data.m_nRefCount != 0)
        return;
    int16_t nIndex = m_Slots.m_table[i].m_KV.m_Data.m_nIndex;
    m_Slots.RemoveAt(i);
    AddResourceReference(m_hTextures[nIndex].m_pBinding);
    ResourceHandle_t hReleased = m_hTextures[nIndex].m_pBinding;
    m_ReleasedTextures.AddToTail(hReleased);
    m_hTextures[nIndex] = nullptr;
    m_Textures[nIndex].m_hTexture = nullptr;
    m_bDirty = true;
    m_FreeIndices.AddToHead(nIndex);
}

// client.dll:0x5c99c0 (180 B), does not match yet
void CLightDescriptorSetManager::GameShutdown(const EventGameShutdown_t& msg) {
    for (int i = 0; i < m_ReleasedTextures.Count(); ++i)
        ReleaseResourceReference(m_ReleasedTextures[i]);
    m_ReleasedTextures.RemoveAll();
}

// client.dll:0x5c55d0 (147 B, the deleting destructor)
CDeferredLightObject::~CDeferredLightObject() {
    if (m_hConstants)
        g_pRenderDevice->DestroyConstantBuffer(m_hConstants);
    g_LightDescriptorSetManager.ReleaseTexture(m_Light.m_hProjectedTexture);
}
