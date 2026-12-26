// src: public Source SDK public/tier1/utlfixedmemory.h & public/tier1/utlfixedlinkedlist.h
//      CUtlFixedLinkedList<CResponseQueue::CDeferredResponse>::Remove;
//      RTTI (.?AUCDeferredResponse@CResponseQueue@@ @ server.dll:0xefdf00);
//      disasm server.dll:0x7e2460 (276 B, stride 0x260).
// Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include.

#include <stddef.h>
#include <stdint.h>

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

    bool IsValidIndex(intptr_t i) const {
        if (i == InvalidIndex()) {
            return false;
        }
        if (m_Memory.IsIdxAfter(i, m_LastAlloc)) {
            return false;
        }
        return InternalElement(i).m_Previous != i;
    }

    bool IsInList(intptr_t i) const {
        if (!IsValidIndex(i)) {
            return false;
        }
        return InternalElement(i).m_Previous != i;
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

    void Remove(intptr_t elem) {
        Unlink(elem);
        InternalElement(elem).m_Element.~T();
        ListElem_t& base = InternalElement(elem);
        base.m_Next = m_FirstFree;
        m_FirstFree = elem;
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
    ~CDeferredCriteriaSet(); // server.dll:0x333270
};

struct CDeferredResponseResult {
    uint64_t m_Words[63];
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
    };
};

static_assert(offsetof(CResponseQueue::CDeferredResponse, m_Criteria) == 0x10, "m_Criteria offset");
static_assert(offsetof(CResponseQueue::CDeferredResponse, m_Response) == 0x58, "m_Response offset");
static_assert(sizeof(CResponseQueue::CDeferredResponse) == 0x250, "CDeferredResponse size");
static_assert(sizeof(CUtlFixedLinkedList<CResponseQueue::CDeferredResponse>::ListElem_t) == 0x260, "0x260 stride");

template void CUtlFixedLinkedList<CResponseQueue::CDeferredResponse>::Remove(intptr_t);
