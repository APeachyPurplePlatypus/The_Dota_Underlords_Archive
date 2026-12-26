// src: guess - CUtlHashtable<uint8_t, Delegate>::Dispatch (server.dll:0xb296b0, client.dll:0xa572e0)
#include <cstdint>
#include "source2/tier1/utlhashtable.h"

uint32_t MurmurHash2(const void* key, int len, uint32_t seed);

typedef bool (*DelegateFn_t)(void* pObj, void* a1, void* a2, void* a3, void* a4);

#pragma pack(push, 4)
struct SU8DelegateEntry {
    uint32_t m_nFlagsAndHash;
    uint8_t m_Key;
    uint8_t m_keyAlign[3];
    uint32_t m_nExtra;
    void* m_pObj;
    DelegateFn_t m_pfn;
};
#pragma pack(pop)
static_assert(sizeof(SU8DelegateEntry) == 0x1c, "size");

struct CDelegateTable {
    CUtlMemory<SU8DelegateEntry, int> m_table;
    int m_nCount;

    int Find(const uint8_t& key) const {
        uint32_t key32 = key;
        uint32_t hash = MurmurHash2(&key32, sizeof(key32), 0x3501A674u);
        if (m_nCount == 0)
            return -1;
        uint32_t mask = static_cast<uint32_t>(m_table.m_nAllocationCount - 1);
        SU8DelegateEntry* pTable = m_table.m_pMemory;
        uint32_t home = hash & mask;
        uint32_t slot = home;
        uint32_t first = pTable[home].m_nFlagsAndHash;
        if (((first & mask) | static_cast<uint32_t>(static_cast<int32_t>(first) >> 31)) != home)
            return -1;
        while (true) {
            SU8DelegateEntry& entry = pTable[slot];
            uint32_t f = entry.m_nFlagsAndHash;
            if (((f & mask) | static_cast<uint32_t>(static_cast<int32_t>(f) >> 31)) == home) {
                if (((f ^ hash) & 0x3FFFFFFFu) == 0 && entry.m_Key == key)
                    return static_cast<int>(slot);
                if ((f & 0x40000000u) != 0)
                    return -1;
            }
            slot = (slot + 1) & mask;
        }
    }
};

class CDelegateDispatcher {
public:
    uintptr_t m_fields[0xe90 / sizeof(uintptr_t)];
    CDelegateTable m_delegates;

    bool Dispatch(uint8_t key, void* a1, void* a2, void* a3, void* a4) const {
        int idx = m_delegates.Find(key);
        if (idx == -1)
            return false;
        const SU8DelegateEntry& e = m_delegates.m_table.m_pMemory[idx];
        return e.m_pfn(e.m_pObj, a1, a2, a3, a4);
    }
};

bool ForceDispatch(const CDelegateDispatcher* p, uint8_t key, void* a1, void* a2, void* a3, void* a4) {
    return p->Dispatch(key, a1, a2, a3, a4);
}
