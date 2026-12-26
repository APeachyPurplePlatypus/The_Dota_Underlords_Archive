#pragma once
// src: public SDK 2013 tier1/utlhashtable.h (CUtlHashtableEntry, CUtlHashtable, CUtlStableHashtable) and
//      tier1/generichash.h (HashString). The bodies are Valve's; the one difference of this build is that an insert
//      only grows the table and never shrinks it (server.dll:0x8925ef..0x89261c), DoLookup has a form without the "previous in chain" result
//      (0x891e00 has three parameters) and the ideal
//      index takes the hash in the width of the flag word (0x892624 movzx).
// This is the form with the 16-bit flag word (server.dll:0xb3960, 0x8914d0..0x892ac4). Do not include it together with
// tier1/utlhashtable.h, which declares the same class for the 32-bit flag word only.
#include <malloc.h>
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <type_traits>

#include "utllinkedlist.h"

// src: tier0/platform.h, the 16-byte aligned form of this build (server.dll:0x72004f..0x720084); the same text as in convar.h
#ifndef stackalloc
#define stackalloc(_size) ((void*)((((uintptr_t)_alloca((((_size) + 16) + 15) & ~15)) + 16) & ~(uintptr_t)15))
#endif

typedef unsigned int UtlHashHandle_t;

struct empty_t {};
struct undefined_t;

template <bool bFirst, class A, class B> struct CTypeSelect { typedef A type; };
template <class A, class B> struct CTypeSelect<false, A, B> { typedef B type; };

// src: public SDK tier1/generichash.h HashString; server.dll:0x8914dd..0x89151e
inline unsigned int HashString(const char* pszKey) {
    unsigned int h = 2166136261u;
    for (; *pszKey; ++pszKey) {
        unsigned int c = (unsigned char)*pszKey;
        h = (h ^ c) * 16777619;
    }
    return (h ^ (h << 17)) + (h >> 21);
}

// src: public SDK tier1/generichash.h Mix32HashFunctor; server.dll:0xb3960
struct Mix32HashFunctor {
    unsigned int operator()(uint32_t n) const {
        n = (n + 0x7ed55d16) + (n << 12);
        n = (n ^ 0xc761c23c) ^ (n >> 19);
        n = (n + 0x165667b1) + (n << 5);
        n = (n + 0xd3a2646c) ^ (n << 9);
        n = (n + 0xfd7046c5) + (n << 3);
        n = (n ^ 0xb55a4f09) ^ (n >> 16);
        return n;
    }
};

template <class T> struct DefaultHashFunctor {
    unsigned int operator()(T key) const { return Mix32HashFunctor()((uint32_t)key); }
};
template <> struct DefaultHashFunctor<const char*> {
    unsigned int operator()(const char* pszKey) const { return HashString(pszKey); }
};
// src: public SDK tier1/generichash.h DefaultEqualFunctor with tier0/platform.h ArgumentTypeInfo: a class is compared through
//      references, anything else by value (client.dll:0x6d6220 reads the two fields of its key one by one)
template <class T> struct DefaultEqualFunctor {
    typedef typename CTypeSelect<std::is_class<T>::value, const T&, T>::type Arg_t;
    bool operator()(Arg_t a, Arg_t b) const { return a == b; }
};
template <> struct DefaultEqualFunctor<const char*> {
    bool operator()(const char* a, const char* b) const { return strcmp(a, b) == 0; }
};

template <class K, class V> class CUtlKeyValuePair {
public:
    K m_key;
    V m_value;
    template <class KeyInit, class ValueInit> CUtlKeyValuePair(const KeyInit& k, const ValueInit& v) : m_key(k), m_value(v) {}
    template <class KeyInit> explicit CUtlKeyValuePair(const KeyInit& k) : m_key(k) {}
    V& GetValue() { return m_value; }
    const V& GetValue() const { return m_value; }
};
template <class K> class CUtlKeyValuePair<K, empty_t> {
public:
    K m_key;
    template <class KeyInit> CUtlKeyValuePair(const KeyInit& k, empty_t) : m_key(k) {}
    template <class KeyInit> explicit CUtlKeyValuePair(const KeyInit& k) : m_key(k) {}
    const K& GetValue() const { return m_key; }
};

template <class KeyT, class ValueT = empty_t> class CUtlHashtableEntry {
public:
    typedef CUtlKeyValuePair<KeyT, ValueT> KVPair;

    enum { INT16_STORAGE = (sizeof(KVPair) <= 2) };
    typedef typename CTypeSelect<INT16_STORAGE, int16_t, int32_t>::type storage_t;

    enum {
        FLAG_FREE = INT16_STORAGE ? 0x8000 : 0x80000000, // must be high bit for IsValid and IdealIndex to work
        FLAG_LAST = INT16_STORAGE ? 0x4000 : 0x40000000,
        MASK_HASH = INT16_STORAGE ? 0x3FFF : 0x3FFFFFFF
    };

    storage_t flags_and_hash;
    storage_t data[(sizeof(KVPair) + sizeof(storage_t) - 1) / sizeof(storage_t)];

    bool IsValid() const { return flags_and_hash >= 0; }
    void MarkInvalid() { int32_t flag = FLAG_FREE; flags_and_hash = (storage_t)flag; }
    const KVPair* Raw() const { return reinterpret_cast<const KVPair*>(&data[0]); }
    const KVPair* operator->() const { return reinterpret_cast<const KVPair*>(&data[0]); }
    KVPair* Raw() { return reinterpret_cast<KVPair*>(&data[0]); }
    KVPair* operator->() { return reinterpret_cast<KVPair*>(&data[0]); }

    // Returns the ideal index of the data in this slot, or all bits set if invalid
    uint32_t IdealIndex(uint32_t slotmask) const { return IdealIndex(flags_and_hash, slotmask) | ((int32_t)flags_and_hash >> 31); }

    // 16-bit hashes are too narrow for large hashtables, so the hash bits are duplicated.
    // The SDK has int16 / int32 here; this build multiplies in 32 bits (server.dll:0xb39ea and eax,0x3fff; imul edi,eax,0x4001).
    typedef typename CTypeSelect<INT16_STORAGE, uint16_t, undefined_t>::type uint32_if16BitStorage;
    typedef typename CTypeSelect<INT16_STORAGE, undefined_t, uint32_t>::type uint32_if32BitStorage;
    static uint32_t IdealIndex(uint32_if16BitStorage h, uint32_t m) { uint32_t n = h & MASK_HASH; n *= MASK_HASH + 2; return n & m; }
    static uint32_t IdealIndex(uint32_if32BitStorage h, uint32_t m) { return h & m; }

    void MoveDataFrom(CUtlHashtableEntry& src) {
        storage_t* __restrict srcData = &src.data[0];
        for (int i = 0; i < sizeof(data) / sizeof(data[0]); ++i) { data[i] = srcData[i]; }
    }
};

// src: public SDK mathlib SmallestPowerOfTwoGreaterOrEqual, expanded in DoRealloc
inline unsigned int UtlHashtableTableSize(unsigned int x) {
    x -= 1;
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    return x + 1;
}

// src: public SDK CUtlMemory::Swap (V_swap of the grow size, the pointer and the count), expanded in DoRealloc
template <class T> inline void UtlHashtableSwap(T& a, T& b) { T tmp = a; a = b; b = tmp; }
template <class T> inline void UtlHashtableSwapMemory(CUtlMemory<T>& a, CUtlMemory<T>& b) {
    UtlHashtableSwap(a.m_nGrowSize, b.m_nGrowSize);
    UtlHashtableSwap(a.m_pMemory, b.m_pMemory);
    UtlHashtableSwap(a.m_nAllocationCount, b.m_nAllocationCount);
}

template <class KeyT, class ValueT = empty_t, class KeyHashT = DefaultHashFunctor<KeyT>, class KeyIsEqualT = DefaultEqualFunctor<KeyT>, class AlternateKeyT = KeyT>
class CUtlHashtable {
public:
    typedef UtlHashHandle_t handle_t;

    typedef CUtlKeyValuePair<KeyT, ValueT> KVPair;
    typedef CUtlHashtableEntry<KeyT, ValueT> entry_t;

    enum { FLAG_FREE = entry_t::FLAG_FREE };
    enum { FLAG_LAST = entry_t::FLAG_LAST };
    enum { MASK_HASH = entry_t::MASK_HASH };

    CUtlMemory<entry_t> m_table; // +0x00
    int m_nUsed;                 // +0x10
    int m_nMinSize;              // +0x14
    bool m_bSizeLocked;          // +0x18
    KeyIsEqualT m_eq;            // +0x19 (empty)
    KeyHashT m_hash;             // +0x1a (empty)

    void DoRealloc(int size);
    void BumpEntry(unsigned int idx);
    int DoInsertUnconstructed(unsigned int h, bool allowGrow);
    template <class KeyParamT> handle_t DoInsert(KeyParamT k, unsigned int h);
    template <class KeyParamT> handle_t DoInsert(KeyParamT k, unsigned int h, bool* pDidInsert);
    template <class KeyParamT, class ValueParamT> handle_t DoInsert(KeyParamT k, ValueParamT v, unsigned int h);
    template <class KeyParamT, class ValueParamT> handle_t DoInsert(KeyParamT k, ValueParamT v, unsigned int h, bool* pDidInsert);
    template <class KeyParamT> handle_t DoInsertNoCheck(KeyParamT k, ValueT v, unsigned int h);
    template <class KeyParamT> handle_t DoLookup(KeyParamT x, unsigned int h) const;
    template <class KeyParamT> handle_t DoLookup(KeyParamT x, unsigned int h, handle_t* pPreviousInChain) const;
    template <class KeyParamT> int DoRemove(KeyParamT x, unsigned int h);

    KeyHashT& GetHashRef() { return m_hash; }
    KeyIsEqualT& GetEqualRef() { return m_eq; }
    KeyHashT const& GetHashRef() const { return m_hash; }
    KeyIsEqualT const& GetEqualRef() const { return m_eq; }

    CUtlHashtable& operator=(CUtlHashtable const& src);
    void RemoveAll();
    void Purge() {
        RemoveAll();
        m_table.Purge();
    }
    void Reserve(int expected) {
        if (expected > m_nUsed) {
            DoRealloc(expected * 4 / 3);
        }
    }

    static handle_t InvalidHandle() { return (handle_t)-1; }
    handle_t Find(KeyT k) const { return DoLookup<KeyT>(k, m_hash(k)); }

    KeyT const& Key(handle_t idx) const { return m_table[idx]->m_key; }
    const KeyT& operator[](handle_t idx) const { return m_table[idx]->GetValue(); }
};

// Allocate a table of at least the given size and move all entries over. The entries of an external buffer are copied to a
// temporary block first, because the table may take a new block only after giving that buffer up.
template <class KeyT, class ValueT, class KeyHashT, class KeyIsEqualT, class AltKeyT>
void CUtlHashtable<KeyT, ValueT, KeyHashT, KeyIsEqualT, AltKeyT>::DoRealloc(int size) {
    size = (m_nMinSize > size) ? m_nMinSize : size;
    size = (int)UtlHashtableTableSize((unsigned int)size);

    CUtlMemory<entry_t> oldTable;
    bool bFreeOldEntries = false;
    entry_t* __restrict oldEntries = nullptr;
    bool bExternal = m_table.IsExternallyAllocated();
    int oldSize = m_table.Count();
    if (bExternal) {
        if (oldSize * sizeof(entry_t) < 16384) {
            oldEntries = (entry_t*)stackalloc(oldSize * sizeof(entry_t));
        } else {
            oldEntries = (entry_t*)g_pMemAlloc->Alloc(oldSize * sizeof(entry_t));
            bFreeOldEntries = true;
        }
        memcpy(oldEntries, m_table.Base(), oldSize * sizeof(entry_t));
        m_table.Purge();
    } else {
        UtlHashtableSwapMemory(m_table, oldTable);
        oldEntries = oldTable.Base();
    }

    m_table.EnsureCapacity(size);
    entry_t* table = m_table.Base();
    for (int i = 0; i < m_table.Count(); ++i) {
        table[i].MarkInvalid();
    }

    int nLeftToMove = m_nUsed;
    m_nUsed = 0;
    for (int i = oldSize - 1; i >= 0; --i) {
        if (oldEntries[i].IsValid()) {
            int newIdx = DoInsertUnconstructed(oldEntries[i].flags_and_hash, false);
            table[newIdx].MoveDataFrom(oldEntries[i]);
            if (--nLeftToMove == 0) {
                break;
            }
        }
    }

    if (bFreeOldEntries) {
        g_pMemAlloc->Free(oldEntries);
    }
}

// Move an existing entry to a free slot, leaving a hole behind
template <class KeyT, class ValueT, class KeyHashT, class KeyIsEqualT, class AltKeyT>
void CUtlHashtable<KeyT, ValueT, KeyHashT, KeyIsEqualT, AltKeyT>::BumpEntry(unsigned int idx) {
    entry_t* table = m_table.Base();
    unsigned int slotmask = m_table.Count() - 1;
    typename entry_t::storage_t new_flags_and_hash = table[idx].flags_and_hash & (FLAG_LAST | MASK_HASH);

    unsigned int chainid = entry_t::IdealIndex(new_flags_and_hash, slotmask);

    // Look for empty slots scanning forward, stripping FLAG_LAST as we go.
    // Note: this potentially strips FLAG_LAST from table[idx] if we pass it
    int newIdx = chainid; // start at ideal slot
    for (;; newIdx = (newIdx + 1) & slotmask) {
        if (table[newIdx].IdealIndex(slotmask) == chainid) {
            if (table[newIdx].flags_and_hash & FLAG_LAST) {
                table[newIdx].flags_and_hash &= ~FLAG_LAST;
                new_flags_and_hash |= FLAG_LAST;
            }
            continue;
        }
        if (table[newIdx].IsValid()) {
            continue;
        }
        break;
    }

    // Did we pick something closer to the ideal slot, leaving behind a
    // FLAG_LAST bit on the current slot because we didn't scan past it?
    if (table[idx].flags_and_hash & FLAG_LAST) {
        // Scan backwards from old to new location, depositing FLAG_LAST on the first match we find.
        int scan = (idx + slotmask) & slotmask;
        while (scan != newIdx) {
            if (table[scan].IdealIndex(slotmask) == chainid) {
                table[scan].flags_and_hash |= FLAG_LAST;
                new_flags_and_hash &= ~FLAG_LAST;
                break;
            }
            scan = (scan + slotmask) & slotmask;
        }
    }

    // Move entry to the free slot we found, leaving a hole at idx
    table[newIdx].flags_and_hash = new_flags_and_hash;
    table[newIdx].MoveDataFrom(table[idx]);
    table[idx].MarkInvalid();
}

// Insert a value at the root position for that value's hash chain.
template <class KeyT, class ValueT, class KeyHashT, class KeyIsEqualT, class AltKeyT>
int CUtlHashtable<KeyT, ValueT, KeyHashT, KeyIsEqualT, AltKeyT>::DoInsertUnconstructed(unsigned int h, bool allowGrow) {
    if (allowGrow && !m_bSizeLocked) {
        // Keep the load factor below .75
        int newSize = m_nUsed + 1;
        if (newSize * 4 > m_table.Count() * 3) {
            DoRealloc(newSize * 4 / 3);
        }
    }
    ++m_nUsed;

    entry_t* table = m_table.Base();
    unsigned int slotmask = m_table.Count() - 1;
    typename entry_t::storage_t new_flags_and_hash = FLAG_LAST | (h & MASK_HASH);
    unsigned int idx = entry_t::IdealIndex(h, slotmask);
    if (table[idx].IdealIndex(slotmask) == idx) {
        // There is already an entry in this chain.
        new_flags_and_hash &= ~FLAG_LAST;
        BumpEntry(idx);
    } else if (table[idx].IsValid()) {
        // Somebody else is living in our ideal index but does not belong
        // to our entry chain; move it out of the way, start a new chain.
        BumpEntry(idx);
    }
    table[idx].flags_and_hash = new_flags_and_hash;
    return idx;
}

// Key lookup
template <class KeyT, class ValueT, class KeyHashT, class KeyIsEqualT, class AltKeyT>
template <class KeyParamT>
UtlHashHandle_t CUtlHashtable<KeyT, ValueT, KeyHashT, KeyIsEqualT, AltKeyT>::DoLookup(KeyParamT x, unsigned int h) const {
    if (m_nUsed == 0) {
        // Empty table.
        return (handle_t)-1;
    }

    const entry_t* table = m_table.Base();
    unsigned int slotmask = m_table.Count() - 1;
    unsigned int chainid = entry_t::IdealIndex(h, slotmask);

    unsigned int idx = chainid;
    if (table[idx].IdealIndex(slotmask) != chainid) {
        // Nothing in root position? No match.
        return (handle_t)-1;
    }

    // Linear scan until found or end of chain
    while (1) {
        // Only examine this slot if it is valid and belongs to our hash chain
        if (table[idx].IdealIndex(slotmask) == chainid) {
            // Test the full-width hash to avoid unnecessary calls to m_eq()
            if (((table[idx].flags_and_hash ^ h) & MASK_HASH) == 0 && m_eq(table[idx]->m_key, x)) {
                // Found match!
                return (handle_t)idx;
            }

            if (table[idx].flags_and_hash & FLAG_LAST) {
                // End of chain. No match.
                return (handle_t)-1;
            }
        }
        idx = (idx + 1) & slotmask;
    }
}

// Key lookup that also reports the entry in front of the found one in its chain, for DoRemove
template <class KeyT, class ValueT, class KeyHashT, class KeyIsEqualT, class AltKeyT>
template <class KeyParamT>
UtlHashHandle_t CUtlHashtable<KeyT, ValueT, KeyHashT, KeyIsEqualT, AltKeyT>::DoLookup(KeyParamT x, unsigned int h, handle_t* pPreviousInChain) const {
    if (m_nUsed == 0) {
        // Empty table.
        return (handle_t)-1;
    }

    const entry_t* table = m_table.Base();
    unsigned int slotmask = m_table.Count() - 1;
    unsigned int chainid = entry_t::IdealIndex(h, slotmask);

    unsigned int idx = chainid;
    if (table[idx].IdealIndex(slotmask) != chainid) {
        // Nothing in root position? No match.
        return (handle_t)-1;
    }

    // Linear scan until found or end of chain
    handle_t lastIdx = (handle_t)-1;
    while (1) {
        // Only examine this slot if it is valid and belongs to our hash chain
        if (table[idx].IdealIndex(slotmask) == chainid) {
            // Test the full-width hash to avoid unnecessary calls to m_eq()
            if (((table[idx].flags_and_hash ^ h) & MASK_HASH) == 0 && m_eq(table[idx]->m_key, x)) {
                // Found match!
                if (pPreviousInChain) {
                    *pPreviousInChain = lastIdx;
                }
                return (handle_t)idx;
            }

            if (table[idx].flags_and_hash & FLAG_LAST) {
                // End of chain. No match.
                return (handle_t)-1;
            }

            lastIdx = (handle_t)idx;
        }
        idx = (idx + 1) & slotmask;
    }
}

// Remove the entry with the given key. Returns the slot that is free afterwards, or -1 if there is no such key.
template <class KeyT, class ValueT, class KeyHashT, class KeyIsEqualT, class AltKeyT>
template <class KeyParamT>
int CUtlHashtable<KeyT, ValueT, KeyHashT, KeyIsEqualT, AltKeyT>::DoRemove(KeyParamT x, unsigned int h) {
    unsigned int slotmask = m_table.Count() - 1;
    handle_t previous = (handle_t)-1;
    int idx = (int)DoLookup<KeyParamT>(x, h, &previous);
    if (idx == -1) {
        return -1;
    }

    enum { FAKEFLAG_ROOT = 1 };
    int nLastAndRootFlags = m_table[idx].flags_and_hash & FLAG_LAST;
    nLastAndRootFlags |= (unsigned int)idx == m_table[idx].IdealIndex(slotmask);

    // Remove from table
    m_table[idx].MarkInvalid();
    m_table[idx].Raw()->~KVPair();
    --m_nUsed;

    if (nLastAndRootFlags == FLAG_LAST) {
        // Last entry of the chain, but not the root: the previous entry is the last one now.
        m_table[previous].flags_and_hash |= FLAG_LAST;
    }

    if (nLastAndRootFlags == FAKEFLAG_ROOT) {
        // Root of a longer chain: move the next entry of the chain into the root slot.
        unsigned int chainid = entry_t::IdealIndex(h, slotmask);
        unsigned int nextIdx = idx;
        while (1) {
            nextIdx = (nextIdx + 1) & slotmask;
            if (m_table[nextIdx].IdealIndex(slotmask) == chainid) {
                break;
            }
        }
        m_table[idx].flags_and_hash = m_table[nextIdx].flags_and_hash;
        m_table[idx].MoveDataFrom(m_table[nextIdx]);
        m_table[nextIdx].MarkInvalid();
        return nextIdx;
    }

    return idx;
}

template <class KeyT, class ValueT, class KeyHashT, class KeyIsEqualT, class AltKeyT>
template <class KeyParamT>
UtlHashHandle_t CUtlHashtable<KeyT, ValueT, KeyHashT, KeyIsEqualT, AltKeyT>::DoInsertNoCheck(KeyParamT k, ValueT v, unsigned int h) {
    handle_t idx = (handle_t)DoInsertUnconstructed(h, true);
    new (m_table[idx].Raw()) KVPair(k, v);
    return idx;
}

// Insert a key with a default value, or find the entry that has the key already
template <class KeyT, class ValueT, class KeyHashT, class KeyIsEqualT, class AltKeyT>
template <class KeyParamT>
UtlHashHandle_t CUtlHashtable<KeyT, ValueT, KeyHashT, KeyIsEqualT, AltKeyT>::DoInsert(KeyParamT k, unsigned int h) {
    handle_t idx = DoLookup<KeyParamT>(k, h);
    if (idx == (handle_t)-1) {
        idx = (handle_t)DoInsertUnconstructed(h, true);
        new (m_table[idx].Raw()) KVPair(k);
    }
    return idx;
}

// The same, and reports whether the key is new
template <class KeyT, class ValueT, class KeyHashT, class KeyIsEqualT, class AltKeyT>
template <class KeyParamT>
UtlHashHandle_t CUtlHashtable<KeyT, ValueT, KeyHashT, KeyIsEqualT, AltKeyT>::DoInsert(KeyParamT k, unsigned int h, bool* pDidInsert) {
    handle_t idx = DoLookup<KeyParamT>(k, h);
    if (pDidInsert) {
        *pDidInsert = (idx == (handle_t)-1);
    }
    if (idx == (handle_t)-1) {
        idx = (handle_t)DoInsertUnconstructed(h, true);
        new (m_table[idx].Raw()) KVPair(k);
    }
    return idx;
}

template <class KeyT, class ValueT, class KeyHashT, class KeyIsEqualT, class AltKeyT>
template <class KeyParamT, class ValueParamT>
UtlHashHandle_t CUtlHashtable<KeyT, ValueT, KeyHashT, KeyIsEqualT, AltKeyT>::DoInsert(KeyParamT k, ValueParamT v, unsigned int h) {
    handle_t idx = DoLookup<KeyParamT>(k, h);
    if (idx == (handle_t)-1) {
        idx = (handle_t)DoInsertUnconstructed(h, true);
        new (m_table[idx].Raw()) KVPair(k, v);
    }
    return idx;
}

// The form that also reports whether the key is new
template <class KeyT, class ValueT, class KeyHashT, class KeyIsEqualT, class AltKeyT>
template <class KeyParamT, class ValueParamT>
UtlHashHandle_t CUtlHashtable<KeyT, ValueT, KeyHashT, KeyIsEqualT, AltKeyT>::DoInsert(KeyParamT k, ValueParamT v, unsigned int h, bool* pDidInsert) {
    handle_t idx = DoLookup<KeyParamT>(k, h);
    if (idx == (handle_t)-1) {
        idx = (handle_t)DoInsertUnconstructed(h, true);
        new (m_table[idx].Raw()) KVPair(k, v);
        if (pDidInsert)
            *pDidInsert = true;
    } else if (pDidInsert) {
        *pDidInsert = false;
    }
    return idx;
}

template <class KeyT, class ValueT, class KeyHashT, class KeyIsEqualT, class AltKeyT>
void CUtlHashtable<KeyT, ValueT, KeyHashT, KeyIsEqualT, AltKeyT>::RemoveAll() {
    int used = m_nUsed;
    if (used != 0) {
        entry_t* table = m_table.Base();
        for (int i = m_table.Count() - 1; i >= 0; --i) {
            if (table[i].IsValid()) {
                table[i].MarkInvalid();
                table[i].Raw()->~KVPair();
                if (--used == 0) {
                    break;
                }
            }
        }
        m_nUsed = 0;
    }
}

template <class KeyT, class ValueT, class KeyHashT, class KeyIsEqualT, class AltKeyT>
CUtlHashtable<KeyT, ValueT, KeyHashT, KeyIsEqualT, AltKeyT>& CUtlHashtable<KeyT, ValueT, KeyHashT, KeyIsEqualT, AltKeyT>::operator=(CUtlHashtable const& src) {
    if (&src != this) {
        if (!m_bSizeLocked) {
            Purge();
            Reserve(src.m_nUsed);
        } else {
            RemoveAll();
        }

        const entry_t* srcTable = src.m_table.Base();
        for (int i = src.m_table.Count() - 1; i >= 0; --i) {
            if (srcTable[i].IsValid()) {
                int newIdx = DoInsertUnconstructed(srcTable[i].flags_and_hash, false);
                new (m_table[newIdx].Raw()) KVPair(*srcTable[i].Raw());
            }
        }
    }
    return *this;
}

// A hashtable of indices into a linked list of key and value pairs; its handles stay valid across removals.
template <class KeyT, class ValueT = empty_t, class KeyHashT = DefaultHashFunctor<KeyT>, class KeyIsEqualT = DefaultEqualFunctor<KeyT>, class IndexStorageT = uint16_t, class AlternateKeyT = KeyT>
class CUtlStableHashtable {
public:
    typedef IndexStorageT IndexStorage_t;
    typedef CUtlKeyValuePair<KeyT, ValueT> KVPair;
    struct HashProxy;
    struct EqualProxy;
    struct IndirectIndex;

    typedef CUtlHashtable<IndirectIndex, empty_t, HashProxy, EqualProxy, AlternateKeyT> Hashtable_t;
    typedef CUtlLinkedList<KVPair, IndexStorage_t> LinkedList_t;

    template <class KeyArgumentT> UtlHashHandle_t DoFind(KeyArgumentT k) const;
    template <class KeyArgumentT, class ValueArgumentT> UtlHashHandle_t DoInsert(KeyArgumentT k, ValueArgumentT v);

    UtlHashHandle_t Insert(KeyT k, ValueT v) { return DoInsert<KeyT, ValueT>(k, v); }
    UtlHashHandle_t Find(KeyT k) const { return DoFind<KeyT>(k); }
    static UtlHashHandle_t InvalidHandle() { return (UtlHashHandle_t)-1; }
    ValueT& Element(UtlHashHandle_t idx) { return m_data[idx].GetValue(); }
    const ValueT& Element(UtlHashHandle_t idx) const { return m_data[idx].GetValue(); }

    struct IndirectIndex {
        explicit IndirectIndex(IndexStorage_t i) : m_index(i) {}
        IndexStorage_t m_index;
    };

    struct HashProxy {
        KeyHashT m_hash;
        unsigned int operator()(KeyT k) const { return m_hash(k); }
    };

    struct EqualProxy {
        KeyIsEqualT m_eq;
        unsigned int operator()(IndirectIndex lhs, IndirectIndex rhs) const { return lhs.m_index == rhs.m_index; }
        // Compares with the key of the list element (declared only; server.dll:0x891e00 has it inlined, see PARKED.md).
        unsigned int operator()(IndirectIndex lhs, KeyT rhs) const;
    };

    class CCustomLinkedList : public LinkedList_t {
    public:
        int AddToTailUnconstructed() {
            IndexStorage_t newNode = this->AllocInternal();
            if (newNode != this->InvalidIndex())
                this->LinkToTail(newNode);
            return newNode;
        }
    };

    Hashtable_t m_table;      // +0x00
    CCustomLinkedList m_data; // +0x20
};

template <class K, class V, class H, class E, class S, class A>
template <class KeyArgumentT>
inline UtlHashHandle_t CUtlStableHashtable<K, V, H, E, S, A>::DoFind(KeyArgumentT k) const {
    unsigned int hash = m_table.GetHashRef()(k);
    UtlHashHandle_t h = m_table.template DoLookup<KeyArgumentT>(k, hash);
    if (h != m_table.InvalidHandle())
        return m_table[h].m_index;

    return (UtlHashHandle_t)-1;
}

template <class K, class V, class H, class E, class S, class A>
template <class KeyArgumentT, class ValueArgumentT>
inline UtlHashHandle_t CUtlStableHashtable<K, V, H, E, S, A>::DoInsert(KeyArgumentT k, ValueArgumentT v) {
    unsigned int hash = m_table.GetHashRef()(k);
    UtlHashHandle_t h = m_table.template DoLookup<KeyArgumentT>(k, hash);
    if (h != m_table.InvalidHandle())
        return m_table[h].m_index;

    int idx = m_data.AddToTailUnconstructed();
    new (&m_data[idx]) KVPair(k, v);
    m_table.template DoInsertNoCheck<IndirectIndex>(IndirectIndex(idx), empty_t(), hash);
    return idx;
}
