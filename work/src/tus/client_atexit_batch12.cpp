// src: atexit destructors (batch 12) in client.dll (tier1 domain >= 0xb0fe80);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

// ---- Shared raw tier1 container helpers ----
struct CClientUtlMemoryRaw12 {
    void* m_pMemory;            // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    void Purge() {
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CClientUtlMemoryRaw12() {
        Purge();
    }
};
static_assert(sizeof(CClientUtlMemoryRaw12) == 0x10, "CClientUtlMemoryRaw12 size");

struct CClientPurgedVectorRaw12 {
    int32_t m_Size;                 // +0x00
    int32_t m_Align04;              // +0x04
    CClientUtlMemoryRaw12 m_Memory; // +0x08

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~CClientPurgedVectorRaw12() {
        Purge();
    }
};
static_assert(sizeof(CClientPurgedVectorRaw12) == 0x18, "CClientPurgedVectorRaw12 size");

// ---- Shared client helpers ----
void ClientCleanup_2d81c0(void* pObj); // src: client.dll:0x2d81c0

// ---- 1. client.dll:0xc73930 (223 B): 8-vector array + linked block pool dtor ----
struct CClientPoolNode12 {
    CClientPoolNode12* m_pNext; // +0x00
};

struct CClientVectorArrayAndPool12 {
    CClientPurgedVectorRaw12 m_Vecs[8]; // +0x00
    CClientPoolNode12* m_pHead;         // +0xc0
    int32_t m_nCount;                   // +0xc8
    int32_t m_nPad;                     // +0xcc

    ~CClientVectorArrayAndPool12() {
        ClientCleanup_2d81c0(&m_pHead);
        CClientPoolNode12* pNode = m_pHead;
        if (pNode) {
            CClientPoolNode12* pCur;
            do {
                pCur = pNode;
                pNode = pNode->m_pNext;
                g_pMemAlloc->Free(pCur);
            } while (pNode);
            m_pHead = nullptr;
            m_nCount = 0;
        }
    }
};
static_assert(sizeof(CClientVectorArrayAndPool12) == 0xd0, "CClientVectorArrayAndPool12 size");

extern CClientVectorArrayAndPool12 g_ClientVectorArrayAndPool_1150720;

// src: guess - atexit destructor for 8-element CUtlVector array and block pool (client.dll:0xc73930)
void __cdecl AteExit_VectorArrayAndPool_1150720() {
    g_ClientVectorArrayAndPool_1150720.~CClientVectorArrayAndPool12();
}

// ---- 2. client.dll:0xc784e0 (37 B): sized delete of 0x20-byte global pointer ----
void ClientDelete_acbeb0(void* pMem, size_t nBytes); // src: client.dll:0xacbeb0

struct CClientSizedObj20_12 {
    uint64_t m_Field00; // +0x00
    uint64_t m_Field08; // +0x08
    uint64_t m_Field10; // +0x10
    uint64_t m_Field18; // +0x18

    static void operator delete(void* pMem, size_t nBytes) {
        ClientDelete_acbeb0(pMem, nBytes);
    }
};
static_assert(sizeof(CClientSizedObj20_12) == 0x20, "CClientSizedObj20_12 size");

struct CClientSizedPtrHolder12 {
    CClientSizedObj20_12* m_pObj; // +0x00

    ~CClientSizedPtrHolder12() {
        delete m_pObj;
        m_pObj = nullptr;
    }
};

extern CClientSizedPtrHolder12 g_ClientSizedPtrHolder_115f0d0;

// src: guess - atexit destructor deleting 0x20-byte heap object and clearing pointer (client.dll:0xc784e0)
void __cdecl AteExit_SizedPtrHolder_115f0d0() {
    g_ClientSizedPtrHolder_115f0d0.~CClientSizedPtrHolder12();
}
