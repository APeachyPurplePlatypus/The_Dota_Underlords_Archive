// src: guess - CUtlHashtable::DoInsert sweep (client.dll:0x2d3cf0, client.dll:0x2d4140)
#include <stdint.h>
#include "source2/tier1/utlhashtable.h"

struct UtlHashSetEntry_t {
    uint32_t m_nFlagsAndHash;
    uint32_t m_Key;
};

struct CUtlHashSetU32 {
    CUtlMemory<UtlHashSetEntry_t, int> m_table;
    int m_nCount;
    int m_nMinSize;
    bool m_bSizeLocked;

    void DoRealloc(int nNewSize);
    void BumpEntry(uint32_t idx);

    int DoLookup(uint32_t key, uint32_t hash) const {
        if (m_nCount == 0) {
            return -1;
        }
        uint32_t mask = static_cast<uint32_t>(m_table.m_nAllocationCount - 1);
        UtlHashSetEntry_t* pTable = m_table.m_pMemory;
        uint32_t home = hash & mask;
        uint32_t slot = home;
        uint32_t first = pTable[home].m_nFlagsAndHash;
        if (((first & mask) | static_cast<uint32_t>(static_cast<int32_t>(first) >> 31)) != home) {
            return -1;
        }
        while (true) {
            UtlHashSetEntry_t& entry = pTable[slot];
            uint32_t f = entry.m_nFlagsAndHash;
            if (((f & mask) | static_cast<uint32_t>(static_cast<int32_t>(f) >> 31)) == home) {
                if (((f ^ hash) & 0x3FFFFFFFu) == 0 && entry.m_Key == key) {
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
        UtlHashSetEntry_t* pTable = m_table.m_pMemory;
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

    int DoInsert(uint32_t key, uint32_t hash, bool* pbInserted) {
        int existing = DoLookup(key, hash);
        bool bInserted = (existing == -1);
        if (pbInserted) {
            *pbInserted = bInserted;
        }
        if (bInserted) {
            int idx = DoInsertUnconstructed(hash);
            m_table.m_pMemory[idx].m_Key = key;
            return idx;
        }
        return existing;
    }
};

template <class K, class V>
struct CUtlHashtableSweepKV {
    typedef UtlHashtableEntry_t<K, V> Entry_t;

    CUtlMemory<Entry_t, int> m_table;
    int m_nCount;
    int m_nMinSize;
    bool m_bSizeLocked;

    void DoRealloc(int nNewSize);
    void BumpEntry(uint32_t idx);

    int LookupKeyRight(K key, uint32_t hash) const {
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

    int DoInsertKeyOnly(K key, const V& /*val*/, uint32_t hash) {
        int nCount = m_nCount;
        if (nCount != 0) {
            int existing = LookupKeyRight(key, hash);
            if (existing != -1) {
                return existing;
            }
        }
        if (!m_bSizeLocked && 4 * (nCount + 1) > 3 * m_table.m_nAllocationCount) {
            DoRealloc((4 * (nCount + 1)) / 3);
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
        int idx = static_cast<int>(home);
        Entry_t& dst = m_table.m_pMemory[idx];
        dst.m_KV.m_Key = key;
        dst.m_KV.m_Data = V();
        return idx;
    }
};

int ForceDoInsertHashSet(CUtlHashSetU32& h, uint32_t key, uint32_t hash, bool* pbInserted) {
    return h.DoInsert(key, hash, pbInserted);
}

template int CUtlHashtableSweepKV<uint64_t, uint64_t>::DoInsertKeyOnly(uint64_t, const uint64_t&, uint32_t);
