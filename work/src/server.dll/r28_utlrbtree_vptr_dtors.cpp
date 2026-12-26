// src: RTTI (CEconItemAttributeDefinition at server.dll:0xf98350, CPhysicsGameSystem::PhysicsWorld_t at server.dll:0xe36eb8)

#include <stdint.h>
#include "source2/tier1/utlmemory.h"

template <class I>
struct RBTreeVLinks_t {
    I m_Left;
    I m_Right;
    I m_Parent;
    I m_Tag;
};

template <class T, class I>
struct RBTreeVNode_t : public RBTreeVLinks_t<I> {
    T m_Data;
};

template <class T, class I = int, typename L = bool (*)(const T&, const T&), class M = CUtlMemory<RBTreeVNode_t<T, I>, I> >
class CUtlRBTreeVptr {
public:
    typedef RBTreeVNode_t<T, I> Node_t;
    typedef typename M::Iterator_t Iterator_t;

    L m_LessFunc;
    M m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    Iterator_t m_LastAlloc;
    Node_t* m_pElements;

    static I InvalidIndex() { return (I)~0; }

    I LeftChild(I i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Left : InvalidIndex(); }

    bool IsValidIndex(I i) const {
        if (!m_Elements.IsIdxValid(i))
            return false;
        if (m_Elements.IsIdxAfter(i, m_LastAlloc))
            return false;
        return LeftChild(i) != i;
    }

    ~CUtlRBTreeVptr() { Purge(); }

    void RemoveAll() {
        if (m_LastAlloc.index != InvalidIndex()) {
            for (Iterator_t it = m_Elements.First(); it.index != InvalidIndex(); it = m_Elements.Next(it)) {
                I i = m_Elements.GetIndex(it);
                if (IsValidIndex(i)) {
                    m_Elements[i].m_Data.~T();
                    m_Elements[i].m_Right = m_FirstFree;
                    m_Elements[i].m_Left = i;
                    m_FirstFree = i;
                }
                if (it.index == m_LastAlloc.index)
                    break;
            }
            m_Root = InvalidIndex();
            m_NumElements = 0;
        }
        m_FirstFree = InvalidIndex();
    }

    void Purge() {
        RemoveAll();
        m_Elements.Purge();
        m_LastAlloc = m_Elements.InvalidIterator();
    }
};

// src: RTTI .?AVCEconItemAttributeDefinition@@ (vftable server.dll:0xf98350)
class CEconItemAttributeDefinition {
public:
    virtual void OnDestroy() {}
    ~CEconItemAttributeDefinition() {}
};

// src: RTTI .?AUPhysicsWorld_t@CPhysicsGameSystem@@ (vftable server.dll:0xe36eb8)
class CPhysicsGameSystem {
public:
    struct PhysicsWorld_t {
        virtual void OnDestroy() {}
        ~PhysicsWorld_t() {}
    };
};

struct EconAttrDefNode {
    uint64_t key;
    CEconItemAttributeDefinition value;
    uint64_t fields[11];
};

struct PhysicsWorldNode {
    uint64_t key;
    CPhysicsGameSystem::PhysicsWorld_t value;
    uint64_t fields[3];
};

template class CUtlRBTreeVptr<EconAttrDefNode, int>;
template class CUtlRBTreeVptr<PhysicsWorldNode, unsigned short>;

static_assert(sizeof(RBTreeVNode_t<EconAttrDefNode, int>) == 0x78, "node 0x78");
static_assert(sizeof(RBTreeVNode_t<PhysicsWorldNode, unsigned short>) == 0x30, "node 0x30");
