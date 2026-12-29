// src: public Source SDK public/tier1/utlfixedmemory.h & public/tier1/utlfixedlinkedlist.h;
//      CUtlFixedLinkedList<T>::RemoveAll (sizeof(T) == 16, trivial dtor; e.g. CParticleSystemQueryGameSystem::QueryInfo_t);
//      client.dll:0x8846d0 (504 B, 3 chunks) + server.dll:0x8cbbf0 (504 B, 3 chunks).
// Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlfixedlinkedlist.h"

// src: client.dll:0x86c1d0 (CParticleSystemQueryGameSystem::QueryInfo_t — 16-byte trivial element, sizeof(ListElem_t) == 0x20)
struct ParticleSystemQueryInfo_t {
    void* m_pQuery;
    int m_nRefCount;
};
static_assert(sizeof(ParticleSystemQueryInfo_t) == 0x10, "ParticleSystemQueryInfo_t size");
static_assert(sizeof(CUtlFixedLinkedList<ParticleSystemQueryInfo_t>::ListElem_t) == 0x20, "ListElem_t size");

template void CUtlFixedLinkedList<ParticleSystemQueryInfo_t>::RemoveAll();
