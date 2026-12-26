// src: guess - CUtlHashtable::Find with 64-bit integer mixer (client.dll:0x5c9b00)
#include <stdint.h>
#include "source2/tier1/utlhashtable.h"

struct Mix64HashFunctor {
    uint32_t operator()(uint64_t key) const {
        key = (~key) + (key << 21);
        key = key ^ (key >> 24);
        key = (key + (key << 3)) + (key << 8);
        key = key ^ (key >> 14);
        key = (key + (key << 2)) + (key << 4);
        key = key ^ (key >> 28);
        key = key + (key << 31);
        return static_cast<uint32_t>(key);
    }
};

template <class K, class V, class H>
struct CUtlHashtableWithHash {
    typedef UtlHashtableEntry_t<K, V> Entry_t;

    CUtlMemory<Entry_t, int> m_table;
    int m_nCount;
    int m_nMinSize;
    bool m_bSizeLocked;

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

    int Find(K key) const {
        return DoLookup(key, H()(key));
    }
};

template int CUtlHashtableWithHash<uint64_t, uint64_t, Mix64HashFunctor>::Find(uint64_t) const;
