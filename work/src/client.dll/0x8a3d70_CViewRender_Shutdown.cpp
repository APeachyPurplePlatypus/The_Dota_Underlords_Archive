// src: guess - CViewRender helper releasing two strong handles and tail-calling slot 17 (cls=CViewRender)
// client.dll:0x8a3d70 (276 B, build 552)

#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"

class IGlobalViewCallback {
public:
    virtual void OnViewRelease(); // slot 0
};

extern IGlobalViewCallback g_GlobalViewCallback; // src: client.dll:0x109b190

class CViewRender {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void OnShutdownComplete(); // slot 17 (+0x88)

    uint8_t m_Opaque08[0x1a00]; // +0x08..+0x1a08 // RULE-EXCEPTION: filler-member, opaque CViewRender state before +0x1a08
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTexA; // +0x1a08
    uint8_t m_Opaque1a10[0x80]; // +0x1a10..+0x1a90 // RULE-EXCEPTION: filler-member, opaque CViewRender state before +0x1a90
    int32_t m_n1a90;            // +0x1a90
    int32_t m_n1a94;            // +0x1a94
    bool m_b1a98;               // +0x1a98
    alignas(4) uint32_t m_n1a9c; // +0x1a9c
    uint32_t m_n1aa0;           // +0x1aa0
    alignas(8) CStrongHandle<InfoForResourceTypeCTextureBase> m_hTexB; // +0x1aa8

    void ShutdownResources();
};
static_assert(offsetof(CViewRender, m_hTexA) == 0x1a08, "m_hTexA");
static_assert(offsetof(CViewRender, m_n1a90) == 0x1a90, "m_n1a90");
static_assert(offsetof(CViewRender, m_n1a9c) == 0x1a9c, "m_n1a9c");
static_assert(offsetof(CViewRender, m_hTexB) == 0x1aa8, "m_hTexB");

void CViewRender::ShutdownResources() {
    m_n1a90 = -1;
    m_n1a94 = -1;
    m_b1a98 = false;
    m_n1a9c = 0;
    m_n1aa0 = 0;
    m_hTexB.~CStrongHandle();
    if (m_hTexA.m_pBinding && g_pResourceHandleUtils) {
        if (m_hTexA.m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
            g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(
                m_hTexA.m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(&m_hTexA));
        --m_hTexA.m_pBinding->m_nRefCount;
        if (g_pResourceHandleUtils && m_hTexA.m_pBinding->m_nRefCount == 0)
            g_pResourceHandleUtils->DeleteResource(m_hTexA.m_pBinding);
    }
    m_hTexA.m_pBinding = nullptr;
    IGlobalViewCallback* pCallback = &g_GlobalViewCallback;
    pCallback->OnViewRelease();
    OnShutdownComplete();
}
