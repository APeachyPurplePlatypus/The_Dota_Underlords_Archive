#pragma once
// Variant of source2/tier1/utllinkedlist.h whose AllocInternal honours bReserve (client.dll:0xb024d0 stores InvalidIndex when reserving).
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utllinkedlist.h`; RTTI CUtlLinkedList<T,I,ML,I,M>, UtlLinkedListElem_t<T,I>
#include "../../../include/source2/tier1/utlmemory.h"

template <class T, class I>
struct UtlLinkedListElem_t {
    T m_Element;
    I m_Previous;
    I m_Next;
};

template <class T, class S = unsigned short, bool ML = false, class I = S, class M = CUtlMemory<UtlLinkedListElem_t<T, S>, I> >
class CUtlLinkedList {
public:
    typedef T ElemType_t;
    typedef S IndexType_t;
    typedef UtlLinkedListElem_t<T, S> ListElem_t;

    CUtlLinkedList() {}

    static S InvalidIndex() { return (S)~0; }
    static bool IsUtlMultiList() { return ML; }

    T& Element(I i) { return m_Memory[i].m_Element; }
    const T& Element(I i) const { return m_Memory[i].m_Element; }
    T& operator[](I i) { return m_Memory[i].m_Element; }
    I Count() const { return m_ElementCount; }
    bool IsInList(I i) const { return m_Memory.IsIdxValid(i) && (m_Memory[i].m_Previous != i); }
    I Head() const { return m_Head; }
    I Tail() const { return m_Tail; }
    I Next(I i) const { return InternalElement(i).m_Next; }
    I Previous(I i) const { return InternalElement(i).m_Previous; }
    bool IsValidIndex(I i) const {
        if (!m_Memory.IsIdxValid(i))
            return false;
        return (m_Memory[i].m_Previous != i) || (m_Memory[i].m_Next == i);
    }

    // Allocation
    I AllocInternal(bool bReserve = false);
    void FreeList(I elem);
    I Alloc(bool bReserve = false) { return AllocInternal(bReserve); }
    void Free(I elem);

    // Linkage
    void LinkBefore(I before, I elem);
    void LinkAfter(I after, I elem);
    void Unlink(I elem);
    void LinkToHead(I elem) { LinkAfter(InvalidIndex(), elem); }
    void LinkToTail(I elem) { LinkBefore(InvalidIndex(), elem); }

    void RemoveAll();
    void Purge();

    ListElem_t& InternalElement(I i) { return m_Memory[i]; }
    const ListElem_t& InternalElement(I i) const { return m_Memory[i]; }

    M m_Memory;
    S m_Head;
    S m_Tail;
    S m_FirstFree;
    S m_ElementCount;
    S m_NumAlloced;
    typename M::Iterator_t m_LastAlloc;
    ListElem_t* m_pElements;
};

template <class T, class S, bool ML, class I, class M>
I CUtlLinkedList<T, S, ML, I, M>::AllocInternal(bool bReserve) {
    I elem;
    if (m_FirstFree == InvalidIndex()) {
        typename M::Iterator_t it = m_Memory.IsValidIterator(m_LastAlloc) ? m_Memory.Next(m_LastAlloc) : m_Memory.First();
        if (!m_Memory.IsValidIterator(it)) {
            m_Memory.Grow();
            m_pElements = m_Memory.Base();
            it = m_Memory.IsValidIterator(m_LastAlloc) ? m_Memory.Next(m_LastAlloc) : m_Memory.First();
            if (!m_Memory.IsValidIterator(it)) {
                UTL_ERROR(TIER1_PATH "utllinkedlist.h", 0x2b8, __FUNCTION__, "CUtlLinkedList overflow! (exhausted memory allocator)\n");
            }
        }
        if (it.index == InvalidIndex()) {
            UTL_ERROR(TIER1_PATH "utllinkedlist.h", 0x2c1, __FUNCTION__, "CUtlLinkedList overflow! (exhausted index range)\n");
        }
        elem = it.index;
        m_LastAlloc = it;
        ++m_NumAlloced;
    } else {
        elem = m_FirstFree;
        m_FirstFree = InternalElement(m_FirstFree).m_Next;
    }
    if (!bReserve) {
        InternalElement(elem).m_Next = elem;
        InternalElement(elem).m_Previous = elem;
    } else {
        InternalElement(elem).m_Next = InvalidIndex();
        InternalElement(elem).m_Previous = InvalidIndex();
    }
    return elem;
}

template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::Free(I elem) {
    Unlink(elem);
    ListElem_t& internalElem = InternalElement(elem);
    Destruct(&internalElem.m_Element);
    internalElem.m_Next = m_FirstFree;
    m_FirstFree = elem;
    internalElem.m_Previous = elem;
}

template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::Unlink(I elem) {
    if (IsInList(elem)) {
        ListElem_t* pList = m_Memory.Base();
        ListElem_t& internalElem = pList[elem];
        if (internalElem.m_Previous != InvalidIndex())
            pList[internalElem.m_Previous].m_Next = internalElem.m_Next;
        else
            m_Head = internalElem.m_Next;
        if (internalElem.m_Next != InvalidIndex())
            pList[internalElem.m_Next].m_Previous = internalElem.m_Previous;
        else
            m_Tail = internalElem.m_Previous;
        internalElem.m_Previous = internalElem.m_Next = elem;
        --m_ElementCount;
    }
}

template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::LinkBefore(I before, I elem) {
    Unlink(elem);
    ListElem_t& newElem = InternalElement(elem);
    newElem.m_Next = before;
    if (before == InvalidIndex()) {
        newElem.m_Previous = m_Tail;
        m_Tail = elem;
    } else {
        ListElem_t& beforeElem = InternalElement(before);
        newElem.m_Previous = beforeElem.m_Previous;
        beforeElem.m_Previous = elem;
    }
    if (newElem.m_Previous != InvalidIndex())
        InternalElement(newElem.m_Previous).m_Next = elem;
    else
        m_Head = elem;
    ++m_ElementCount;
}

template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::LinkAfter(I after, I elem) {
    Unlink(elem);
    ListElem_t& newElem = InternalElement(elem);
    newElem.m_Previous = after;
    if (after == InvalidIndex()) {
        newElem.m_Next = m_Head;
        m_Head = elem;
    } else {
        ListElem_t& afterElem = InternalElement(after);
        newElem.m_Next = afterElem.m_Next;
        afterElem.m_Next = elem;
    }
    if (newElem.m_Next != InvalidIndex())
        InternalElement(newElem.m_Next).m_Previous = elem;
    else
        m_Tail = elem;
    ++m_ElementCount;
}

template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::RemoveAll() {
    if (m_LastAlloc.index == InvalidIndex())
        return;
    for (typename M::Iterator_t it = m_Memory.First(); m_Memory.IsValidIterator(it); it = m_Memory.Next(it)) {
        I i = m_Memory.GetIndex(it);
        ListElem_t& internalElem = InternalElement(i);
        if (IsValidIndex(i)) {
            Destruct(&internalElem.m_Element);
            internalElem.m_Previous = i;
            internalElem.m_Next = m_FirstFree;
            m_FirstFree = i;
        }
        if (it.index == m_LastAlloc.index)
            break;
    }
    m_Head = InvalidIndex();
    m_Tail = InvalidIndex();
    m_ElementCount = 0;
}

template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::Purge() {
    RemoveAll();
    m_FirstFree = InvalidIndex();
    m_Memory.Purge();
    m_NumAlloced = 0;
    m_LastAlloc = typename M::Iterator_t(InvalidIndex());
    m_pElements = m_Memory.Base();
}
