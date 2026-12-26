// src: public Source SDK public/tier1/utlfixedmemory.h & public/tier1/utlfixedlinkedlist.h
//      CUtlFixedLinkedList<CResponseQueue::CDeferredResponse>::InsertBefore;
//      RTTI (.?AUCDeferredResponse@CResponseQueue@@ @ server.dll:0xefdf00);
//      disasm server.dll:0x7e3540 (415 B, stride 0x260).
// Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include.

#include <stddef.h>
#include <stdint.h>
#include <new>

template <class T>
class CUtlFixedMemory {
public:
    struct BlockHeader_t {
        BlockHeader_t* m_pNext;
        intptr_t m_nBlockSize;
    };

    class Iterator_t {
    public:
        Iterator_t(BlockHeader_t* p, intptr_t i) : m_pBlockHeader(p), m_nIndex(i) {}
        BlockHeader_t* m_pBlockHeader;
        intptr_t m_nIndex;
    };

    intptr_t GetIndex(const Iterator_t& it) const {
        return reinterpret_cast<intptr_t>(&reinterpret_cast<T*>(it.m_pBlockHeader + 1)[it.m_nIndex]);
    }

    bool IsIdxAfter(intptr_t i, const Iterator_t& it) const {
        BlockHeader_t* pBlock = it.m_pBlockHeader;
        if (!pBlock || it.m_nIndex < 0 || it.m_nIndex >= pBlock->m_nBlockSize) {
            return false;
        }
        T* pElem = reinterpret_cast<T*>(i);
        T* pBlockStart = reinterpret_cast<T*>(pBlock + 1);
        if (pElem >= pBlockStart && pElem < pBlockStart + pBlock->m_nBlockSize) {
            if (i <= GetIndex(it)) {
                return false;
            }
            return true;
        }
        for (BlockHeader_t* pCur = pBlock->m_pNext; pCur != nullptr; pCur = pCur->m_pNext) {
            T* pStart = reinterpret_cast<T*>(pCur + 1);
            if (pElem >= pStart && pElem < pStart + pCur->m_nBlockSize) {
                return true;
            }
        }
        return false;
    }

    BlockHeader_t* m_pBlocks;
    int m_nAllocationCount;
    int m_nGrowSize;
};

template <class T>
class CUtlFixedLinkedList {
public:
    struct ListElem_t {
        T m_Element;
        intptr_t m_Previous;
        intptr_t m_Next;
    };

    static intptr_t InvalidIndex() { return 0; }

    ListElem_t& InternalElement(intptr_t i) { return *reinterpret_cast<ListElem_t*>(i); }
    const ListElem_t& InternalElement(intptr_t i) const { return *reinterpret_cast<const ListElem_t*>(i); }

    bool IsInList(intptr_t i) const {
        if (i != InvalidIndex() && !m_Memory.IsIdxAfter(i, m_LastAlloc)) {
            return InternalElement(i).m_Previous != i;
        }
        return false;
    }

    void Unlink(intptr_t elem) {
        if (IsInList(elem)) {
            ListElem_t* pBase = &InternalElement(elem);
            if (pBase->m_Previous != InvalidIndex()) {
                InternalElement(pBase->m_Previous).m_Next = pBase->m_Next;
            } else {
                m_Head = pBase->m_Next;
            }
            if (pBase->m_Next != InvalidIndex()) {
                InternalElement(pBase->m_Next).m_Previous = pBase->m_Previous;
            } else {
                m_Tail = pBase->m_Previous;
            }
            pBase->m_Next = elem;
            pBase->m_Previous = elem;
            --m_ElementCount;
        }
    }

    void LinkBefore(intptr_t before, intptr_t elem) {
        Unlink(elem);
        ListElem_t& newElem = InternalElement(elem);
        newElem.m_Next = before;
        intptr_t prev;
        if (before == InvalidIndex()) {
            prev = m_Tail;
            newElem.m_Previous = prev;
            m_Tail = elem;
        } else {
            prev = InternalElement(before).m_Previous;
            newElem.m_Previous = prev;
            InternalElement(before).m_Previous = elem;
        }
        if (prev == InvalidIndex()) {
            m_Head = elem;
        } else {
            InternalElement(prev).m_Next = elem;
        }
        ++m_ElementCount;
    }

    intptr_t AllocInternal();

    intptr_t InsertBefore(intptr_t before) {
        intptr_t elem = AllocInternal();
        if (elem == InvalidIndex()) {
            return InvalidIndex();
        }
        LinkBefore(before, elem);
        new (&InternalElement(elem).m_Element) T();
        return elem;
    }

    CUtlFixedMemory<ListElem_t> m_Memory;
    intptr_t m_Head;
    intptr_t m_Tail;
    intptr_t m_FirstFree;
    intptr_t m_ElementCount;
    intptr_t m_TotalElements;
    typename CUtlFixedMemory<ListElem_t>::Iterator_t m_LastAlloc;
};

struct CDeferredCriteriaSet {
    uint32_t m_Words[15];
    CDeferredCriteriaSet();  // server.dll:0xbd45c0
    ~CDeferredCriteriaSet(); // server.dll:0x333270
};

struct CDeferredResponseResult {
    uint64_t m_Words[63];
    CDeferredResponseResult();  // server.dll:0xbd3ba0
    ~CDeferredResponseResult(); // server.dll:0xbd3d10
};

class CResponseQueue {
public:
    struct CDeferredResponse {
        virtual void Process();
        uint16_t m_nPriority;
        uint16_t m_nFlags;
        int32_t m_nQueueId;
        CDeferredCriteriaSet m_Criteria;
        int32_t m_nDispatchState;
        int32_t m_nType;
        int32_t m_nSpeakerHandle;
        CDeferredResponseResult m_Response;

        CDeferredResponse()
            : m_nPriority(0xffff),
              m_nQueueId(-1),
              m_Criteria(),
              m_nDispatchState(-1),
              m_nType(3),
              m_nSpeakerHandle(-1),
              m_Response() {}
    };
};

static_assert(offsetof(CResponseQueue::CDeferredResponse, m_Criteria) == 0x10, "m_Criteria offset");
static_assert(offsetof(CResponseQueue::CDeferredResponse, m_nDispatchState) == 0x4c, "m_nDispatchState offset");
static_assert(offsetof(CResponseQueue::CDeferredResponse, m_Response) == 0x58, "m_Response offset");
static_assert(sizeof(CResponseQueue::CDeferredResponse) == 0x250, "CDeferredResponse size");
static_assert(sizeof(CUtlFixedLinkedList<CResponseQueue::CDeferredResponse>::ListElem_t) == 0x260, "0x260 stride");

template intptr_t CUtlFixedLinkedList<CResponseQueue::CDeferredResponse>::InsertBefore(intptr_t);
