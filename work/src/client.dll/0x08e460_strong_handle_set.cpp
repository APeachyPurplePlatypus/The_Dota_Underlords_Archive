// src: guess - StrongResourceHandle_t::Set helper (client.dll:0x08e460, 159 B, /GL LTCG, 14.29.30148)

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

struct ResourceBinding_t {
    void* m_pData;          // +0x00
    uint64_t m_nName;       // +0x08
    uint32_t m_nFlags;      // +0x10
    uint32_t m_nReserved14; // +0x14
    // volatile: atomic refcount updated by lock inc/dec dword ptr [rxx+0x18]
    volatile long m_nRefs;  // +0x18
};

struct IResourceHandleUtils {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void DestroyResource(const ResourceBinding_t* pBinding) = 0; // +0x10
    virtual void OnAcquireHandle(const ResourceBinding_t* pBinding, int nMode, const ResourceBinding_t** ppBinding) = 0; // +0x18
    virtual void OnReleaseHandle(const ResourceBinding_t* pBinding, int nMode, const ResourceBinding_t** ppBinding) = 0; // +0x20
};

extern IResourceHandleUtils* g_pResourceHandleUtils; // src: client.dll:0x111bc68

struct StrongResourceHandle_t {
    const ResourceBinding_t* m_pBinding; // +0x00

    void Set(const ResourceBinding_t* pNew) {
        const ResourceBinding_t* pOld = m_pBinding;
        if (pOld && g_pResourceHandleUtils) {
            if (pOld->m_nFlags & 0x20u) {
                g_pResourceHandleUtils->OnReleaseHandle(pOld, 2, &m_pBinding);
                pOld = m_pBinding;
            }
            _InterlockedDecrement(&const_cast<ResourceBinding_t*>(pOld)->m_nRefs);
            if (g_pResourceHandleUtils && m_pBinding->m_nRefs == 0) {
                g_pResourceHandleUtils->DestroyResource(m_pBinding);
            }
        }
        m_pBinding = pNew;
        if (pNew) {
            if (pNew->m_nFlags & 0x20u) {
                g_pResourceHandleUtils->OnAcquireHandle(pNew, 2, &m_pBinding);
                pNew = m_pBinding;
            }
            _InterlockedIncrement(&const_cast<ResourceBinding_t*>(pNew)->m_nRefs);
        }
    }
};
static_assert(sizeof(StrongResourceHandle_t) == 0x08, "StrongResourceHandle_t");

// src: guess - StrongResourceHandle_t::Set (client.dll:0x08e460, 159 B)
void SetStrongResourceHandle(StrongResourceHandle_t* pDst, const ResourceBinding_t* pNew) {
    pDst->Set(pNew);
}
