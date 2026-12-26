// src: public/tier1/utlhashtable.h (`CUtlHashtable<K, V>::DoInsert` using placement-new
//      `Construct(&m_table[h].m_KV, key, val)` and `DoLookup` + `DoInsertUnconstructed`);
//      verified against host.dll:0x1bc030, server.dll:{0x71d1c0,0x76e810,
//      0x8cb330,0x98dbc0,0xa49ae0,0xa58240}, client.dll:{0x5ca040,0x60d9c0,
//      0x721a60,0x7e2eb0,0x8132e0,0x884560} and sibling instantiations across all 3 DLLs.
// Canonical recipe: area=game/engine (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/tier1/utlmemory.h"

namespace UtlHashtableDoInsertWave2 {

// Natural-aligned key-value pair (e.g. uint32_t key + 8-byte-aligned value -> key +0, val +8).
template <class K, class V>
struct CUtlKeyValuePairNat {
    CUtlKeyValuePairNat(const K& k, const V& v) : m_Key(k), m_Data(v) {}
    K m_Key;
    V m_Data;
};

#pragma pack(push, 4)
// 4-byte-packed key-value pair (e.g. uint32_t key + 4-byte-aligned 8-byte value -> key +0, val +4).
template <class K, class V>
struct CUtlKeyValuePairPack4 {
    CUtlKeyValuePairPack4(const K& k, const V& v) : m_Key(k), m_Data(v) {}
    K m_Key;
    V m_Data;
};

template <class K, class V>
struct UtlHashtableEntryNat_t {
    uint32_t m_nFlagsAndHash;
    CUtlKeyValuePairNat<K, V> m_KV;
};

template <class K, class V>
struct UtlHashtableEntryPack4_t {
    uint32_t m_nFlagsAndHash;
    CUtlKeyValuePairPack4<K, V> m_KV;
};
#pragma pack(pop)

// Typed 32-byte POD value record for instantiating 0x2c-stride CUtlHashtable<uint32_t, V>::DoInsert (server.dll:0xa49ae0).
struct Value32_t { uint64_t m_n0, m_n1, m_n2, m_n3; };

template <class K, class V, template <class, class> class EntryTmpl>
class CUtlHashtableInsert {
public:
    typedef EntryTmpl<K, V> Entry_t;

    CUtlMemory<Entry_t, int> m_table; // +0x00
    int m_nCount;                     // +0x10
    int m_nMinSize;                   // +0x14
    bool m_bSizeLocked;               // +0x18

    void DoRealloc(int nNewSize);
    void BumpEntry(uint32_t idx);

    int DoLookupDirectVal(K key, uint32_t hash) const {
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

    int DoLookupEntryVal(K key, uint32_t hash) const {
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
                if (((f ^ hash) & 0x3FFFFFFFu) == 0 && entry.m_KV.m_Key == key) {
                    return static_cast<int>(slot);
                }
                if ((f & 0x40000000u) != 0) {
                    return -1;
                }
            }
            slot = (slot + 1) & mask;
        }
    }

    int DoLookupDirectRef(const K& key, uint32_t hash) const {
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

    int DoLookupEntryRefKeyLeft(const K& key, uint32_t hash) const {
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

    int DoInsertUnconstructed(uint32_t hash) {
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

    // src: public/tier1/utlhashtable.h CUtlHashtable::DoInsert (key/value by value)
    int DoInsertValVal(K key, V val, uint32_t hash) {
        int h = DoLookupEntryVal(key, hash);
        if (h == -1) {
            h = DoInsertUnconstructed(hash);
            Entry_t& dst = m_table.m_pMemory[h];
            dst.m_KV.m_Key = key;
            dst.m_KV.m_Data = val;
        }
        return h;
    }

    // src: public/tier1/utlhashtable.h CUtlHashtable::DoInsert (key by value, value by const ref, entry lookup)
    int DoInsertValRefEntry(K key, const V& val, uint32_t hash) {
        int h = DoLookupEntryVal(key, hash);
        if (h == -1) {
            h = DoInsertUnconstructed(hash);
            Entry_t& dst = m_table.m_pMemory[h];
            dst.m_KV.m_Key = key;
            dst.m_KV.m_Data = val;
        }
        return h;
    }

    // src: public/tier1/utlhashtable.h CUtlHashtable::DoInsert (key by value, value by const ref, Construct)
    int DoInsertValRefConstruct(K key, const V& val, uint32_t hash) {
        int h = DoLookupDirectVal(key, hash);
        if (h == -1) {
            h = DoInsertUnconstructed(hash);
            ::new (&m_table.m_pMemory[h].m_KV) decltype(m_table.m_pMemory[h].m_KV)(key, val);
        }
        return h;
    }

    // src: public/tier1/utlhashtable.h CUtlHashtable::DoInsert (key by const ref, value by value, key-left lookup)
    int DoInsertRefValKeyLeft(const K& key, V val, uint32_t hash) {
        int h = DoLookupEntryRefKeyLeft(key, hash);
        if (h == -1) {
            h = DoInsertUnconstructed(hash);
            Entry_t& dst = m_table.m_pMemory[h];
            dst.m_KV.m_Key = key;
            dst.m_KV.m_Data = val;
        }
        return h;
    }

    // src: public/tier1/utlhashtable.h CUtlHashtable::DoInsert (key & value by const ref, key-left lookup)
    int DoInsertRefRefKeyLeft(const K& key, const V& val, uint32_t hash) {
        int h = DoLookupEntryRefKeyLeft(key, hash);
        if (h == -1) {
            h = DoInsertUnconstructed(hash);
            Entry_t& dst = m_table.m_pMemory[h];
            dst.m_KV.m_Key = key;
            dst.m_KV.m_Data = val;
        }
        return h;
    }

    // src: public/tier1/utlhashtable.h CUtlHashtable::DoInsert (key & value by const ref, Construct)
    int DoInsertRefRefConstruct(const K& key, const V& val, uint32_t hash) {
        int h = DoLookupDirectRef(key, hash);
        if (h == -1) {
            h = DoInsertUnconstructed(hash);
            ::new (&m_table.m_pMemory[h].m_KV) decltype(m_table.m_pMemory[h].m_KV)(key, val);
        }
        return h;
    }
};

// Verified instantiations covering 17 open roots (51 .pdata rows / 6,098 B) across host.dll, server.dll, client.dll:
template int CUtlHashtableInsert<uint32_t, uint32_t, UtlHashtableEntryNat_t>::DoInsertValVal(uint32_t, uint32_t, uint32_t);
template int CUtlHashtableInsert<uint32_t, uint64_t, UtlHashtableEntryNat_t>::DoInsertValVal(uint32_t, uint64_t, uint32_t);
template int CUtlHashtableInsert<uint64_t, uint32_t, UtlHashtableEntryNat_t>::DoInsertValVal(uint64_t, uint32_t, uint32_t);
template int CUtlHashtableInsert<uint64_t, uint64_t, UtlHashtableEntryNat_t>::DoInsertValVal(uint64_t, uint64_t, uint32_t);
template int CUtlHashtableInsert<const void*, void*, UtlHashtableEntryNat_t>::DoInsertValVal(const void*, void*, uint32_t); // client.dll:0x7e2eb0: the caller 0x7a2e1b passes two pointers
template int CUtlHashtableInsert<uint32_t, uint64_t, UtlHashtableEntryNat_t>::DoInsertValRefEntry(uint32_t, const uint64_t&, uint32_t);
template int CUtlHashtableInsert<uint64_t, uint32_t, UtlHashtableEntryNat_t>::DoInsertValRefEntry(uint64_t, const uint32_t&, uint32_t);
template int CUtlHashtableInsert<uint32_t, uint64_t, UtlHashtableEntryNat_t>::DoInsertRefValKeyLeft(const uint32_t&, uint64_t, uint32_t);
template int CUtlHashtableInsert<uint32_t, uint32_t, UtlHashtableEntryPack4_t>::DoInsertRefRefKeyLeft(const uint32_t&, const uint32_t&, uint32_t);
template int CUtlHashtableInsert<uint32_t, uint64_t, UtlHashtableEntryPack4_t>::DoInsertRefRefConstruct(const uint32_t&, const uint64_t&, uint32_t);
template int CUtlHashtableInsert<uint32_t, uint64_t, UtlHashtableEntryPack4_t>::DoInsertValRefConstruct(uint32_t, const uint64_t&, uint32_t);
template int CUtlHashtableInsert<uint32_t, Value32_t, UtlHashtableEntryNat_t>::DoInsertValRefConstruct(uint32_t, const Value32_t&, uint32_t);

} // namespace UtlHashtableDoInsertWave2
