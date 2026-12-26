#pragma once
// src: host.dll:0x1bc1a0..0x1bc303 (CUtlHashtable<int, float>::DoInsert, 355 B, 3 CHAININFO chunks)
// Source 2 Tier 1 CUtlHashtable<K, V> container (standalone header, reads tier1/utlmemory.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "utlmemory.h"

// Bit mixer for 32-bit keys (public SDK tier1/generichash.h).
struct Mix32HashFunctor {
    uint32_t operator()(uint32_t n) const {
        n = (n + 0x7ed55d16) + (n << 12);
        n = (n ^ 0xc761c23c) ^ (n >> 19);
        n = (n + 0x165667b1) + (n << 5);
        n = (n + 0xd3a2646c) ^ (n << 9);
        n = (n + 0xfd7046c5) + (n << 3);
        n = (n ^ 0xb55a4f09) ^ (n >> 16);
        return n;
    }
};

// Default hash and comparison of the table's keys (public SDK tier1/utlcommon.h and generichash.h). Only the 32-bit integer
// form of the hash is known here.
template <class T>
struct DefaultHashFunctor {
    uint32_t operator()(T key) const { return Mix32HashFunctor()(static_cast<uint32_t>(key)); }
};
template <class T>
struct DefaultEqualFunctor {
    bool operator()(const T& a, const T& b) const { return a == b; }
};

// Key and value as one pair (public SDK utlhashtable.h CUtlKeyValuePair). The entry packs it to 4 bytes behind the flag
// word: CDebugOverlayGameSystem's table (client.dll:0x6d9450) has 0x24-byte entries for a 0x20-byte pair.
template <class K, class V>
struct CUtlKeyValuePair {
    K m_Key;
    V m_Data;
};

#pragma pack(push, 4)
template <class K, class V>
struct UtlHashtableEntry_t {
    enum { FLAG_FREE = 0x80000000u, FLAG_LAST = 0x40000000u, MASK_HASH = 0x3FFFFFFFu };

    uint32_t m_nFlagsAndHash;    // +0x00 (bit 31: empty, bit 30: end-of-chain, bits 0..29: hash)
    CUtlKeyValuePair<K, V> m_KV; // +0x04

    bool IsValid() const { return static_cast<int32_t>(m_nFlagsAndHash) >= 0; }
    void MarkInvalid() { m_nFlagsAndHash = FLAG_FREE; }
};

// src: server.dll:0x410500 uses 20-byte entries for pointer keys and values; expose both m_KV and m_Key/m_Data.
template <class K, class V>
struct UtlHashtableEntry_t<K*, V*> {
    enum { FLAG_FREE = 0x80000000u, FLAG_LAST = 0x40000000u, MASK_HASH = 0x3FFFFFFFu };

    uint32_t m_nFlagsAndHash; // +0x00 (bit 31: empty, bit 30: end-of-chain, bits 0..29: hash)
    union {
        CUtlKeyValuePair<K*, V*> m_KV;
        struct {
            K* m_Key;  // +0x04
            V* m_Data; // +0x0c
        };
    };

    bool IsValid() const { return static_cast<int32_t>(m_nFlagsAndHash) >= 0; }
    void MarkInvalid() { m_nFlagsAndHash = FLAG_FREE; }
};
#pragma pack(pop)
static_assert(sizeof(UtlHashtableEntry_t<int, float>) == 0x0c, "UtlHashtableEntry_t<int, float> size");

// How a key is passed (public SDK tier1/utlhashtable.h KeyArg_t, ArgumentTypeInfo): small built-in types and pointers by value,
// other types by reference. server.dll:0x4158c0 gets a pointer key by value, client.dll:0x7e26f0 a string token by reference.
template <class T> struct UtlHashtableKeyArg { typedef const T& Type; };
template <class T> struct UtlHashtableKeyArg<T*> { typedef T* Type; };
template <> struct UtlHashtableKeyArg<int> { typedef int Type; };
template <> struct UtlHashtableKeyArg<unsigned int> { typedef unsigned int Type; };

template <class K, class V>
class CUtlHashtable {
public:
    typedef UtlHashtableEntry_t<K, V> Entry_t;
    typedef typename UtlHashtableKeyArg<K>::Type KeyArg_t;

    CUtlMemory<Entry_t, int> m_table; // +0x00..+0x0f
    int m_nCount;                     // +0x10
    int m_nMinSize;                   // +0x14
    bool m_bSizeLocked;               // +0x18
    DefaultEqualFunctor<K> m_eq;      // +0x19 (empty)
    DefaultHashFunctor<K> m_hash;     // +0x1a (empty)

    typedef unsigned int handle_t; // public SDK UtlHashHandle_t
    static handle_t InvalidHandle() { return static_cast<handle_t>(-1); }

    // src: client.dll:0x71d8f0 (CDebugOverlayGameSystem's table: minimum size 32)
    explicit CUtlHashtable(int nMinimumSize = 32) : m_nCount(0), m_nMinSize(nMinimumSize), m_bSizeLocked(false), m_eq(), m_hash() {}
    ~CUtlHashtable() { RemoveAll(); }

    int Find(K key) const; // src: guess - server.dll:0x410500, pointer key
    int DoRemove(KeyArg_t key, uint32_t hash); // src: server.dll:0x4158c0, client.dll:0x7e26f0; returns -1 without the key

    bool IsValidHandle(int i) const {
        return static_cast<uint32_t>(i) < static_cast<uint32_t>(m_table.NumAllocated())
            && static_cast<int32_t>(m_table[i].m_nFlagsAndHash) >= 0;
    }

    void RemoveAt(int i) {
        DoRemove(m_table[i].m_KV.m_Key, m_table[i].m_nFlagsAndHash & 0x3FFFFFFFu);
    }

    // Iteration and removal: public SDK utlhashtable.h.
    handle_t FirstHandle() const { return NextHandle(InvalidHandle()); }
    handle_t NextHandle(handle_t start) const {
        const Entry_t* table = m_table.Base();
        for (int i = static_cast<int>(start) + 1; i < m_table.Count(); ++i) {
            if (table[i].IsValid())
                return static_cast<handle_t>(i);
        }
        return InvalidHandle();
    }
    V& Element(handle_t idx) { return m_table.Base()[static_cast<int>(idx)].m_KV.m_Data; }

    void RemoveAll() {
        int used = m_nCount;
        if (used != 0) {
            Entry_t* table = m_table.Base();
            for (int i = m_table.Count() - 1; i >= 0; --i) {
                if (table[i].IsValid()) {
                    table[i].MarkInvalid();
                    table[i].m_KV.~CUtlKeyValuePair<K, V>(); // server.dll:0x431d8f; nothing for plain keys and values
                    if (--used == 0)
                        break;
                }
            }
            m_nCount = 0;
        }
    }
    void Purge() {
        RemoveAll();
        m_table.Purge();
    }

    void DoRealloc(int nNewSize); // src: host.dll:0x1bd810
    void BumpEntry(uint32_t idx); // src: host.dll:0x1bdab0

    int DoLookup(const K& key, uint32_t hash) const {
        if (m_nCount == 0) {
            return -1;
        }
        uint32_t mask = static_cast<uint32_t>(m_table.m_nAllocationCount - 1);
        Entry_t* pTable = m_table.m_pMemory;
        uint32_t home = hash & mask;
        uint32_t slot = home;
        uint32_t first = pTable[home].m_nFlagsAndHash;
        if (((first & mask) | static_cast<uint32_t>(static_cast<int32_t>(first) >> 31)) != home) {
            return -1;
        }
        while (true) {
            Entry_t& entry = pTable[slot];
            uint32_t f = entry.m_nFlagsAndHash;
            if (((f & mask) | static_cast<uint32_t>(static_cast<int32_t>(f) >> 31)) == home) {
                if (((f ^ hash) & 0x3FFFFFFFu) == 0 && key == entry.m_KV.m_Key) {
                    return static_cast<int>(slot);
                }
                if ((f & 0x40000000u) != 0) {
                    return -1;
                }
            }
            slot = (slot + 1) & mask;
        }
    }

    // public SDK form of the lookup, which can also give the entry before the found one in its chain
    int DoLookup(const K& key, uint32_t hash, handle_t* pPreviousInChain) const; // src: client.dll:0x6d6710 (CUtlString keys)

    int DoInsert(const K& key, V val, uint32_t hash);
    int DoInsert(KeyArg_t key, V val, uint32_t hash, bool* pDidInsert); // src: client.dll:0x7e7b20

    // The lookup of the functions below. It compares the entry's key with the wanted one, DoLookup the other way round;
    // server.dll:0x3c3340 / 0x3b6ef0 and host.dll:0x1bc1a0 need these two different forms.
    int LookupKey(const K& key, uint32_t hash) const {
        if (m_nCount == 0) {
            return -1;
        }
        uint32_t mask = static_cast<uint32_t>(m_table.m_nAllocationCount - 1);
        Entry_t* pTable = m_table.m_pMemory;
        uint32_t home = hash & mask;
        uint32_t slot = home;
        uint32_t first = pTable[home].m_nFlagsAndHash;
        if (((first & mask) | static_cast<uint32_t>(static_cast<int32_t>(first) >> 31)) != home) {
            return -1;
        }
        while (true) {
            uint32_t f = pTable[slot].m_nFlagsAndHash;
            if (((f & mask) | static_cast<uint32_t>(static_cast<int32_t>(f) >> 31)) == home) {
                if (((f ^ hash) & 0x3FFFFFFFu) == 0 && pTable[slot].m_KV.m_Key == key) {
                    return static_cast<int>(slot);
                }
                if ((f & 0x40000000u) != 0) {
                    return -1;
                }
            }
            slot = (slot + 1) & mask;
        }
    }

    // Insert without a value: a new entry keeps whatever its value held (public SDK utlhashtable.h: DoInsert(k, h) and
    // DoInsertUnconstructed). src: server.dll:0x3c3340 (CUtlHashtable<int, AmbientCube_t>)
    int DoInsert(K key, uint32_t hash);
    int DoInsertUnconstructed(uint32_t hash);

    // For 32-bit integer keys; the default hash of the public SDK for them.
    int Insert(K key) { return DoInsert(key, Mix32HashFunctor()(key)); }
    const V& Get(const K& key, const V& defaultValue) const {
        int idx = LookupKey(key, Mix32HashFunctor()(key));
        return idx != -1 ? m_table.m_pMemory[idx].m_KV.m_Data : defaultValue;
    }
};
typedef CUtlHashtable<int, float> CUtlHashtableIntFloat_t;
static_assert(offsetof(CUtlHashtableIntFloat_t, m_nCount) == 0x10, "CUtlHashtable::m_nCount offset");
static_assert(offsetof(CUtlHashtableIntFloat_t, m_bSizeLocked) == 0x18, "CUtlHashtable::m_bSizeLocked offset");

template <class K, class V>
int CUtlHashtable<K, V>::DoInsert(const K& key, V val, uint32_t hash) {
    int existing = DoLookup(key, hash);
    if (existing != -1) {
        return existing;
    }
    if (!m_bSizeLocked && 4 * (m_nCount + 1) > 3 * m_table.m_nAllocationCount) {
        DoRealloc((4 * (m_nCount + 1)) / 3);
    }
    ++m_nCount;
    uint32_t newFlags = (hash & 0x3FFFFFFFu) | 0x40000000u;
    uint32_t mask = static_cast<uint32_t>(m_table.m_nAllocationCount - 1);
    uint32_t home = hash & mask;
    Entry_t& slot = m_table.m_pMemory[home];
    uint32_t cur = slot.m_nFlagsAndHash;
    if (((cur & mask) | static_cast<uint32_t>(static_cast<int32_t>(cur) >> 31)) == home) {
        newFlags &= ~0x40000000u;
        BumpEntry(home);
    } else if (static_cast<int32_t>(cur) >= 0) {
        BumpEntry(home);
    }
    slot.m_nFlagsAndHash = newFlags;
    int idx = static_cast<int>(home);
    Entry_t& dst = m_table.m_pMemory[idx];
    dst.m_KV.m_Key = key;
    dst.m_KV.m_Data = val;
    return idx;
}

template <class K, class V>
int CUtlHashtable<K, V>::DoInsertUnconstructed(uint32_t hash) {
    if (!m_bSizeLocked && 4 * (m_nCount + 1) > 3 * m_table.m_nAllocationCount) {
        DoRealloc((4 * (m_nCount + 1)) / 3);
    }
    ++m_nCount;
    uint32_t newFlags = (hash & 0x3FFFFFFFu) | 0x40000000u;
    uint32_t mask = static_cast<uint32_t>(m_table.m_nAllocationCount - 1);
    uint32_t home = hash & mask;
    Entry_t* pTable = m_table.m_pMemory;
    uint32_t cur = pTable[home].m_nFlagsAndHash;
    if (((cur & mask) | static_cast<uint32_t>(static_cast<int32_t>(cur) >> 31)) == home) {
        newFlags &= ~0x40000000u;
        BumpEntry(home);
    } else if (static_cast<int32_t>(cur) >= 0) {
        BumpEntry(home);
    }
    pTable[home].m_nFlagsAndHash = newFlags;
    return static_cast<int>(home);
}

template <class K, class V>
int CUtlHashtable<K, V>::DoInsert(K key, uint32_t hash) {
    int idx = LookupKey(key, hash);
    if (idx == -1) {
        idx = DoInsertUnconstructed(hash);
        m_table.m_pMemory[idx].m_KV.m_Key = key;
    }
    return idx;
}

template <class K, class V>
int CUtlHashtable<K, V>::DoInsert(KeyArg_t key, V val, uint32_t hash, bool* pDidInsert) {
    int idx = DoLookup(key, hash);
    if (idx == -1) {
        idx = DoInsertUnconstructed(hash);
        Entry_t& dst = m_table.m_pMemory[idx];
        dst.m_KV.m_Key = key;
        dst.m_KV.m_Data = val;
        if (pDidInsert)
            *pDidInsert = true;
    } else if (pDidInsert) {
        *pDidInsert = false;
    }
    return idx;
}
