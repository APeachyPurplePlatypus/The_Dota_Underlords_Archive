// src: str "C:\buildworker\dac_rel_win64\build\src\game\client\c_baseentity.cpp" (line 5771 of the lock);
//      client.dll:0x7d04b0 (650 B, 6ch), called by entity interpolation client.dll:0x81c9a0.
//      Layout of CBoneSetupOrder from its constructor client.dll:0x7a2660 and destructor client.dll:0x7d0740.
//      guess: all names.
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/gameeventmanager.h"
#include "source2/tier1/mempool_mt.h"
#include "source2/tier1/utllinkedlist.h"
#include "source2/tier1/utlvector.h"

class C_BaseEntity;

struct BoneSetupListEntry_t {
    C_BaseEntity* m_pEntity; // +0x00
    uint64_t m_nUnk08;       // +0x08 not read here
};

// The entities of one bone update, sorted so that a parent comes before its children.
class CBoneSetupOrder {
public:
    CBoneSetupOrder(C_BaseEntity** ppEntities, int nEntities); // src: client.dll:0x7a2660
    ~CBoneSetupOrder();                                        // src: client.dll:0x7d0740

private:
    struct ParentTable_t { // open hash table of 20-byte entries, emptied by the destructor
        void* m_pEntries;           // +0x00
        int32_t m_nAllocationCount; // +0x08
        uint32_t m_nGrowSize;       // +0x0c
        int32_t m_nUsed;            // +0x10
        int32_t m_nMinSize;         // +0x14 (0x20)
        bool m_bUnk18;              // +0x18
    };
    ParentTable_t m_Parents;      // +0x00
    CUtlVector<void*> m_vecUnk20; // +0x20
    CUtlMemoryPool m_NodePool;    // +0x38 blocks of 0x60 bytes
    CUtlVector<void*> m_vecUnk70; // +0x70
    int32_t m_nUnk88;             // +0x88
    int32_t m_nUnk8c;             // +0x8c
    void* m_pUnk90;               // +0x90
    void* m_pUnk98;               // +0x98
};
static_assert(sizeof(CBoneSetupOrder) == 0xa0, "CBoneSetupOrder size");

extern CUtlLinkedList<BoneSetupListEntry_t, unsigned short> g_BoneSetupList; // src: client.dll:0x1164c78
extern CThreadFastMutex g_BoneSetupListMutex;                                // src: client.dll:0x1164ca0

// client.dll:0x7d04b0 (650 B, 6ch)
void SetupBonesOfListedEntities() {
    CAutoLockT<CThreadFastMutex> lock(g_BoneSetupListMutex, "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_baseentity.cpp", 5771);

    CUtlVector<C_BaseEntity*> vecEntities;
    vecEntities.EnsureCapacity(g_BoneSetupList.Count());
    for (unsigned short i = g_BoneSetupList.Head(); i != g_BoneSetupList.InvalidIndex(); i = g_BoneSetupList.Next(i))
        vecEntities.AddToTail(g_BoneSetupList[i].m_pEntity);

    CBoneSetupOrder(vecEntities.Base(), vecEntities.Count());
}
