// src: host.dll:0x27e200, 0x28cce0 (CKV3Table::~CKV3Table & CUtlVectorFixedGrowable dtors, 3-DLL shared, MSVC 14.36 /Ob3)
// Source 2 Tier1 KeyValues3 table destructor and CUtlVectorFixedGrowable<T, N> destructors.

#include <stdint.h>
#include <stddef.h>

class IMemAlloc {
public:
    virtual void* Alloc_Slot0(size_t nSize) = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_Slot2(void* pMem, size_t nSize) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free_Slot4(void* pMem) = 0;
    virtual void Free(void* pMem) = 0;
};

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

template <class T, class I = int>
class CUtlMemory {
public:
    enum {
        EXTERNAL_BUFFER_MARKER = 0x40000000,
        EXTERNAL_CONST_BUFFER_MARKER = 0x80000000,
        GROW_MASK = 0x3FFFFFFF,
        EXTERNAL_FLAGS = 0xC0000000
    };

    T* m_pMemory;
    int m_nAllocationCount;
    uint32_t m_nGrowSize;

    ~CUtlMemory() { Purge(); }

    bool IsExternallyAllocated() const { return (m_nGrowSize & EXTERNAL_FLAGS) != 0; }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <class T, int MAX_SIZE>
class CUtlMemoryFixedGrowable : public CUtlMemory<T> {
public:
    T m_pFixedMemory[MAX_SIZE];

    void Purge() {
        T* pFixed = m_pFixedMemory;
        if (this->m_nAllocationCount >= 0 && this->m_pMemory != pFixed) {
            if (this->m_pMemory && !this->IsExternallyAllocated()) {
                g_pMemAlloc->Free(this->m_pMemory);
            }
            uint32_t nGrow = this->m_nGrowSize & 0x3FFFFFFFu;
            this->m_pMemory = pFixed;
            this->m_nAllocationCount = MAX_SIZE;
            this->m_nGrowSize = nGrow | 0x80000000u;
        }
    }
};

template <class T, class A = CUtlMemory<T>>
class CUtlVector {
public:
    int m_Size;
    A m_Memory;

    ~CUtlVector() { Purge(); }

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }
};

template <class T, int MAX_SIZE>
class CUtlVectorFixedGrowable : public CUtlVector<T, CUtlMemoryFixedGrowable<T, MAX_SIZE>> {
public:
    ~CUtlVectorFixedGrowable();
};

template <class T, int MAX_SIZE>
CUtlVectorFixedGrowable<T, MAX_SIZE>::~CUtlVectorFixedGrowable() {}

struct KeyValues3;

struct CKV3Table {
    void* m_pContext;
    void* m_pHashTable;
    CUtlVectorFixedGrowable<uint32_t, 8> m_vecKeyHashes;
    CUtlVectorFixedGrowable<KeyValues3*, 8> m_vecValues;
    CUtlVectorFixedGrowable<const char*, 8> m_vecKeyNames;
    CUtlVectorFixedGrowable<uint8_t, 8> m_vecKeyTypes;

    ~CKV3Table();
};

static_assert(sizeof(CUtlMemory<void*>) == 0x10, "CUtlMemory size");
static_assert(offsetof(CKV3Table, m_vecKeyHashes) == 0x10, "CKV3Table::m_vecKeyHashes");
static_assert(offsetof(CKV3Table, m_vecValues) == 0x48, "CKV3Table::m_vecValues");
static_assert(offsetof(CKV3Table, m_vecKeyNames) == 0xa0, "CKV3Table::m_vecKeyNames");
static_assert(offsetof(CKV3Table, m_vecKeyTypes) == 0xf8, "CKV3Table::m_vecKeyTypes");
static_assert(sizeof(CKV3Table) == 0x118, "CKV3Table size");

CKV3Table::~CKV3Table() {}

template CUtlVectorFixedGrowable<void*, 4>::~CUtlVectorFixedGrowable();
template CUtlVectorFixedGrowable<void*, 5>::~CUtlVectorFixedGrowable();
template CUtlVectorFixedGrowable<void*, 32>::~CUtlVectorFixedGrowable();
