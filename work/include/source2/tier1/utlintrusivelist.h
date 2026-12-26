#pragma once
// Public Source SDK tier1/utlintrusivelist.h: lists that keep their links in the elements. Declaration subset.
// src: expanded in client.dll:0x842200 (RemoveNode, 0x84224d..0x84229c) and 0x83ec90 (AddToTail, 0x83ed36..0x83ed86).

namespace IntrusiveList {

// remove a node from a doubly linked list
template <class T>
inline void RemoveFromDList(T*& pHead, T* pWhich) {
    if (pWhich->m_pPrev) {
        pWhich->m_pPrev->m_pNext = pWhich->m_pNext;
        if (pWhich->m_pNext) {
            pWhich->m_pNext->m_pPrev = pWhich->m_pPrev;
        }
    } else {
        if (pHead == pWhich) {
            pHead = pWhich->m_pNext;
            if (pHead) {
                pHead->m_pPrev = nullptr;
            }
        }
    }
}

} // namespace IntrusiveList

// doubly linked list with a pointer to the last element
template <class T>
class CUtlIntrusiveDListWithTailPtr {
public:
    T* m_pHead;    // +0x00
    T* m_pTailPtr; // +0x08

    CUtlIntrusiveDListWithTailPtr() : m_pHead(nullptr), m_pTailPtr(nullptr) {}

    // The links are cleared in each branch: client.dll:0x83ec90 reads the tail before it clears m_pNext.
    void AddToTail(T* pNode) {
        if (!m_pTailPtr) {
            pNode->m_pNext = nullptr;
            pNode->m_pPrev = nullptr;
            m_pHead = pNode;
            m_pTailPtr = pNode;
        } else {
            pNode->m_pNext = nullptr;
            pNode->m_pPrev = m_pTailPtr;
            m_pTailPtr->m_pNext = pNode;
            m_pTailPtr = pNode;
        }
    }

    // The shipped form also clears the links of the removed node.
    void RemoveNode(T* pNode) {
        if (pNode == m_pTailPtr) {
            m_pTailPtr = pNode->m_pPrev;
        }
        IntrusiveList::RemoveFromDList(m_pHead, pNode);
        pNode->m_pPrev = nullptr;
        pNode->m_pNext = nullptr;
    }
};
