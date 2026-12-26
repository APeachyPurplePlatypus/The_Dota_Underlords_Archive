// src: guess - schema atomic type ops handler (client.dll:0x30ee90, 664 B, /GL LTCG, 14.29.30148)
//   op 1 = copy, 2 = alloc, 3 = delete, 4 = construct, 5 = destruct, 6 = typeinfo

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

extern void SizedDelete(void* pMem, size_t nBytes); // src: client.dll:0xacbeb0
extern void* GetSchemaTypeInfo(void* pTypeDesc); // src: client.dll:0xbf59d0
extern uint8_t g_SchemaTypeDesc_106f190; // src: client.dll:0x106f190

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

    void Release() {
        const ResourceBinding_t* pBinding = m_pBinding;
        if (pBinding && g_pResourceHandleUtils) {
            if (pBinding->m_nFlags & 0x20u) {
                g_pResourceHandleUtils->OnReleaseHandle(pBinding, 2, &m_pBinding);
                pBinding = m_pBinding;
            }
            _InterlockedDecrement(&const_cast<ResourceBinding_t*>(pBinding)->m_nRefs);
            if (g_pResourceHandleUtils && m_pBinding->m_nRefs == 0) {
                g_pResourceHandleUtils->DestroyResource(m_pBinding);
            }
            m_pBinding = nullptr;
        }
    }

    void SetNoAlias(const StrongResourceHandle_t& other) {
        Release();
        const ResourceBinding_t* pNew = other.m_pBinding;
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

struct StrongHandleSchemaRecord {
    uint32_t m_a0;
    uint32_t m_a1;
    uint32_t m_a2;
    uint32_t m_a3;
    uint32_t m_a4;
    uint32_t m_nPad14;
    StrongResourceHandle_t m_hRes; // +0x18
};
static_assert(sizeof(StrongHandleSchemaRecord) == 0x20, "StrongHandleSchemaRecord");

// src: guess - schema atomic type ops handler (1=copy, 2=alloc, 3=delete, 4=ctor, 5=dtor, 6=typeinfo)
void* StrongHandleSchemaHandler(int nOp, StrongHandleSchemaRecord* pDst, const StrongHandleSchemaRecord* pSrc) {
    switch (nOp) {
    case 1:
        pDst->m_a0 = pSrc->m_a0;
        pDst->m_a1 = pSrc->m_a1;
        pDst->m_a2 = pSrc->m_a2;
        pDst->m_a3 = pSrc->m_a3;
        pDst->m_a4 = pSrc->m_a4;
        pDst->m_hRes.SetNoAlias(pSrc->m_hRes);
        return pDst;
    case 2: {
        void* pMem = g_pMemAlloc->Alloc(sizeof(StrongHandleSchemaRecord));
        if (pMem) {
            StrongHandleSchemaRecord* pRec = static_cast<StrongHandleSchemaRecord*>(pMem);
            pRec->m_hRes.m_pBinding = nullptr;
            return pRec;
        }
        return nullptr;
    }
    case 3:
        if (pDst) {
            pDst->m_hRes.Release();
            SizedDelete(pDst, sizeof(StrongHandleSchemaRecord));
        }
        return reinterpret_cast<void*>(1);
    case 4:
        pDst->m_hRes.m_pBinding = nullptr;
        return pDst;
    case 5:
        pDst->m_hRes.Release();
        return reinterpret_cast<void*>(1);
    case 6:
        return GetSchemaTypeInfo(&g_SchemaTypeDesc_106f190);
    default:
        return nullptr;
    }
}
