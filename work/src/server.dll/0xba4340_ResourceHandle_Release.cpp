// src: guess - releases owned resource buffer and decrements resource refcount via g_pResourceSystem
// server.dll:0xba4340 (185 B), twin: client.dll:0xaf3e90 (185 B)

#include <stdint.h>
#include <intrin.h>

class IMemAlloc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void FreeSlot50(uint8_t nTag, void* pMem); // +0x50
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: server.dll:0xc4c5a8

struct CResourceObject {
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque resource prefix before m_nFlags (+0x10)
    uint8_t m_nFlags;         // +0x10
    uint8_t m_Opaque11[0x07]; // +0x11..+0x18 // RULE-EXCEPTION: filler-member, opaque resource fields before m_nRefCount (+0x18)
    // volatile: atomic refcount decremented via lock dec at server.dll:0xba43c0
    volatile int32_t m_nRefCount; // +0x18
};

class IResourceSystem {
public:
    virtual void v0();
    virtual void v1();
    virtual void DestroyResource(CResourceObject* pRes); // +0x10
    virtual void v3();
    virtual void NotifyResource(CResourceObject* pRes, int32_t nEvent, CResourceObject** ppHandle); // +0x20
};

extern IResourceSystem* g_pResourceSystem; // src: server.dll:0x1254368
extern void FreeResourceSubData(void* pSub); // src: server.dll:0x993490

struct CStrongHandle {
    CResourceObject* m_pResource; // +0x00

    void ReleaseHandle() {
        if (m_pResource && g_pResourceSystem) {
            if (m_pResource->m_nFlags & 0x20u) {
                g_pResourceSystem->NotifyResource(m_pResource, 2, &m_pResource);
            }
            // volatile: atomic refcount decremented via lock dec at server.dll:0xba43c0
            _InterlockedDecrement(reinterpret_cast<volatile long*>(&m_pResource->m_nRefCount));
            if (g_pResourceSystem && m_pResource->m_nRefCount == 0) {
                g_pResourceSystem->DestroyResource(m_pResource);
            }
        }
        m_pResource = nullptr;
    }
};

struct CResourceHandle {
    CStrongHandle m_hResource; // +0x00
    void* m_pData;             // +0x08
    void* m_pSub;              // +0x10
    bool m_bOwned;             // +0x18
    bool m_bValid;             // +0x19

    void Release();
};

void CResourceHandle::Release() {
    if (m_bOwned) {
        if (m_pData) {
            void** pAligned = reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(m_pData) & ~uintptr_t(7));
            g_pMemAlloc->FreeSlot50(0x37, pAligned[-1]);
        }
        if (m_pSub) {
            FreeResourceSubData(m_pSub);
        }
    }
    m_pData = nullptr;
    m_pSub = nullptr;
    m_bOwned = false;
    m_hResource.ReleaseHandle();
    m_bValid = false;
}
