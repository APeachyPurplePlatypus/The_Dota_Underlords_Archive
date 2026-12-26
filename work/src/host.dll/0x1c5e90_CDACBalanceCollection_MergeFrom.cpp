// src: str "set_base" / "set_balance" / "CDACGameManager::HandleReload" (host.dll:0x1c5760..0x1c7780)
// Reconstructed CDACBalanceCollection<T> (LoadBaseSets, MergeFrom) and CDACDataSet<T>::~CDACDataSet()
// plus UtlMemory_Realloc (host.dll:0x2a01b0).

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

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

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
    const T* Base() const { return m_pMemory; }
    T& operator[](I i) { return m_pMemory[i]; }
    const T& operator[](I i) const { return m_pMemory[i]; }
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
    T& operator[](int i) { return m_Memory[i]; }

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

    int Find(const T& src) const {
        for (int i = 0; i < m_Size; ++i) {
            if (m_Memory[i] == src)
                return i;
        }
        return -1;
    }

    void FastRemove(int elem) {
        if (elem != m_Size - 1) {
            m_Memory[elem] = m_Memory[m_Size - 1];
        }
        --m_Size;
    }

    bool FindAndFastRemove(const T& src) {
        int elem = Find(src);
        if (elem != -1) {
            FastRemove(elem);
            return true;
        }
        return false;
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

struct CUtlString {
    char* m_pString;
};

struct KeyValues3 {
    uint64_t m_nTypeAndMeta;
    uint64_t m_nValue;
};

struct CKV3InlineCluster {
    void* m_pContext;
    uint64_t m_nUsedMask;
    KeyValues3 m_Values[63];
    CKV3InlineCluster* m_pNext;
    CKV3InlineCluster* m_pPrev;
};

struct CUtlBufferStorage {
    void* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;
    int m_nGet;
    int m_nPut;
    uint8_t m_nError;
    uint8_t m_nFlags;
    uint8_t m_nReserved;
    uint8_t m_nPad;
    int m_nTab;
    int m_nMaxPut;
    int m_nOffset;
    void* m_pGetOverflowFunc;
    void* m_pPutOverflowFunc;
    int m_nBytesWritten;
    int m_nBufferFlags;
};

static_assert(sizeof(CUtlBufferStorage) == 0x40, "CUtlBufferStorage size");

template <class T, int N>
struct CUtlMemoryFixedGrowable {
    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;
    T m_pFixedMemory[N];
};

struct CKV3SymbolTable {
    void* m_pFirst;
    void* m_pBuckets;
    int m_nBucketCount;
    int m_nCount;
    int m_nReserved;
    int m_nGrowthStep;
    bool m_bFlag;
    void* m_pFreeHead;
    void* m_pFreeTail;
};

static_assert(sizeof(CKV3SymbolTable) == 0x38, "CKV3SymbolTable size");

struct CUtlBlockMemoryStorage {
    int m_nBlockShift;
    int m_nBlockMask;
    int m_nPageShift;
    int m_nPageMask;
    int m_nReserved;
    int m_nPad0;
    void* m_pBlocks;
    int m_nBlockAllocationCount;
    int m_nBlockGrowSize;
    int m_nBlockSize;
    int m_nPad1;
};

static_assert(sizeof(CUtlBlockMemoryStorage) == 0x30, "CUtlBlockMemoryStorage size");

struct CKV3ContextTail {
    uint8_t m_nContextFlags;                             // +0x5b8
    uint8_t m_nReservedFlags[7];
    void* m_pBinaryBlobBase;
    void* m_pBinaryBlobEnd;
    void* m_pStringTableBase;
    void* m_pStringTableEnd;
    void* m_pErrorContext;
    void* m_pCustomAllocator;
    void* m_pSchemaBinding;
    void* m_pSchemaContext;
    void* m_pUserData;
    void* m_pFormatInfo;
    void* m_pDebugName;
    void* m_pParentContext;
    void* m_pRootValue;
    void* m_pAuxStorage;
};

static_assert(sizeof(CKV3ContextTail) == 0x78, "CKV3ContextTail size");

struct CKeyValues3Context {
    CKeyValues3Context* m_pRootContext;                  // +0x000
    CUtlBufferStorage m_BinaryData;                      // +0x008..+0x047
    CKV3InlineCluster m_InlineCluster;                   // +0x048..+0x457
    int m_nClusterCount;                                 // +0x458
    CUtlMemoryFixedGrowable<void*, 8> m_vecClusters;     // +0x460..+0x4af
    CKV3InlineCluster* m_pActiveCluster;                 // +0x4b0
    int m_nTableCount;                                   // +0x4b8
    CUtlMemoryFixedGrowable<void*, 4> m_vecTables;       // +0x4c0..+0x4ef
    void* m_pActiveTable;                                // +0x4f0
    int m_nArrayCount;                                   // +0x4f8
    CUtlMemoryFixedGrowable<void*, 4> m_vecArrays;       // +0x500..+0x52f
    CKV3SymbolTable m_SymbolTable;                       // +0x530..+0x567
    int m_nRawDataCount;                                 // +0x568
    void* m_pRawDataHead;                                // +0x570
    void* m_pRawDataTail;                                // +0x578
    void* m_pAllocator;                                  // +0x580
    CUtlBlockMemoryStorage m_StringPool;                 // +0x588..+0x5b7
    CKV3ContextTail m_Tail;                              // +0x5b8..+0x62f
};

static_assert(sizeof(CKeyValues3Context) == 0x630, "CKeyValues3Context size");

template <class T>
class CDACBalanceCollection {
public:
    CUtlString m_strName;                                // +0x000
    CKeyValues3Context m_kv3Context;                     // +0x008..+0x637
    CDACDataSet<T>* m_pSets[3];                          // +0x638..+0x64f
    CDACDataSet<T>* m_pActiveSet;                        // +0x650
    CUtlVector<CDACDataSet<T>*> m_vecOwnedSets;          // +0x658..+0x66f
    CUtlVector<CDACBalanceCollection<T>*> m_vecSources;  // +0x670..+0x687

    bool LoadSet(int nSetIndex, const char* pszSetName);
    bool LoadSetWithFlag(int nSetIndex, const char* pszSetName, int nFlag);
    bool LoadSetWithPtr(int nSetIndex, const char* pszSetName, void* pContext);
    bool MergeSet(CDACDataSet<T>** ppDstSet, CDACBalanceCollection<T>* pSource, CDACDataSet<T>** ppSrcSet);

    bool LoadBaseSets();
    bool LoadBaseSetsWithFlag(int nFlag);
    bool LoadBaseSetsWithPtr(void* pContext);

    bool MergeFrom(CDACBalanceCollection<T>* pSource);
    bool MergeFromWithFlag(CDACBalanceCollection<T>* pSource, int nFlag);
    bool MergeFromWithPtr(CDACBalanceCollection<T>* pSource, void* pContext);
};

static_assert(sizeof(CDACBalanceCollection<void>) == 0x688, "CDACBalanceCollection size");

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

template <class T>
bool CDACBalanceCollection<T>::MergeFrom(CDACBalanceCollection<T>* pSource) {
    m_vecSources.AddToTail(pSource);
    pSource->LoadSet(0, "set_base");
    pSource->LoadSet(1, "set_balance");
    for (int i = 0; i < 3; ++i) {
        if (!MergeSet(&m_pSets[i], pSource, &pSource->m_pSets[i]))
            return false;
        if (i != 0 && m_pSets[i] && m_pSets[i]->m_vecEntries.Count() == 0) {
            m_vecOwnedSets.FindAndFastRemove(m_pSets[i]);
            delete m_pSets[i];
            m_pSets[i] = nullptr;
        }
    }
    return true;
}

template <class T>
bool CDACBalanceCollection<T>::MergeFromWithFlag(CDACBalanceCollection<T>* pSource, int nFlag) {
    m_vecSources.AddToTail(pSource);
    pSource->LoadSetWithFlag(0, "set_base", nFlag);
    pSource->LoadSetWithFlag(1, "set_balance", nFlag);
    for (int i = 0; i < 3; ++i) {
        if (!MergeSet(&m_pSets[i], pSource, &pSource->m_pSets[i]))
            return false;
        if (i != 0 && m_pSets[i] && m_pSets[i]->m_vecEntries.Count() == 0) {
            m_vecOwnedSets.FindAndFastRemove(m_pSets[i]);
            delete m_pSets[i];
            m_pSets[i] = nullptr;
        }
    }
    return true;
}

template <class T>
bool CDACBalanceCollection<T>::MergeFromWithPtr(CDACBalanceCollection<T>* pSource, void* pContext) {
    m_vecSources.AddToTail(pSource);
    pSource->LoadSetWithPtr(0, "set_base", pContext);
    pSource->LoadSetWithPtr(1, "set_balance", pContext);
    for (int i = 0; i < 3; ++i) {
        if (!MergeSet(&m_pSets[i], pSource, &pSource->m_pSets[i]))
            return false;
        if (i != 0 && m_pSets[i] && m_pSets[i]->m_vecEntries.Count() == 0) {
            m_vecOwnedSets.FindAndFastRemove(m_pSets[i]);
            delete m_pSets[i];
            m_pSets[i] = nullptr;
        }
    }
    return true;
}

struct DAC_ModifierData_t;
template class CDACDataSet<DAC_ModifierData_t>;
template class CDACBalanceCollection<DAC_ModifierData_t>;
