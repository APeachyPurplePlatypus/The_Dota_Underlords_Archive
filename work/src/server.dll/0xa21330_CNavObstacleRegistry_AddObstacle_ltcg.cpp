// src: RTTI (.?AVINavObstacle@@ via work/include/source2/server_entities.h);
//      disasm (server.dll:0xa21330..0xa21483, 339 B, 5 CHAININFO chunks; callers include
//      CPhysicsProp 0x925250/0x926ea0 and CFuncNavObstruction 0xa02740);
//      public/tier1/utlhashtable.h (CUtlHashtable::DoInsert 5th arg bool* pDidInsert
//      dead-arg-stripped by LTCG while preserving 0x30 caller stack frame) +
//      public/tier1/utlvector.h.

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/server_entities.h"
#include "source2/tier1/utlhashtable.h"
#include "source2/tier1/utlvector.h"

static inline uint32_t HashInt64(uint64_t nKey) {
    nKey = (~nKey) + (nKey << 21);
    nKey = nKey ^ (nKey >> 24);
    nKey = (nKey + (nKey << 3)) + (nKey << 8);
    nKey = nKey ^ (nKey >> 14);
    nKey = (nKey + (nKey << 2)) + (nKey << 4);
    nKey = nKey ^ (nKey >> 28);
    uint32_t nHash = static_cast<uint32_t>(nKey);
    return nHash + (nHash << 31);
}

#pragma pack(push, 4)
struct NavObstacleEntry_t {
    uint32_t m_nFlagsAndHash;
    uint64_t m_Key;
    INavObstacle* m_Data;
};
#pragma pack(pop)

class CNavObstacleHashtable {
public:
    CUtlMemory<NavObstacleEntry_t, int> m_table; // +0x00
    int m_nCount;                                // +0x10
    int m_nMinSize;                              // +0x14
    bool m_bSizeLocked;                          // +0x18

    void DoRealloc(int nNewSize);
    void BumpEntry(uint32_t idx);

    int DoInsert(uint64_t key, INavObstacle* val, uint32_t hash, bool* pDidInsert) {
        if (m_nCount != 0) {
            uint32_t mask = static_cast<uint32_t>(m_table.m_nAllocationCount - 1);
            NavObstacleEntry_t* pTable = m_table.m_pMemory;
            uint32_t home = hash & mask;
            uint32_t slot = home;
            uint32_t first = pTable[home].m_nFlagsAndHash;
            if (((first & mask) | static_cast<uint32_t>(static_cast<int32_t>(first) >> 31)) == home) {
                while (true) {
                    uint32_t f = pTable[slot].m_nFlagsAndHash;
                    if (((f & mask) | static_cast<uint32_t>(static_cast<int32_t>(f) >> 31)) == home) {
                        if (((f ^ hash) & 0x3FFFFFFFu) == 0 && pTable[slot].m_Key == key) {
                            if (pDidInsert) {
                                *pDidInsert = false;
                            }
                            return static_cast<int>(slot);
                        }
                        if ((f & 0x40000000u) != 0) {
                            break;
                        }
                    }
                    slot = (slot + 1) & mask;
                }
            }
        }
        int nAlloc = m_table.m_nAllocationCount;
        if (m_nCount * 10 >= nAlloc * 8) {
            DoRealloc(nAlloc > 0 ? nAlloc * 2 : m_nMinSize);
        }
        uint32_t mask = static_cast<uint32_t>(m_table.m_nAllocationCount - 1);
        uint32_t home = hash & mask;
        NavObstacleEntry_t* pTable = m_table.m_pMemory;
        if (static_cast<int32_t>(pTable[home].m_nFlagsAndHash) >= 0) {
            BumpEntry(home);
        }
        pTable[home].m_nFlagsAndHash = (hash & 0x3FFFFFFFu) | 0x40000000u;
        pTable[home].m_Key = key;
        pTable[home].m_Data = val;
        ++m_nCount;
        if (pDidInsert) {
            *pDidInsert = true;
        }
        return static_cast<int>(home);
    }
};
static_assert(sizeof(CNavObstacleHashtable) == 0x20, "CNavObstacleHashtable size");

// src: guess - nav obstacle registry storing active INavObstacle entries by 64-bit entity key
class CNavObstacleRegistry {
public:
    CNavObstacleHashtable m_ObstacleMap;    // +0x00
    CUtlVector<uint64_t> m_ActiveObstacles; // +0x20

    void RemoveObstacle(uint64_t nKey);        // src: guess - server.dll:0xa21800
    void AddObstacle(INavObstacle* pObstacle); // src: guess - server.dll:0xa21330
};
static_assert(offsetof(CNavObstacleRegistry, m_ActiveObstacles) == 0x20, "m_ActiveObstacles offset");

void CNavObstacleRegistry::AddObstacle(INavObstacle* pObstacle) {
    uint64_t nKey = static_cast<uint64_t>(pObstacle->GetNavObstacleEntIndex());
    RemoveObstacle(nKey);
    if (pObstacle->IsNavObstructionEnabled()) {
        m_ObstacleMap.DoInsert(nKey, pObstacle, HashInt64(nKey), nullptr);
        m_ActiveObstacles.AddToTail(nKey);
    }
}

void CNavObstacleRegistry_CallDoInsertPeer(CNavObstacleHashtable* pTable, uint64_t k1, INavObstacle* v1, uint32_t h1,
                                           uint64_t k2, INavObstacle* v2, uint32_t h2) {
    pTable->DoInsert(k1, v1, h1, nullptr);
    pTable->DoInsert(k2, v2, h2, nullptr);
    pTable->DoInsert(k1 ^ k2, v1, h1 ^ h2, nullptr);
}
