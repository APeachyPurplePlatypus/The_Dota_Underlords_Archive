#pragma once
// src: public Source SDK public/tier1/utlfixedmemory.h and utlfixedlinkedlist.h; bodies from the recorded
//      CUtlFixedLinkedList<CResponseQueue::CDeferredResponse>::Remove (server.dll:0x7e2460, work/src/tus/
//      server_wave49_utlfixedlinkedlist_remove.cpp). An index is the address of the element; 0 is the invalid index.
#include <new>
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
        intptr_t nStart = reinterpret_cast<intptr_t>(pBlock + 1);
        intptr_t nEnd = nStart + pBlock->m_nBlockSize * static_cast<intptr_t>(sizeof(T));
        if (static_cast<uintptr_t>(i) >= static_cast<uintptr_t>(nStart)
            && static_cast<uintptr_t>(i) < static_cast<uintptr_t>(nEnd)) {
            intptr_t nCur = reinterpret_cast<intptr_t>(pBlock + 1) + it.m_nIndex * static_cast<intptr_t>(sizeof(T));
            if (i <= nCur) {
                return false;
            }
            return true;
        }
        T* pElem = reinterpret_cast<T*>(i);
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
    T& Element(intptr_t i) { return InternalElement(i).m_Element; }
    const T& Element(intptr_t i) const { return InternalElement(i).m_Element; }
    T& operator[](intptr_t i) { return InternalElement(i).m_Element; }
    const T& operator[](intptr_t i) const { return InternalElement(i).m_Element; }

    intptr_t AllocInternal(); // src: client.dll:0x884b00 (public SDK CUtlFixedLinkedList::AllocInternal)

    void LinkBefore(intptr_t after, intptr_t elem) {
        Unlink(elem);
        ListElem_t& newElem = InternalElement(elem);
        newElem.m_Next = after;
        intptr_t prev;
        if (after == InvalidIndex()) {
            prev = m_Tail;
            newElem.m_Previous = prev;
            m_Tail = elem;
        } else {
            prev = InternalElement(after).m_Previous;
            newElem.m_Previous = prev;
            InternalElement(after).m_Previous = elem;
        }
        if (prev == InvalidIndex()) {
            m_Head = elem;
        } else {
            InternalElement(prev).m_Next = elem;
        }
        ++m_ElementCount;
    }

    intptr_t InsertBefore(intptr_t after) {
        intptr_t elem = AllocInternal();
        if (elem != InvalidIndex()) {
            LinkBefore(after, elem);
            ::new (&InternalElement(elem).m_Element) T();
        }
        return elem;
    }

    intptr_t AddToTail() {
        return InsertBefore(InvalidIndex());
    }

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
        if (i == InvalidIndex() || m_Memory.IsIdxAfter(i, m_LastAlloc)) {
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
