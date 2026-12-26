// src: public Source SDK tier1/utlfixedmemory.h & utlfixedlinkedlist.h;
//      disasm server.dll:0x414e90 (499 B, 3 chunks); called by static dtor server.dll:0xc3dc70.
// Canonical Source 2 CUtlFixedLinkedList<T>::RemoveAll() for 0x58-byte trivial element (ListElem_t == 0x68 B).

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

        bool operator==(Iterator_t it) const {
            return m_pBlockHeader == it.m_pBlockHeader && m_nIndex == it.m_nIndex;
        }
        bool operator!=(Iterator_t it) const {
            return m_pBlockHeader != it.m_pBlockHeader || m_nIndex != it.m_nIndex;
        }
    };

    static intptr_t InvalidIndex() { return 0; }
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
        if (it.m_nIndex + 1 < it.m_pBlockHeader->m_nBlockSize) {
            return Iterator_t(it.m_pBlockHeader, it.m_nIndex + 1);
        }
        return it.m_pBlockHeader->m_pNext ? Iterator_t(it.m_pBlockHeader->m_pNext, 0) : InvalidIterator();
    }

    intptr_t GetIndex(const Iterator_t& it) const {
        if (!IsValidIterator(it)) {
            return InvalidIndex();
        }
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
            return i > GetIndex(it);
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

    typedef typename CUtlFixedMemory<ListElem_t>::Iterator_t Iterator_t;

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
        return (InternalElement(i).m_Previous != i) || (InternalElement(i).m_Next == i);
    }

    void RemoveAll();

    CUtlFixedMemory<ListElem_t> m_Memory;
    intptr_t m_Head;
    intptr_t m_Tail;
    intptr_t m_FirstFree;
    intptr_t m_ElementCount;
    intptr_t m_TotalElements;
    Iterator_t m_LastAlloc;
};

template <class T>
void CUtlFixedLinkedList<T>::RemoveAll() {
    if (m_LastAlloc == m_Memory.InvalidIterator()) {
        return;
    }
    for (Iterator_t it = m_Memory.First(); it != m_Memory.InvalidIterator(); it = m_Memory.Next(it)) {
        intptr_t i = m_Memory.GetIndex(it);
        if (IsValidIndex(i)) {
            ListElem_t& internalElem = InternalElement(i);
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

// src: guess - 0x58-byte element stored in static CUtlFixedLinkedList at server.dll:0x1279ab0
struct FixedListEntry58_t {
    uint64_t m_aWords[11];
};
static_assert(sizeof(FixedListEntry58_t) == 0x58, "FixedListEntry58_t size");
static_assert(sizeof(CUtlFixedLinkedList<FixedListEntry58_t>::ListElem_t) == 0x68, "ListElem_t size");

template void CUtlFixedLinkedList<FixedListEntry58_t>::RemoveAll();
