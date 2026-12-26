// src: chained atexit destructors (batch 16a) across client.dll, server.dll, host.dll (tier1 domain);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier0_memalloc_iface.h"

template <typename T>
struct CUtlMemTyped16a {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    uint32_t m_nGrowSize;       // +0x0c

    void Purge() {
        if ((m_nGrowSize & 0xc0000000u) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CUtlMemTyped16a() {
        Purge();
    }
};

// ---- 1. client.dll:0xc82dc0 (168 B CHAININFO) ----
// src: guess - pool-backed vector atexit destructor
struct CClientPool16a {
    void FreeNode(void* pNode); // src: client.dll:0xc07900
};
void ClientCleanup_6b0b70(void* pObj); // src: client.dll:0x6b0b70
void ClientCleanup_126d30(void* pObj); // src: client.dll:0x126d30
extern CClientPool16a g_ClientPool16a;

struct CClientPoolEntry32_16a {
    uint64_t m_Field00;
    uint64_t m_Field08;
    uint64_t m_Field10;
    void* m_pPoolNode;

    ~CClientPoolEntry32_16a() {
        g_ClientPool16a.FreeNode(m_pPoolNode);
    }
};
static_assert(sizeof(CClientPoolEntry32_16a) == 0x20, "CClientPoolEntry32_16a size");

struct CClientPoolVec16a {
    uint64_t m_Header00;
    CUtlMemTyped16a<CClientPoolEntry32_16a> m_Memory;
    uint32_t m_Flags18;
    int32_t m_Size;

    ~CClientPoolVec16a() {
        for (int32_t i = m_Size - 1; i >= 0; --i) {
            g_ClientPool16a.FreeNode(m_Memory.m_pMemory[i].m_pPoolNode);
        }
        ClientCleanup_6b0b70(this);
        ClientCleanup_6b0b70(this);
        ClientCleanup_126d30(this);
    }
};

CClientPoolVec16a g_PoolVec_c82dc0;

// ---- 2. host.dll:0x2cc1e0 / client.dll:0xc86cf0 / server.dll:0xc49f80 (3x249 B CHAININFO) ----
// src: guess - global CUtlVector<SizedObj64*> atexit destructor
struct CSizedObj64_16a {
    uint64_t m_Field00;
    uint64_t m_Field08;
    uint64_t m_Field10;
    uint64_t m_Field18;
    uint64_t m_Field20;
    uint64_t m_Field28;
    uint64_t m_Field30;
    uint64_t m_Field38;
};
static_assert(sizeof(CSizedObj64_16a) == 0x40, "CSizedObj64_16a size");

struct CUtlVecSized64_16a {
    int32_t m_Size;
    int32_t m_Align04;
    CUtlMemTyped16a<CSizedObj64_16a*> m_Memory;

    void RemoveAll() {
        m_Size = 0;
    }

    void Purge() {
        RemoveAll();
        m_Memory.Purge();
    }

    void PurgeAndDeleteElements() {
        for (int32_t i = 0; i < m_Size; ++i) {
            delete m_Memory.m_pMemory[i];
        }
        Purge();
    }

    ~CUtlVecSized64_16a() {
        Purge();
    }
};

struct CUtlVecSized64Owner_16a : CUtlVecSized64_16a {
    ~CUtlVecSized64Owner_16a() {
        PurgeAndDeleteElements();
    }
};

CUtlVecSized64Owner_16a g_VecSized64_2cc1e0;

// ---- 3. server.dll:0xc43f80 (199 B CHAININFO) ----
// src: guess - global CUtlVector<void*> freeing elements via g_pMemAlloc
struct CUtlVecFreePtrs_16a {
    int32_t m_Size;
    int32_t m_Align04;
    CUtlMemTyped16a<void*> m_Memory;

    void RemoveAll() {
        m_Size = 0;
    }

    void Purge() {
        RemoveAll();
        m_Memory.Purge();
    }

    ~CUtlVecFreePtrs_16a() {
        for (int32_t i = 0; i < m_Size; ++i) {
            g_pMemAlloc->Free(m_Memory.m_pMemory[i]);
        }
        Purge();
    }
};

CUtlVecFreePtrs_16a g_VecFreePtrs_c43f80;

// ---- 4. client.dll:0xc722d0 (227 B CHAININFO) ----
// src: guess - global CUtlVector<void*> freeing elements and unregistering with global interface
struct IUnregRaw16a {
    using FnUnreg = void (*)(IUnregRaw16a*, void*);
    void** m_vtable;
    void Unregister(void* pObj) {
        reinterpret_cast<FnUnreg>(m_vtable[0x178 / 8])(this, pObj);
    }
};
extern IUnregRaw16a* g_pUnreg_1121670;

struct CUtlVecUnreg_16a {
    int32_t m_Size;
    int32_t m_Align04;
    CUtlMemTyped16a<void*> m_Memory;

    void RemoveAll() {
        m_Size = 0;
    }

    void Purge() {
        RemoveAll();
        m_Memory.Purge();
    }

    ~CUtlVecUnreg_16a() {
        for (int32_t i = 0; i < m_Size; ++i) {
            g_pMemAlloc->Free(m_Memory.m_pMemory[i]);
        }
        if (g_pUnreg_1121670) {
            g_pUnreg_1121670->Unregister(this);
        }
        Purge();
    }
};

CUtlVecUnreg_16a g_VecUnreg_c722d0;
