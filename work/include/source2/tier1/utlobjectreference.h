#pragma once
// src: public SDK tier1/utlobjectreference.h (CUtlReference / CUtlReferenceList / DECLARE_REFERENCED_CLASS: pointers
//      to an object that are cleared when the object goes away) over tier1/utlintrusivelist.h (CUtlIntrusiveDList).
// Binary evidence: server.dll:0x18e940..0x18e96b (CDAC_AttackRecordManager, vtable slot 11) destroys each
// CDAC_AttackRecord inline before its sized delete: it walks the chain that starts at record+0x00, clears three
// pointers per node (next, previous, object) and then the head = the SDK ~CUtlReferenceList body.
// client.dll:0x7434ea..0x743565 (C_PathParticleRope::ClientThink) assigns an effect to a CUtlReference: Set, with the list's
// RemoveNode and AddToHead expanded. The SDK destructor of CUtlReference is not declared yet.
#include <stddef.h>

// src: public SDK tier1/utlintrusivelist.h (doubly-linked list threaded through the nodes' m_pNext / m_pPrev)
template <class T>
class CUtlIntrusiveDList {
public:
    T* m_pHead; // +0x00

    CUtlIntrusiveDList() : m_pHead(NULL) {}

    void RemoveNode(T* pNode)
    {
        if (pNode->m_pPrev) {
            pNode->m_pPrev->m_pNext = pNode->m_pNext;
            if (pNode->m_pNext)
                pNode->m_pNext->m_pPrev = pNode->m_pPrev;
        } else if (m_pHead == pNode) {
            m_pHead = pNode->m_pNext;
            if (m_pHead)
                m_pHead->m_pPrev = NULL;
        }
        pNode->m_pNext = pNode->m_pPrev = NULL;
    }

    void AddToHead(T* pNode)
    {
        pNode->m_pNext = m_pHead;
        if (m_pHead)
            m_pHead->m_pPrev = pNode;
        pNode->m_pPrev = NULL;
        m_pHead = pNode;
    }
};

template <class T>
class CUtlReference {
public:
    CUtlReference* m_pNext; // +0x00
    CUtlReference* m_pPrev; // +0x08
    T* m_pObject;           // +0x10

    void Set(T* pObject)
    {
        if (m_pObject != pObject) {
            Unlink();
            m_pObject = pObject;
            if (pObject)
                pObject->m_References.AddToHead(this);
        }
    }
    void operator=(T* pObject) { Set(pObject); }

    T* GetObject() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

protected:
    void Unlink()
    {
        if (m_pObject) {
            m_pObject->m_References.RemoveNode(this);
            m_pObject = NULL;
        }
    }
};

template <class T>
class CUtlReferenceList : public CUtlIntrusiveDList<CUtlReference<T> > {
public:
    ~CUtlReferenceList()
    {
        CUtlReference<T>* i = CUtlIntrusiveDList<CUtlReference<T> >::m_pHead;
        while (i) {
            CUtlReference<T>* n = i->m_pNext;
            i->m_pNext = NULL;
            i->m_pPrev = NULL;
            i->m_pObject = NULL;
            i = n;
        }
        CUtlIntrusiveDList<CUtlReference<T> >::m_pHead = NULL;
    }
};

// SDK form: the list is the class's first private member; CUtlReference is its friend.
#define DECLARE_REFERENCED_CLASS(_className)       \
private:                                           \
    CUtlReferenceList<_className> m_References;    \
    template <class T> friend class CUtlReference; \
                                                   \
public:
