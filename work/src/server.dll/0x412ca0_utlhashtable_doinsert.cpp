// src: public/tier1/utlhashtable.h (`CUtlHashtable<K, V>::DoInsert(const K&, uint32_t, bool*)`);
//      verified against server.dll:0x412ca0 (spawn-group world VR parameters map, caller 0x40ea70).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlmemory.h"

namespace WorldVRParamsHashtable {

template <class K, class V>
struct CUtlKeyValuePair {
    K m_Key;
    V m_Data;
};

#pragma pack(push, 4)
template <class K, class V>
struct UtlHashtableEntry_t {
    uint32_t m_nFlagsAndHash;
    CUtlKeyValuePair<K, V> m_KV;
};
#pragma pack(pop)

template <class K, class V>
class CUtlHashtable {
public:
    typedef UtlHashtableEntry_t<K, V> Entry_t;

    CUtlMemory<Entry_t, int> m_table; // +0x00
    int m_nCount;                     // +0x10
    int m_nMinSize;                   // +0x14
    bool m_bSizeLocked;               // +0x18

    void DoRealloc(int nNewSize);
    void BumpEntry(uint32_t idx);

    int DoInsert(const K& key, uint32_t hash, bool* pDidInsert) {
        int nCount = m_nCount;
        int h;
        if (nCount == 0) {
            h = -1;
        } else {
            uint32_t mask = static_cast<uint32_t>(m_table.m_nAllocationCount - 1);
            Entry_t* pTable = m_table.m_pMemory;
            uint32_t home = hash & mask;
            uint32_t slot = home;
            uint32_t first = pTable[home].m_nFlagsAndHash;
            if (((first & mask) | static_cast<uint32_t>(static_cast<int32_t>(first) >> 31)) != home) {
                h = -1;
            } else {
                while (true) {
                    Entry_t& entry = pTable[slot];
                    uint32_t f = entry.m_nFlagsAndHash;
                    if (((f & mask) | static_cast<uint32_t>(static_cast<int32_t>(f) >> 31)) == home) {
                        if (((f ^ hash) & 0x3FFFFFFFu) == 0 && key == entry.m_KV.m_Key) {
                            h = static_cast<int>(slot);
                            break;
                        }
                        if ((f & 0x40000000u) != 0) {
                            h = -1;
                            break;
                        }
                    }
                    slot = (slot + 1) & mask;
                }
            }
        }
        if (pDidInsert) {
            *pDidInsert = (h == -1);
        }
        if (h == -1) {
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
            h = static_cast<int>(home);
            Entry_t& dst = m_table.m_pMemory[h];
            dst.m_KV.m_Key = key;
            dst.m_KV.m_Data = V();
        }
        return h;
    }
};

template int CUtlHashtable<uint32_t, void*>::DoInsert(const uint32_t&, uint32_t, bool*);

} // namespace WorldVRParamsHashtable
