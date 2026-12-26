// src: RTTI CParticleSystemQueryGameSystem (client.dll vtable 0xe924d8, slot 23)
//      and CParticleSystemQuery (vtable 0xe92620).
#include "source2/particleslib_p12.h"
#include "source2/entity_common.h"
#include "source2/tier1/utlfixedlinkedlist.h"
#include "source2/tier1/utlhashtable.h"
#include "source2/tier1/utlvector.h"

// src: client.dll:0x86c396 allocates 0x80 bytes, initializes the key and flag,
// then constructs the updater at +0x10. Its CTSListBase requires 16-byte
// alignment (0xbca4da). The updater destructor is at 0xbca630.
class alignas(16) CParticleSystemQuery {
public:
    virtual void v0();

    uint32_t m_nKey;
    bool m_bActive;
    CParticleJobUpdater m_Updater;
};
static_assert(sizeof(CParticleSystemQuery) == 0x80, "query size");

// src: server.dll:0x0778a0 system layout, client.dll:0x86c3cf query
// insertion and 0x86c4f7 pending deletion list.
class CParticleSystemQueryGameSystem : public CAutoGameSystem {
public:
    struct QueryInfo_t {
        CParticleSystemQuery* m_pQuery;
        int m_nRefCount;
    };

    void v23() override;

    void* m_pNext;
    CUtlFixedLinkedList<QueryInfo_t> m_Queries;
    CUtlFixedLinkedList<QueryInfo_t>::ListElem_t* m_pElements; // +0x60, see server initializer
    CUtlHashtable<uint32_t, intptr_t> m_QueryLookup;
    CUtlVector<CParticleSystemQuery*> m_PendingDeletes;
};
static_assert(sizeof(CUtlFixedLinkedList<CParticleSystemQueryGameSystem::QueryInfo_t>) == 0x48, "list");
static_assert(sizeof(CUtlHashtable<uint32_t, intptr_t>) == 0x20, "hash");
static_assert(offsetof(CParticleSystemQueryGameSystem, m_PendingDeletes) == 0x88, "pending queries");

// src: guess - delete retired queries and retain vector storage for reuse.
void CParticleSystemQueryGameSystem::v23() {
    const int count = m_PendingDeletes.Count();
    for (int i = 0; i < count; ++i)
        delete m_PendingDeletes[i];
    m_PendingDeletes.RemoveAll();
}
