#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utllinkedlist.h`; RTTI CUtlLinkedList<T,I,ML,I,M>, UtlLinkedListElem_t<T,I>
#include "utlmemory.h"

template <class T, class I>
struct UtlLinkedListElem_t {
    T m_Element;
    I m_Previous;
    I m_Next;
};

template <class S, class M>
struct UtlLinkedListInvalidIndex_t {
    template <class U>
    static auto Eval(int) -> decltype(static_cast<S>(U::InvalidIndex())) {
        return static_cast<S>(U::InvalidIndex());
    }
    template <class U>
    static S Eval(...) {
        return (S)~0;
    }
    static S Get() { return Eval<M>(0); }
};

template <class T, class S = unsigned short, bool ML = false, class I = S, class M = CUtlMemory<UtlLinkedListElem_t<T, S>, I> >
class CUtlLinkedList {
public:
    typedef T ElemType_t;
    typedef S IndexType_t;
    typedef UtlLinkedListElem_t<T, S> ListElem_t;

    // src: public SDK tier1/utllinkedlist.h constructor (memory, m_LastAlloc, ConstructList, ResetDbgInfo); the two lists
    //      of the CCoJobMgr constructor server.dll:0xbeff04..0xbeff3d and 0xbeff5f..0xbeff9c
    CUtlLinkedList(int growSize = 0, int initSize = 0)
        : m_Memory(growSize, initSize), m_LastAlloc(m_Memory.InvalidIterator())
    {
        ConstructList();
        ResetDbgInfo();
    }
    ~CUtlLinkedList() { RemoveAll(); } // src: public SDK tier1/utllinkedlist.h; server.dll 0x412970 / client.dll 0x2d39c0

    static S InvalidIndex() { return UtlLinkedListInvalidIndex_t<S, M>::Get(); }
    static bool IsUtlMultiList() { return ML; }

    T& Element(I i) { return m_Memory[i].m_Element; }
    const T& Element(I i) const { return m_Memory[i].m_Element; }
    T& operator[](I i) { return m_Memory[i].m_Element; }
    I Count() const { return m_ElementCount; }
    // src: public SDK IsInList; the test against m_LastAlloc at server.dll:0xbf13f2 and 0xbf5230
    bool IsInList(I i) const {
        // an element after m_LastAlloc is allocated but not constructed
        if (!m_Memory.IsIdxValid(i) || m_Memory.IsIdxAfter(i, m_LastAlloc))
            return false;
        return Previous(i) != i;
    }
    I Head() const { return m_Head; }
    I Tail() const { return m_Tail; }
    I Next(I i) const { return InternalElement(i).m_Next; }
    I Previous(I i) const { return InternalElement(i).m_Previous; }
    // src: public SDK IsValidIndex; the test against m_LastAlloc at client.dll:0x7ffdb7. Not in the public SDK: the first test,
    //      client.dll:0x7ffd9b (seen only with an unsigned index; IsInList has none).
    bool IsValidIndex(I i) const {
        if (i == InvalidIndex() || !m_Memory.IsIdxValid(i) || m_Memory.IsIdxAfter(i, m_LastAlloc))
            return false;
        return (m_Memory[i].m_Previous != i) || (m_Memory[i].m_Next == i);
    }

    // Allocation
    I AllocInternal(bool bReserve = false);
    void FreeList(I elem);
    I Alloc(bool bReserve = false) { return AllocInternal(bReserve); }
    void Free(I elem);
    void Remove(I elem) { Free(elem); }
    // src: public SDK utllinkedlist.h: AddToTail() is InsertBefore(InvalidIndex()); out of line at client.dll:0x7e4100
    I InsertBefore(I before);
    I AddToTail() { return InsertBefore(InvalidIndex()); }
    I AddToTail(const T& src);
    I AddToHead(const T& src); // expanded at client.dll:0x5c94d4

    // src: public SDK Find / FindAndRemove; expanded at client.dll:0x801372
    I Find(const T& src) const {
        for (I i = Head(); i != InvalidIndex(); i = Next(i)) {
            if (Element(i) == src)
                return i;
        }
        return InvalidIndex();
    }
    bool FindAndRemove(const T& src) {
        I i = Find(src);
        if (i == InvalidIndex())
            return false;
        Remove(i);
        return true;
    }

    // Linkage
    void LinkBefore(I before, I elem);
    void LinkAfter(I after, I elem);
    void Unlink(I elem);
    void LinkToHead(I elem) { LinkAfter(InvalidIndex(), elem); }
    void LinkToTail(I elem) { LinkBefore(InvalidIndex(), elem); }

    void RemoveAll();
    void Purge();

    // src: public SDK ConstructList / ResetDbgInfo
    void ConstructList()
    {
        m_Head = InvalidIndex();
        m_Tail = InvalidIndex();
        m_FirstFree = InvalidIndex();
        m_ElementCount = 0;
        m_NumAlloced = 0;
    }
    void ResetDbgInfo() { m_pElements = m_Memory.Base(); }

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
        if (m_Memory.GetIndex(it) == InvalidIndex()) {
            UTL_ERROR(TIER1_PATH "utllinkedlist.h", 0x2c1, __FUNCTION__, "CUtlLinkedList overflow! (exhausted index range)\n");
        }
        m_LastAlloc = it;
        elem = m_Memory.GetIndex(m_LastAlloc);
        ++m_NumAlloced;
    } else {
        elem = m_FirstFree;
        m_FirstFree = InternalElement(m_FirstFree).m_Next;
    }
    if (!ML || !bReserve) {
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
}

template <class T, class S, bool ML, class I, class M>
I CUtlLinkedList<T, S, ML, I, M>::InsertBefore(I before) {
    I newNode = AllocInternal();
    if (newNode == InvalidIndex())
        return newNode;
    LinkBefore(before, newNode);
    Construct(&Element(newNode));
    return newNode;
}

template <class T, class S, bool ML, class I, class M>
I CUtlLinkedList<T, S, ML, I, M>::AddToTail(const T& src) {
    I newNode = AllocInternal();
    if (newNode == InvalidIndex())
        return newNode;
    LinkToTail(newNode);
    CopyConstruct(&Element(newNode), src);
    return newNode;
}

template <class T, class S, bool ML, class I, class M>
I CUtlLinkedList<T, S, ML, I, M>::AddToHead(const T& src) {
    I newNode = AllocInternal();
    if (newNode == InvalidIndex())
        return newNode;
    LinkToHead(newNode);
    CopyConstruct(&Element(newNode), src);
    return newNode;
}

// Unlink, LinkBefore, LinkAfter: src: public SDK 2013 tier1/utllinkedlist.h (RESTRICT element pointer, and the new
// neighbour kept in a local); server.dll:0xbf0870 and 0xbf12c0 have Unlink and LinkBefore expanded. LinkAfter reads the new
// neighbour back from the element (client.dll:0x5c95b0).
template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::Unlink(I elem) {
    if (IsInList(elem)) {
        ListElem_t* __restrict pOldElem = &m_Memory[elem];
        if (pOldElem->m_Previous != InvalidIndex())
            m_Memory[pOldElem->m_Previous].m_Next = pOldElem->m_Next;
        else
            m_Head = pOldElem->m_Next;
        if (pOldElem->m_Next != InvalidIndex())
            m_Memory[pOldElem->m_Next].m_Previous = pOldElem->m_Previous;
        else
            m_Tail = pOldElem->m_Previous;
        pOldElem->m_Previous = pOldElem->m_Next = elem;
        --m_ElementCount;
    }
}

template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::LinkBefore(I before, I elem) {
    Unlink(elem);
    ListElem_t* __restrict pNewElem = &m_Memory[elem];
    pNewElem->m_Next = before;
    S newPrevious;
    if (before == InvalidIndex()) {
        newPrevious = m_Tail;
        pNewElem->m_Previous = m_Tail;
        m_Tail = elem;
    } else {
        ListElem_t* __restrict pBeforeElem = &m_Memory[before];
        newPrevious = pBeforeElem->m_Previous;
        pNewElem->m_Previous = pBeforeElem->m_Previous;
        pBeforeElem->m_Previous = elem;
    }
    if (newPrevious == InvalidIndex())
        m_Head = elem;
    else
        m_Memory[newPrevious].m_Next = elem;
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
    if (newElem.m_Next == InvalidIndex())
        m_Tail = elem;
    else
        InternalElement(newElem.m_Next).m_Previous = elem;
    ++m_ElementCount;
}

template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::RemoveAll() {
    if (m_LastAlloc.index == InvalidIndex())
        return;
    // src: public SDK tier1/utllinkedlist.h: a multilist walks the memory (elements are not all linked together);
    //      a plain list walks from the head (server.dll 0x412970 / client.dll 0x2d39c0)
    if (ML) {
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
    } else {
        I i = Head();
        I next;
        while (i != InvalidIndex()) {
            next = Next(i);
            ListElem_t& internalElem = InternalElement(i);
            Destruct(&internalElem.m_Element);
            internalElem.m_Previous = i;
            internalElem.m_Next = next == InvalidIndex() ? m_FirstFree : next;
            i = next;
        }
        if (Head() != InvalidIndex()) {
            m_FirstFree = Head();
        }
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
