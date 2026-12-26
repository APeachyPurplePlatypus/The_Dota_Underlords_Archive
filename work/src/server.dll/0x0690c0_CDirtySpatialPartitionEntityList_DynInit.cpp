// src: RTTI (.?AVCDirtySpatialPartitionEntityList@@, vtable server.dll:0xf09228, base IGameSystem 0xc8c950);
//      public Source SDK game/shared/collisionproperty.cpp (CDirtySpatialPartitionEntityList);
//      work/include/source2/entity_common.h (CAutoGameSystem), work/include/source2/tier0_tslist_g13.h (CTSListBase).
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "source2/entity_common.h"
#include "source2/tier0_tslist_g13.h"

// src: public/tier0/tslist.h (CTSListWithFreeList / lock-free list with free list); server.dll:0x813510, 0x813640.
struct alignas(16) CDirtySpatialEntityTSList {
    void RemoveAll(); // src: server.dll:0x813510
    void Purge();     // src: server.dll:0x813640

    ~CDirtySpatialEntityTSList() {
        RemoveAll();
        Purge();
    }

    CTSListBase m_List;     // +0x00
    CTSListBase m_FreeList; // +0x10
};
static_assert(sizeof(CDirtySpatialEntityTSList) == 0x20, "CDirtySpatialEntityTSList size");

// src: public/tier0/threadtools.h (CThreadFastMutex: owner + depth + Source 2 debug name)
class CDirtySpatialFastMutex {
public:
    CDirtySpatialFastMutex() : m_ownerID(0), m_depth(0), m_pDebugName(nullptr) {}

    uint32_t m_ownerID;       // +0x00
    int32_t m_depth;          // +0x04
    const char* m_pDebugName; // +0x08
};
static_assert(sizeof(CDirtySpatialFastMutex) == 0x10, "CDirtySpatialFastMutex size");

class CDirtySpatialPartitionEntityList : public CAutoGameSystem {
public:
    CDirtySpatialPartitionEntityList() : m_bUpdating(false) {
        m_DirtyEntities.RemoveAll();
    }
    virtual ~CDirtySpatialPartitionEntityList() {}

    // guess: base CAutoGameSystemPerFrame / game system registration fields (+0x10..+0x20)
    void* m_pSystemNext;                       // +0x10
    void* m_pSystemPrev;                       // +0x18
    CDirtySpatialEntityTSList m_DirtyEntities; // +0x20
    CDirtySpatialFastMutex m_Mutex;            // +0x40
    bool m_bUpdating;                          // +0x50
};
static_assert(offsetof(CDirtySpatialPartitionEntityList, m_DirtyEntities) == 0x20, "m_DirtyEntities offset");
static_assert(offsetof(CDirtySpatialPartitionEntityList, m_Mutex) == 0x40, "m_Mutex offset");
static_assert(offsetof(CDirtySpatialPartitionEntityList, m_bUpdating) == 0x50, "m_bUpdating offset");
static_assert(sizeof(CDirtySpatialPartitionEntityList) == 0x60, "CDirtySpatialPartitionEntityList size");

// server.dll:0x0690c0 (78 B) — public SDK g_DirtySpatialPartitionEntityList (server.dll:0x11f83c0)
static CDirtySpatialPartitionEntityList g_DirtySpatialPartitionEntityList;
