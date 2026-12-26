// src: public Source SDK public/tier1/utlfixedmemory.h & public/tier1/utlfixedlinkedlist.h
//      CUtlFixedLinkedList<T>::LinkAfter;
//      RTTI (.?AUCDeferredResponse@CResponseQueue@@ @ server.dll:0xefdf00);
//      disasm server.dll:0x7e4450 (442 B, stride 0x260), server.dll:0x907e70 (442 B, stride 0x760); its element is
//      LagRecord: stored type name in server.dll:0x908030, called with it by server.dll:0x8fadb0.
// Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include.

#include <stddef.h>
#include <stdint.h>

#include "source2/server_lag_record.h"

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

    void LinkAfter(intptr_t after, intptr_t elem) {
        if (IsInList(elem)) {
            Unlink(elem);
        }
        ListElem_t& newElem = InternalElement(elem);
        newElem.m_Previous = after;
        if (after == InvalidIndex()) {
            newElem.m_Next = m_Head;
            m_Head = elem;
        } else {
            newElem.m_Next = InternalElement(after).m_Next;
            InternalElement(after).m_Next = elem;
        }
        if (newElem.m_Next == InvalidIndex()) {
            m_Tail = elem;
        } else {
            InternalElement(newElem.m_Next).m_Previous = elem;
        }
        ++m_ElementCount;
    }

    CUtlFixedMemory<ListElem_t> m_Memory;
    intptr_t m_Head;
    intptr_t m_Tail;
    intptr_t m_FirstFree;
    intptr_t m_ElementCount;
    intptr_t m_TotalElements;
    typename CUtlFixedMemory<ListElem_t>::Iterator_t m_LastAlloc;
};

class CResponseQueue {
public:
    struct CDeferredResponse {
        uint64_t m_Words[74];
    };
};

static_assert(sizeof(CUtlFixedLinkedList<CResponseQueue::CDeferredResponse>::ListElem_t) == 0x260, "0x260 stride");
static_assert(sizeof(CUtlFixedLinkedList<LagRecord>::ListElem_t) == 0x760, "0x760 stride");

template void CUtlFixedLinkedList<CResponseQueue::CDeferredResponse>::LinkAfter(intptr_t, intptr_t);
template void CUtlFixedLinkedList<LagRecord>::LinkAfter(intptr_t, intptr_t);
