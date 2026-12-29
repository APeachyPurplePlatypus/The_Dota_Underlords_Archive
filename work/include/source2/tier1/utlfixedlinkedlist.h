#pragma once
// src: public Source SDK public/tier1/utlfixedmemory.h and utlfixedlinkedlist.h; bodies from the recorded
//      CUtlFixedLinkedList<CResponseQueue::CDeferredResponse>::Remove (server.dll:0x7e2460, work/src/tus/
//      server_wave49_utlfixedlinkedlist_remove.cpp). An index is the address of the element; 0 is the invalid index.
#include <new>
#include <stddef.h>
#include <stdint.h>

#include "../tier0_memalloc_iface.h"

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

        bool operator==(const Iterator_t it) const {
            return m_pBlockHeader == it.m_pBlockHeader && m_nIndex == it.m_nIndex;
        }
        bool operator!=(const Iterator_t it) const {
            return m_pBlockHeader != it.m_pBlockHeader || m_nIndex != it.m_nIndex;
        }
    };

    // src: public Source SDK tier1/utlfixedmemory.h; inlined in CResponseQueueManager::GameInit (server.dll:0x7b2430)
    CUtlFixedMemory(int nGrowSize = 0, int nInitSize = 0)
        : m_pBlocks(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {
        Init(nGrowSize, nInitSize);
    }

    // src: public Source SDK tier1/utlfixedmemory.h; also inlined in CResponseQueue::Destroy (server.dll:0x7b2589)
    void Purge() {
        BlockHeader_t* pBlock = m_pBlocks;
        while (pBlock) {
            BlockHeader_t* pNext = pBlock->m_pNext;
            g_pMemAlloc->Free(pBlock);
            pBlock = pNext;
        }
        m_pBlocks = nullptr;
        m_nAllocationCount = 0;
    }

    void Init(int nGrowSize = 0, int nInitSize = 0) {
        Purge();
        m_nGrowSize = nGrowSize;
        Grow(nInitSize);
    }

    static intptr_t InvalidIndex() { return 0; }
    bool IsIdxValid(intptr_t i) const { return i != InvalidIndex(); }
    static Iterator_t InvalidIterator() { return Iterator_t(nullptr, 0); }

    bool IsValidIterator(const Iterator_t& it) const {
        return it.m_pBlockHeader && it.m_nIndex >= 0 && it.m_nIndex < it.m_pBlockHeader->m_nBlockSize;
    }

    Iterator_t First() const {
        return m_pBlocks ? Iterator_t(m_pBlocks, 0) : InvalidIterator();
    }

    Iterator_t Next(const Iterator_t& it) const {
        if (!IsValidIterator(it)) {
            return InvalidIterator();
        }
        BlockHeader_t* pHeader = it.m_pBlockHeader;
        if (it.m_nIndex + 1 < pHeader->m_nBlockSize) {
            return Iterator_t(pHeader, it.m_nIndex + 1);
        }
        return pHeader->m_pNext ? Iterator_t(pHeader->m_pNext, 0) : InvalidIterator();
    }

    intptr_t GetIndex(const Iterator_t& it) const {
        if (!IsValidIterator(it)) {
            return InvalidIndex();
        }
        return reinterpret_cast<intptr_t>(&reinterpret_cast<T*>(it.m_pBlockHeader + 1)[it.m_nIndex]);
    }

    intptr_t GetIndexChecked(const Iterator_t& it) const {
        if (!IsValidIterator(it)) {
            return InvalidIndex();
        }
        return GetIndex(it);
    }

    T& Element(const Iterator_t& it) {
        return reinterpret_cast<T*>(it.m_pBlockHeader + 1)[it.m_nIndex];
    }

    T* Base() { return nullptr; }
    const T* Base() const { return nullptr; }
    T& operator[](intptr_t i) { return *reinterpret_cast<T*>(i); }
    const T& operator[](intptr_t i) const { return *reinterpret_cast<const T*>(i); }
    void Grow(int num = 1); // src: public SDK utlfixedmemory.h; server.dll:0x8ccd30, client.dll:0x885220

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

    bool IsIdxAfterStrict(intptr_t i, const Iterator_t& it) const {
        BlockHeader_t* pBlock = it.m_pBlockHeader;
        if (!pBlock || it.m_nIndex < 0 || it.m_nIndex >= pBlock->m_nBlockSize) {
            return false;
        }
        T* pElem = reinterpret_cast<T*>(i);
        T* pBlockStart = reinterpret_cast<T*>(pBlock + 1);
        if (pElem >= pBlockStart && pElem < pBlockStart + pBlock->m_nBlockSize) {
            return i > GetIndexChecked(it);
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

    // src: public Source SDK tier1/utlfixedlinkedlist.h; inlined in CResponseQueueManager::GameInit (server.dll:0x7b2430)
    CUtlFixedLinkedList(int growSize = 0, int initSize = 0)
        : m_Memory(growSize, initSize), m_LastAlloc(nullptr, 0) {
        m_Head = InvalidIndex();
        m_Tail = InvalidIndex();
        m_FirstFree = InvalidIndex();
        m_ElementCount = 0;
        m_TotalElements = 0;
    }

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

    bool IsValidIndexStrict(intptr_t i) const {
        if (i == InvalidIndex()) {
            return false;
        }
        if (m_Memory.IsIdxAfterStrict(i, m_LastAlloc)) {
            return false;
        }
        return (InternalElement(i).m_Previous != i) || (InternalElement(i).m_Next == i);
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

    void RemoveAll();

    CUtlFixedMemory<ListElem_t> m_Memory;
    intptr_t m_Head;
    intptr_t m_Tail;
    intptr_t m_FirstFree;
    intptr_t m_ElementCount;
    intptr_t m_TotalElements;
    typename CUtlFixedMemory<ListElem_t>::Iterator_t m_LastAlloc;
};

template <class T>
void CUtlFixedLinkedList<T>::RemoveAll() {
    if (m_LastAlloc == m_Memory.InvalidIterator()) {
        return;
    }

    for (typename CUtlFixedMemory<ListElem_t>::Iterator_t it = m_Memory.First();
         it != m_Memory.InvalidIterator();
         it = m_Memory.Next(it)) {
        intptr_t i = m_Memory.GetIndexChecked(it);
        if (IsValidIndexStrict(i)) {
            ListElem_t& internalElem = m_Memory.Element(it);
            internalElem.m_Element.~T();
            internalElem.m_Previous = i;
            internalElem.m_Next = m_FirstFree;
            m_FirstFree = i;
        }

        if (it == m_LastAlloc) {
            break;
        }
    }

    m_Head = InvalidIndex();
    m_Tail = InvalidIndex();
    m_ElementCount = 0;
}
