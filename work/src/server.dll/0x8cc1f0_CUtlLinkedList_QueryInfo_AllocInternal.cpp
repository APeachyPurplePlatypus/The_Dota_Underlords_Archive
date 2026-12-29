// src: str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utllinkedlist.h" (server.dll:0xe15760, client.dll:0xd19ae0);
//      str "CUtlLinkedList<struct CParticleSystemQueryGameSystem::QueryInfo_t,__int64,1,__int64,class CUtlFixedMemory<struct UtlLinkedListElem_t<struct CParticleSystemQueryGameSystem::QueryInfo_t,__int64> > >::AllocInternal"
//          (server.dll:0xf57410, client.dll:0xe8d9e0);
//      caller CParticleSystemQueryGameSystem::PreSpawnGroupLoad (server.dll:0x89d1d0, client.dll:0x86c1d0) -> AddToTail -> InsertBefore -> AllocInternal(false);
//      server.dll:0x8cc1f0 / client.dll:0x884b00 (826 B, 2-DLL twin, /GL LTCG).
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/callqueue.h"
#include "source2/tier1/utlfixedlinkedlist.h"
#include "source2/tier1/utllinkedlist.h"

// Second shipped caller of LeafCodeInfo_t::LeafCodeInfo_t (server.dll:0x09bb70, client.dll:0x090830) with another
// file name, preventing LTCG constant-argument elimination on LeafCodeInfo_t (as in server_step_history_ltcg.cpp).
CCallQueue g_ParticleQueryCallQueue; // src: server.dll:0x1288af0 (CCallQueue constructor calls LeafCodeInfo_t)

// src: RTTI (.?AVCParticleSystemQueryGameSystem@@); struct QueryInfo_t (16 B, ListElem_t == 32 B)
class CParticleSystemQueryGameSystem {
public:
    struct QueryInfo_t {
        void* m_pQuery;  // +0x00
        int m_nRefCount; // +0x08
        QueryInfo_t() : m_pQuery(nullptr), m_nRefCount(0) {}
    };
};
static_assert(sizeof(CParticleSystemQueryGameSystem::QueryInfo_t) == 0x10, "QueryInfo_t size");
static_assert(sizeof(UtlLinkedListElem_t<CParticleSystemQueryGameSystem::QueryInfo_t, intptr_t>) == 0x20, "ListElem_t size");

template intptr_t CUtlLinkedList<
    CParticleSystemQueryGameSystem::QueryInfo_t,
    intptr_t,
    true,
    intptr_t,
    CUtlFixedMemory<UtlLinkedListElem_t<CParticleSystemQueryGameSystem::QueryInfo_t, intptr_t> >
>::InsertBefore(intptr_t);
