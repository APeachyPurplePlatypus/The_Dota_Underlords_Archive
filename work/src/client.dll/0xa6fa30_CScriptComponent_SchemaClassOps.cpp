// src: RTTI .?AVCScriptComponent@@; schema CScriptComponent (sizeof 0x38, base CEntityComponent, field m_scriptClassName +0x30);
//      client.dll:0xa6fa30 (580 B, 5 chunks), twin server.dll:0xb3e2c0 (580 B, 5 chunks); imp:tier0.dll!g_pMemAlloc.
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/schemasystem/schema_class_binding.h"
#include "source2/tier0_memalloc_iface.h"
#include "source2/tier1/utlsymbollarge.h"

class CUtlVectorUltraConservativeAllocator {
public:
    static void* Alloc(size_t nSize) { return g_pMemAlloc->Alloc(nSize); }
    static void* Realloc(void* pMem, size_t nSize) { return g_pMemAlloc->Realloc(pMem, nSize); }
    static void Free(void* pMem) { g_pMemAlloc->Free(pMem); }
    static size_t GetSize(void* pMem) { return g_pMemAlloc->GetSize(pMem); }
};

template <typename T, typename A = CUtlVectorUltraConservativeAllocator>
class CUtlVectorUltraConservative {
public:
    struct Data_t {
        int m_Size;
        T m_Elements[1];
    };

    int Count() const { return m_pData ? m_pData->m_Size : 0; }

    void Purge() {
        if (m_pData) {
            A::Free(m_pData);
            m_pData = nullptr;
        }
    }

    void EnsureCapacity(int num) {
        int nCur = m_pData ? m_pData->m_Size : 0;
        if (num > nCur) {
            size_t nBytes = static_cast<size_t>(num) * sizeof(T) + offsetof(Data_t, m_Elements);
            if (!m_pData) {
                m_pData = static_cast<Data_t*>(A::Alloc(nBytes));
                m_pData->m_Size = 0;
            } else if (nBytes > A::GetSize(m_pData)) {
                m_pData = static_cast<Data_t*>(A::Realloc(m_pData, static_cast<int>(nBytes)));
            }
        }
    }

    CUtlVectorUltraConservative& operator=(const CUtlVectorUltraConservative& other) {
        int nCount = other.Count();
        Purge();
        if (nCount > 0) {
            EnsureCapacity(nCount);
            for (int i = 0; i < nCount; ++i) {
                m_pData->m_Elements[i] = other.m_pData->m_Elements[i];
            }
            m_pData->m_Size = nCount;
        }
        return *this;
    }

    Data_t* m_pData;
};

struct CScriptScopeRef {
    void* m_pScope;
    CScriptScopeRef& operator=(const CScriptScopeRef& other) {
        if (other.m_pScope != m_pScope) {
            m_pScope = other.m_pScope;
        }
        return *this;
    }
};

struct CScriptPropertyList {
    void* m_pData;
    CScriptPropertyList& operator=(const CScriptPropertyList& other);
};

class CScriptComponent : public CEntityComponent {
public:
    CScriptComponent();
    ~CScriptComponent();

    void* m_hScriptInstance;                            // +0x08
    CUtlVectorUltraConservative<void*> m_vecThinkFuncs; // +0x10
    int32_t m_nFlags;                                   // +0x18
    CScriptScopeRef m_hScope;                           // +0x20
    CScriptPropertyList m_vecProperties;                // +0x28
    CUtlSymbolLarge m_scriptClassName;                  // +0x30
};
static_assert(sizeof(CScriptComponent) == 0x38, "CScriptComponent size");

template void* SchemaVirtualValueClassDeleteOps<CScriptComponent>(int nOp, void* pDst, const void* pSrc);
