// src: host.dll:0x27fe60, 0x1bc6f0 (Tier1 CUtlHashtable<K, V>::DoInsertUnchecked, 3-DLL shared, MSVC 14.36 /Ob3)
// Source 2 Tier1 CUtlHashtable<KeyT, ValueT>::DoInsertUnchecked across host.dll, server.dll, and client.dll.

#include <stdint.h>
#include <stddef.h>

template <class T>
struct CUtlMemory {
    T* m_pMemory;
    int m_nAllocationCount;
    uint32_t m_nGrowSize;

    int NumAllocated() const { return m_nAllocationCount; }
    T* Base() { return m_pMemory; }
};

template <class KeyT, class ValueT>
struct CUtlHashtableEntry {
    uint32_t m_flagsAndHash;
    KeyT m_key;
    ValueT m_value;
};

template <class KeyT>
struct CUtlHashtableEntry<KeyT, void> {
    uint32_t m_flagsAndHash;
    KeyT m_key;
};

template <class KeyT, class ValueT>
class CUtlHashtable {
public:
    typedef CUtlHashtableEntry<KeyT, ValueT> Entry_t;

    CUtlMemory<Entry_t> m_table;
    int m_nUsed;
    int m_nMinSize;
    bool m_bSizeLocked;

    void DoRealloc(int size);
    void BumpEntry(unsigned int idx);
    int DoInsertUnchecked(uint32_t hash, bool bAllowRealloc);
};

template <class KeyT, class ValueT>
int CUtlHashtable<KeyT, ValueT>::DoInsertUnchecked(uint32_t hash, bool bAllowRealloc) {
    if (bAllowRealloc && !m_bSizeLocked) {
        if ((m_nUsed + 1) * 4 > m_table.NumAllocated() * 3) {
            DoRealloc(((m_nUsed + 1) * 4) / 3);
        }
    }
    ++m_nUsed;
    unsigned int nMask = (unsigned int)(m_table.NumAllocated() - 1);
    uint32_t nFlagsAndHash = (hash & 0x3FFFFFFFu) | 0x40000000u;
    unsigned int idx = hash & nMask;
    Entry_t* pTable = m_table.Base();
    uint32_t nExisting = pTable[idx].m_flagsAndHash;
    if (((nExisting & nMask) | (unsigned int)((int)nExisting >> 31)) == idx) {
        nFlagsAndHash &= ~0x40000000u;
        BumpEntry(idx);
    } else if ((int)nExisting >= 0) {
        BumpEntry(idx);
    }
    pTable[idx].m_flagsAndHash = nFlagsAndHash;
    return (int)idx;
}

// Value payload layouts matching distinct CUtlHashtable<K, V> entry strides across host/server/client.
struct UtlHashtableVal8_t { uint32_t a, b; };
struct UtlHashtableVal12_t { uint32_t a, b, c; };
struct UtlHashtableVal20_t { uint32_t a, b, c, d, e; };
struct UtlHashtableVal28_t { UtlHashtableVal12_t lo; UtlHashtableVal12_t hi; uint32_t tail; };
struct UtlHashtableVal36_t { UtlHashtableVal20_t lo; UtlHashtableVal12_t hi; uint32_t tail; };
struct UtlHashtableVal44_t { UtlHashtableVal20_t lo; UtlHashtableVal20_t hi; uint32_t tail; };
struct UtlHashtableVal60_t { UtlHashtableVal28_t lo; UtlHashtableVal28_t hi; uint32_t tail; };
struct UtlHashtableVal72_t { UtlHashtableVal36_t lo; UtlHashtableVal36_t hi; };

static_assert(sizeof(CUtlHashtableEntry<uint32_t, void>) == 8, "Entry 8");
static_assert(sizeof(CUtlHashtableEntry<uint32_t, uint32_t>) == 12, "Entry 12");
static_assert(sizeof(CUtlHashtableEntry<uint32_t, UtlHashtableVal8_t>) == 16, "Entry 16");
static_assert(sizeof(CUtlHashtableEntry<uint32_t, UtlHashtableVal12_t>) == 20, "Entry 20");
static_assert(sizeof(CUtlHashtableEntry<uint32_t, UtlHashtableVal20_t>) == 28, "Entry 28");
static_assert(sizeof(CUtlHashtableEntry<uint32_t, UtlHashtableVal28_t>) == 36, "Entry 36");
static_assert(sizeof(CUtlHashtableEntry<uint32_t, UtlHashtableVal36_t>) == 44, "Entry 44");
static_assert(sizeof(CUtlHashtableEntry<uint32_t, UtlHashtableVal44_t>) == 52, "Entry 52");
static_assert(sizeof(CUtlHashtableEntry<uint32_t, UtlHashtableVal60_t>) == 68, "Entry 68");
static_assert(sizeof(CUtlHashtableEntry<uint32_t, UtlHashtableVal72_t>) == 80, "Entry 80");

template int CUtlHashtable<uint32_t, void>::DoInsertUnchecked(uint32_t, bool);
template int CUtlHashtable<uint32_t, uint32_t>::DoInsertUnchecked(uint32_t, bool);
template int CUtlHashtable<uint32_t, UtlHashtableVal8_t>::DoInsertUnchecked(uint32_t, bool);
template int CUtlHashtable<uint32_t, UtlHashtableVal12_t>::DoInsertUnchecked(uint32_t, bool);
template int CUtlHashtable<uint32_t, UtlHashtableVal20_t>::DoInsertUnchecked(uint32_t, bool);
template int CUtlHashtable<uint32_t, UtlHashtableVal28_t>::DoInsertUnchecked(uint32_t, bool);
template int CUtlHashtable<uint32_t, UtlHashtableVal36_t>::DoInsertUnchecked(uint32_t, bool);
template int CUtlHashtable<uint32_t, UtlHashtableVal44_t>::DoInsertUnchecked(uint32_t, bool);
template int CUtlHashtable<uint32_t, UtlHashtableVal60_t>::DoInsertUnchecked(uint32_t, bool);
template int CUtlHashtable<uint32_t, UtlHashtableVal72_t>::DoInsertUnchecked(uint32_t, bool);
