// src: RTTI (.?AVCParticleSystemQueryGameSystem@@, vtable server.dll:0xf4ef58);
//      str "CUtlFixedMemory<struct UtlLinkedListElem_t<struct CParticleSystemQueryGameSystem::QueryInfo_t,..." (server.dll:0xf577a0);
//      work/include/source2/entity_common.h (CAutoGameSystem), tier1/utlhashtable.h (CUtlHashtable), tier1/utlvector.h (CUtlVector).
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "source2/entity_common.h"
#include "source2/tier1/utlhashtable.h"
#include "source2/tier1/utlvector.h"

// src: public/tier1/utlfixedmemory.h & utlfixedlinkedlist.h; server.dll:0x8ccd30 (Grow).
template <class T>
class CParticleQueryFixedMemory {
public:
    struct BlockHeader_t {
        BlockHeader_t* m_pNext;
        intptr_t m_nBlockSize;
    };

    struct Iterator_t {
        Iterator_t(BlockHeader_t* p, intptr_t i) : m_pBlockHeader(p), m_nIndex(i) {}
        BlockHeader_t* m_pBlockHeader;
        intptr_t m_nIndex;
    };

    CParticleQueryFixedMemory(int nGrowSize = 0, int nInitAllocationCount = 0)
        : m_pBlocks(nullptr), m_nAllocationCount(0), m_nGrowSize(nGrowSize) {
        Grow(nInitAllocationCount);
    }
    ~CParticleQueryFixedMemory();

    void Grow(int num = 1); // src: server.dll:0x8ccd30
    Iterator_t InvalidIterator() const { return Iterator_t(nullptr, 0); }

    BlockHeader_t* m_pBlocks; // +0x00
    int m_nAllocationCount;   // +0x08
    int m_nGrowSize;          // +0x0c
};

template <class T>
class CParticleQueryFixedLinkedList {
public:
    struct ListElem_t {
        T m_Element;
        intptr_t m_Previous;
        intptr_t m_Next;
    };

    CParticleQueryFixedLinkedList(int growSize = 0, int initSize = 0)
        : m_Memory(growSize, initSize), m_LastAlloc(m_Memory.InvalidIterator()) {
        ConstructList();
    }

    void ConstructList() {
        m_Head = 0;
        m_Tail = 0;
        m_FirstFree = 0;
        m_ElementCount = 0;
        m_TotalElements = 0;
        m_pElements = nullptr;
    }

    CParticleQueryFixedMemory<ListElem_t> m_Memory;           // +0x00
    intptr_t m_Head;                                          // +0x10
    intptr_t m_Tail;                                          // +0x18
    intptr_t m_FirstFree;                                     // +0x20
    intptr_t m_ElementCount;                                  // +0x28
    intptr_t m_TotalElements;                                 // +0x30
    typename CParticleQueryFixedMemory<ListElem_t>::Iterator_t m_LastAlloc; // +0x38
    ListElem_t* m_pElements;                                  // +0x48
};

class CParticleSystemQueryGameSystem : public CAutoGameSystem {
public:
    struct QueryInfo_t {
        uint64_t m_nKey;      // +0x00 guess: query handle/key
        void* m_pQueryObject; // +0x08 guess: query object
    };

    CParticleSystemQueryGameSystem() {}
    virtual ~CParticleSystemQueryGameSystem() {}

    void* m_pBaseNext;                                        // +0x10 guess: game system link
    CParticleQueryFixedLinkedList<QueryInfo_t> m_Queries;     // +0x18
    CUtlHashtable<uint32_t, intptr_t> m_QueryLookup;          // +0x68
    CUtlVector<void*> m_Items;                                // +0x88
};
static_assert(offsetof(CParticleSystemQueryGameSystem, m_Queries) == 0x18, "m_Queries offset");
static_assert(offsetof(CParticleSystemQueryGameSystem, m_QueryLookup) == 0x68, "m_QueryLookup offset");
static_assert(offsetof(CParticleSystemQueryGameSystem, m_Items) == 0x88, "m_Items offset");

// server.dll:0x0778a0 (130 B) — guess: variable name (global particle system query game system at server.dll:0x11f95a0)
static CParticleSystemQueryGameSystem g_ParticleSystemQueryGameSystem;
