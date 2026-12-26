// src: RTTI (.?AVCNavGeneratorAAQuad@@ in server.dll:0xa15220 caller of 0xa49ae0 -> 0xa49e10 -> 0xa4d5a0);
//      public Source SDK tier1/utlhashtable.h (CUtlHashtable::DoRealloc).
// Reconstructed Source 2 server CUtlHashtable::DoRealloc instantiations for 40-byte (0x2c entry) and 48-byte (0x34 entry) KV tables.

#include <malloc.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier1/utlmemory.h"

// src: guess - 32-byte 8-byte-aligned value struct in CNavGeneratorAAQuad (+0xa0 hashtable, server.dll:0xa15220, 0xa49ae0)
struct NavGenAAQuadCellValue_t {
    void* m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;
    void* m_pAuxData;
    int32_t m_nAuxCount;
    int32_t m_nAuxFlags;
};

// src: guess - 40-byte 8-byte-aligned value struct in nav generation hashtable (server.dll:0xa204be -> 0xa493f0 -> 0xa4a460 -> 0xa4f760)
struct NavGenEdgeGroupValue_t {
    void* m_pPrimary;
    int32_t m_nPrimaryCount;
    int32_t m_nPrimaryCapacity;
    void* m_pSecondary;
    int32_t m_nSecondaryCount;
    int32_t m_nSecondaryCapacity;
    uint64_t m_nMask;
};

template <class K, class V>
struct CUtlKeyValuePair {
    K m_key;
    V m_value;
};

template <class KeyT, class ValueT>
class CUtlHashtableEntry {
public:
    typedef CUtlKeyValuePair<KeyT, ValueT> KVPair;
    typedef int32_t storage_t;

    enum {
        FLAG_FREE = 0x80000000,
        FLAG_LAST = 0x40000000,
        MASK_HASH = 0x3FFFFFFF
    };

    storage_t flags_and_hash;
    storage_t data[(sizeof(KVPair) + sizeof(storage_t) - 1) / sizeof(storage_t)];

    bool IsValid() const { return flags_and_hash >= 0; }
    void MarkInvalid() { flags_and_hash = (storage_t)FLAG_FREE; }
    void MoveDataFrom(CUtlHashtableEntry& src) {
        storage_t* __restrict srcData = &src.data[0];
        for (int i = 0; i < sizeof(data) / sizeof(data[0]); ++i) {
            data[i] = srcData[i];
        }
    }
};

static_assert(sizeof(NavGenAAQuadCellValue_t) == 32, "NavGenAAQuadCellValue_t size");
static_assert(sizeof(CUtlHashtableEntry<uint32_t, NavGenAAQuadCellValue_t>) == 0x2c, "0x2c entry size");
static_assert(sizeof(NavGenEdgeGroupValue_t) == 40, "NavGenEdgeGroupValue_t size");
static_assert(sizeof(CUtlHashtableEntry<uint64_t, NavGenEdgeGroupValue_t>) == 0x34, "0x34 entry size");

template <class T> struct DefaultHashFunctor {};
template <class T> struct DefaultEqualFunctor {};

static inline unsigned int SmallestPowerOfTwoGreaterOrEqual(unsigned int x) {
    x -= 1;
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    return x + 1;
}

template <class T>
static inline void SwapValues(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}

template <class T, class I>
static inline void SwapUtlMemory(CUtlMemory<T, I>& a, CUtlMemory<T, I>& b) {
    SwapValues(a.m_nGrowSize, b.m_nGrowSize);
    SwapValues(a.m_pMemory, b.m_pMemory);
    SwapValues(a.m_nAllocationCount, b.m_nAllocationCount);
}

#define ALIGN_VALUE(val, alignment) (((val) + (alignment) - 1) & ~((alignment) - 1))
#define stackalloc_aligned(_size, _align) \
    ((void*)(((uintptr_t)_alloca(ALIGN_VALUE((_size) + (_align), (_align))) + (_align)) & ~((uintptr_t)(_align) - 1)))

template <class KeyT, class ValueT, class KeyHashT = DefaultHashFunctor<KeyT>, class KeyIsEqualT = DefaultEqualFunctor<KeyT>, class AltKeyT = KeyT>
class CUtlHashtable {
public:
    typedef CUtlHashtableEntry<KeyT, ValueT> entry_t;

    CUtlMemory<entry_t> m_table; // +0x00
    int m_nUsed;                 // +0x10
    int m_nMinSize;              // +0x14
    bool m_bSizeLocked;          // +0x18
    KeyIsEqualT m_eq;            // +0x19
    KeyHashT m_hash;             // +0x1a

    void DoRealloc(int size);
    int DoInsertUnconstructed(unsigned int h, bool allowGrow);
};

template <class KeyT, class ValueT, class KeyHashT, class KeyIsEqualT, class AltKeyT>
void CUtlHashtable<KeyT, ValueT, KeyHashT, KeyIsEqualT, AltKeyT>::DoRealloc(int size) {
    size = (m_nMinSize > size) ? m_nMinSize : size;
    size = (int)SmallestPowerOfTwoGreaterOrEqual((unsigned int)size);

    CUtlMemory<entry_t> oldTable;
    bool bFreeOldEntries = false;
    entry_t* __restrict oldEntries = nullptr;
    bool bExternal = m_table.IsExternallyAllocated();
    int oldSize = m_table.Count();

    if (bExternal) {
        size_t nOldBytes = oldSize * sizeof(entry_t);
        if (nOldBytes < 16384) {
            oldEntries = (entry_t*)stackalloc_aligned(nOldBytes, 16);
        } else {
            oldEntries = (entry_t*)g_pMemAlloc->Alloc(nOldBytes);
            bFreeOldEntries = true;
        }
        memcpy(oldEntries, m_table.Base(), nOldBytes);
        m_table.Purge();
    } else {
        SwapUtlMemory(m_table, oldTable);
        oldEntries = oldTable.Base();
    }

    m_table.EnsureCapacity(size);
    entry_t* table = m_table.Base();
    for (int i = 0; i < m_table.Count(); ++i) {
        table[i].MarkInvalid();
    }

    int nRemaining = m_nUsed;
    m_nUsed = 0;
    for (int i = oldSize - 1; i >= 0; --i) {
        if (oldEntries[i].IsValid()) {
            int newIdx = DoInsertUnconstructed(oldEntries[i].flags_and_hash, false);
            table[newIdx].MoveDataFrom(oldEntries[i]);
            if (--nRemaining == 0) {
                break;
            }
        }
    }

    if (bFreeOldEntries) {
        g_pMemAlloc->Free(oldEntries);
    }
}

template void CUtlHashtable<uint32_t, NavGenAAQuadCellValue_t>::DoRealloc(int);
template void CUtlHashtable<uint64_t, NavGenEdgeGroupValue_t>::DoRealloc(int);
