// src: str "set_base" / "set_balance" (host.dll:0x1c5760..0x1c59a5, 0x1c74c0, 0x27ebc0, 0x2a01b0)
// Reconstructed Source 2 CDACDataSet<T>::~CDACDataSet() [704 B], CDACBalanceCollection<T>::LoadBaseSets,
// UtlMemory_Realloc [120 B, 3-DLL], and CUtlVector<T*>::AddToTail [231 B coalesced, 3-DLL].

#include <stdint.h>
#include <stddef.h>
#include <string.h>

class IMemAlloc {
public:
    virtual void* Alloc_Slot0(size_t nSize) = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_Slot2(void* pMem, size_t nSize) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free_Slot4(void* pMem) = 0;
    virtual void Free(void* pMem) = 0;
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

int UtlMemory_CalcNewAllocationCount(int nAllocationCount, int nGrowSize, int nNewSize, int nBytesItem);
void* UtlMemory_Realloc(void* pMem, bool bCanRealloc, size_t nNewBytes, size_t nOldBytes);

void* UtlMemory_ReallocImpl(void* pMem, bool bCanRealloc, size_t nNewBytes, size_t nOldBytes) {
    if (bCanRealloc && pMem) {
        return g_pMemAlloc->Realloc(pMem, nNewBytes);
    }
    void* pNewMem = g_pMemAlloc->Alloc(nNewBytes);
    if (pMem) {
        memmove(pNewMem, pMem, nOldBytes);
    }
    return pNewMem;
}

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
    int m_nGrowSize;

    ~CUtlMemory() {
        Purge();
    }

    T* Base() { return m_pMemory; }
    T& operator[](I i) { return m_pMemory[i]; }
    int NumAllocated() const { return m_nAllocationCount; }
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

    void Grow(int num = 1) {
        if (m_nGrowSize & EXTERNAL_BUFFER_MARKER)
            return;

        int nAllocationRequested = m_nAllocationCount + num;
        int nNewAllocationCount = UtlMemory_CalcNewAllocationCount(
            m_nAllocationCount, m_nGrowSize & GROW_MASK, nAllocationRequested, sizeof(T));

        if ((int)(I)nNewAllocationCount < nAllocationRequested) {
            if ((int)(I)nNewAllocationCount == 0 && (int)(I)(nNewAllocationCount - 1) >= nAllocationRequested) {
                --nNewAllocationCount;
            } else {
                if ((int)(I)nAllocationRequested != nAllocationRequested) {
                    return;
                }
                while ((int)(I)nNewAllocationCount < nAllocationRequested) {
                    nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
                }
            }
        }

        m_pMemory = (T*)UtlMemory_Realloc(
            m_pMemory,
            (m_nGrowSize & EXTERNAL_FLAGS) == 0,
            (size_t)nNewAllocationCount * sizeof(T),
            (size_t)m_nAllocationCount * sizeof(T));

        if (m_nGrowSize & EXTERNAL_FLAGS) {
            m_nGrowSize &= GROW_MASK;
        }
        m_nAllocationCount = nNewAllocationCount;
    }
};

template <class T, class A = CUtlMemory<T>>
class CUtlVector {
public:
    int m_Size;
    A m_Memory;

    ~CUtlVector() {
        Purge();
    }

    int Count() const { return m_Size; }
    T* Base() { return m_Memory.Base(); }

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    int AddToTail(const T& src) {
        int elem = m_Size;
        if (elem == m_Memory.NumAllocated()) {
            m_Memory.Grow(1);
        }
        m_Size++;
        m_Memory[elem] = src;
        return elem;
    }
};

class CLargeVarBitVec {
public:
    int m_numBits;
    int m_numInts;
    uint32_t* m_pInts;
    uint32_t m_iBitStringStorage;
    uint32_t m_nReserved;

    void Resize(int nBits);

    ~CLargeVarBitVec() {
        if (m_numInts > 1) {
            g_pMemAlloc->Free(m_pInts);
        }
        m_pInts = nullptr;
    }
};

static_assert(sizeof(CLargeVarBitVec) == 0x18, "CLargeVarBitVec size");

template <class K, class V>
class CUtlHashMap {
public:
    struct Node_t {
        K m_key;
        V m_elem;
        int m_iNextNode;
    };

    CUtlVector<int> m_vecHashBuckets;
    CLargeVarBitVec m_bitsMigratedBuckets;
    CUtlMemory<Node_t> m_memNodes;
    int m_iNodeFreeListHead;
    int m_cElements;
    int m_nMaxElement;
    int m_nMinRehashedBucket;
    int m_nMaxRehashedBucket;

    void RemoveAll() {
        m_nMinRehashedBucket = m_vecHashBuckets.Count();
        m_cElements = 0;
        m_nMaxElement = 0;
        m_iNodeFreeListHead = -1;
        m_nMaxRehashedBucket = -1;
        m_bitsMigratedBuckets.Resize(0);
        memset(m_vecHashBuckets.Base(), 0xFF, (size_t)m_vecHashBuckets.Count() * sizeof(int));
    }

    ~CUtlHashMap() {
        RemoveAll();
    }
};

static_assert(sizeof(CUtlHashMap<uint64_t, void*>) == 0x58, "CUtlHashMap size");

template <class T>
struct CDACDataSet {
    CUtlVector<T*> m_vecEntries;
    CUtlHashMap<uint64_t, T*> m_mapById;
    CUtlHashMap<const char*, T*> m_mapByName;
    CUtlVector<void*> m_vecExtra;

    ~CDACDataSet();
};

template <class T>
CDACDataSet<T>::~CDACDataSet() {}

static_assert(sizeof(CDACDataSet<void>) == 0xe0, "CDACDataSet size");

template <class T>
class CDACBalanceCollection {
public:
    bool LoadSet(int nSetIndex, const char* pszSetName);
    bool LoadSetWithFlag(int nSetIndex, const char* pszSetName, int nFlag);
    bool LoadSetWithPtr(int nSetIndex, const char* pszSetName, void* pContext);

    bool LoadBaseSets();
    bool LoadBaseSetsWithFlag(int nFlag);
    bool LoadBaseSetsWithPtr(void* pContext);
};

template <class T>
bool CDACBalanceCollection<T>::LoadBaseSets() {
    LoadSet(0, "set_base");
    LoadSet(1, "set_balance");
    return true;
}

template <class T>
bool CDACBalanceCollection<T>::LoadBaseSetsWithFlag(int nFlag) {
    LoadSetWithFlag(0, "set_base", nFlag);
    LoadSetWithFlag(1, "set_balance", nFlag);
    return true;
}

template <class T>
bool CDACBalanceCollection<T>::LoadBaseSetsWithPtr(void* pContext) {
    LoadSetWithPtr(0, "set_base", pContext);
    LoadSetWithPtr(1, "set_balance", pContext);
    return true;
}

struct DAC_ModifierData_t;
template class CDACDataSet<DAC_ModifierData_t>;
template bool CDACBalanceCollection<DAC_ModifierData_t>::LoadBaseSets();
template bool CDACBalanceCollection<DAC_ModifierData_t>::LoadBaseSetsWithFlag(int);
template bool CDACBalanceCollection<DAC_ModifierData_t>::LoadBaseSetsWithPtr(void*);
template int CUtlVector<void*>::AddToTail(void* const&);
