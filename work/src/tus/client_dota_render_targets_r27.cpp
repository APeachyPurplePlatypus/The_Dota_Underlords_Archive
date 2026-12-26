// src: RTTI (.?AVCDOTARenderTargets@@ at client.dll:0xe53158, build 552)
// client.dll:0x6e00a0 (1378 B) CDOTARenderTargets::~CDOTARenderTargets
// client.dll:0x6e1730 (1394 B) CDOTARenderTargets::Shutdown

#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"

class IDOTARenderTargetHost {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void UnregisterRenderTargets(void* pTargets) = 0; // slot 24 (+0xc0)
};

extern IDOTARenderTargetHost* g_pDOTARenderTargetHost; // src: client.dll:0x111bc18

static inline void ReleaseStrongHandle(CStrongHandle<InfoForResourceTypeCTextureBase>& h) {
    if (h.m_pBinding && g_pResourceHandleUtils) {
        if (h.m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
            g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(
                h.m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(&h));
        --h.m_pBinding->m_nRefCount;
        if (g_pResourceHandleUtils && h.m_pBinding->m_nRefCount == 0)
            g_pResourceHandleUtils->DeleteResource(h.m_pBinding);
    }
    h.m_pBinding = nullptr;
}

class CDOTARenderTargets {
public:
    virtual ~CDOTARenderTargets();
    void Shutdown(bool bUnregister);

    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTarget00; // +0x08
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTarget01; // +0x10
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTarget02; // +0x18
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTarget03; // +0x20
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTarget04; // +0x28
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTarget05; // +0x30
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTarget06; // +0x38
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTarget07; // +0x40
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTarget08; // +0x48
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTarget09; // +0x50
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTarget10; // +0x58
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTarget11; // +0x60
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTarget12; // +0x68
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTarget13; // +0x70
    bool m_bRegistered;                                         // +0x78
};
static_assert(offsetof(CDOTARenderTargets, m_hTarget00) == 0x08, "m_hTarget00");
static_assert(offsetof(CDOTARenderTargets, m_hTarget13) == 0x70, "m_hTarget13");
static_assert(offsetof(CDOTARenderTargets, m_bRegistered) == 0x78, "m_bRegistered");

void CDOTARenderTargets::Shutdown(bool bUnregister) {
    if (m_bRegistered && bUnregister) {
        g_pDOTARenderTargetHost->UnregisterRenderTargets(this);
        m_bRegistered = false;
    }
    ReleaseStrongHandle(m_hTarget00);
    ReleaseStrongHandle(m_hTarget01);
    ReleaseStrongHandle(m_hTarget02);
    ReleaseStrongHandle(m_hTarget03);
    ReleaseStrongHandle(m_hTarget04);
    ReleaseStrongHandle(m_hTarget05);
    ReleaseStrongHandle(m_hTarget06);
    ReleaseStrongHandle(m_hTarget07);
    ReleaseStrongHandle(m_hTarget08);
    ReleaseStrongHandle(m_hTarget09);
    ReleaseStrongHandle(m_hTarget10);
    ReleaseStrongHandle(m_hTarget11);
    ReleaseStrongHandle(m_hTarget12);
    ReleaseStrongHandle(m_hTarget13);
}

CDOTARenderTargets::~CDOTARenderTargets() {
    Shutdown(true);
}

void ShutdownRenderTargets_Unregister(CDOTARenderTargets* pTargets) {
    pTargets->Shutdown(false);
}
