#pragma once
// src: public SDK tier1/utlmap.h (CUtlMap = a CUtlRBTree of key / element nodes ordered by the key's less function);
//      the shipped __FUNCTION__ strings spell the tree type as
//      `CUtlRBTree<struct CUtlMap<K,T,I,L>::Node_t,I,class CUtlMap<K,T,I,L>::CKeyLess,...>` (server.dll:0xbd5c60 and
//      the RemoveRebalance / NewNode instantiations recorded in work/src/tus/tier1_rbtree_removerebalance.cpp).
// Constructor evidence: client.dll:0x1992e0 / 0x19f170 build an unsigned-short-indexed map member inline (less
// function, memory 0 / 0, root 0xffff + count 0, first free / last alloc -1, element base 0) = the SDK constructor
// over the SDK CUtlRBTree constructor (tier1/utlrbtree.h).
// Shared by hs3 2026-11-29 (leg1's / p9's REQUESTs; supersedes work/src/tus/include/ct1_utlmap_shell.h).
// Not declared yet: Insert / InsertOrReplace / Find... that go through CUtlRBTree::Insert (its real signature has a
// mode parameter, see tier1/utlrbtree.h) - add them with the tree line.
#include "utlrbtree.h"

// src: public SDK tier1/utlrbtree.h CDefLess (functor form of the default less; RTTI-visible in the tree type names,
//      e.g. `CUtlMap<unsigned int,unsigned int,int,CDefLess<unsigned int> >`)
template <typename T>
class CDefLess {
public:
    CDefLess() {}
    CDefLess(int i) {}
    inline bool operator()(const T& lhs, const T& rhs) const { return (lhs < rhs); }
    inline bool operator!() const { return false; }
};

// src: public SDK tier1/utlmap.h (in key order); server.dll:0x3f81b0
#define FOR_EACH_MAP(mapName, iteratorName) \
    for (auto iteratorName = (mapName).FirstInorder(); iteratorName != (mapName).InvalidIndex(); \
         iteratorName = (mapName).NextInorder(iteratorName))

// src: public SDK tier1/utlmap.h (walks every allocated node, valid or not: the name scans of the item schema,
//      server.dll:0x9bbc60 / 0x9bbfe0)
#define FOR_EACH_MAP_FAST(mapName, iteratorName) \
    for (int iteratorName = 0; iteratorName < (mapName).MaxElement(); ++iteratorName) \
        if (!(mapName).IsValidIndex(iteratorName)) \
            continue; \
        else

template <typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)(const K&, const K&)>
class CUtlMap {
public:
    typedef K KeyType_t;
    typedef T ElemType_t;
    typedef I IndexType_t;

    CUtlMap(int growSize = 0, int initSize = 0, LessFunc_t lessfunc = 0) : m_Tree(growSize, initSize, CKeyLess(lessfunc)) {}
    CUtlMap(LessFunc_t lessfunc) : m_Tree(CKeyLess(lessfunc)) {}

    // src: public SDK SetLessFunc, server.dll 0xa41000 installs the comparator after construction.
    void SetLessFunc(LessFunc_t lessfunc) { m_Tree.SetLessFunc(CKeyLess(lessfunc)); }

    ElemType_t& Element(IndexType_t i) { return m_Tree.Element(i).elem; }
    const ElemType_t& Element(IndexType_t i) const { return m_Tree.Element(i).elem; }
    ElemType_t& operator[](IndexType_t i) { return m_Tree.Element(i).elem; }
    const ElemType_t& operator[](IndexType_t i) const { return m_Tree.Element(i).elem; } // public SDK
    KeyType_t& Key(IndexType_t i) { return m_Tree.Element(i).key; }
    const KeyType_t& Key(IndexType_t i) const { return m_Tree.Element(i).key; }

    unsigned int Count() const { return m_Tree.Count(); }
    // src: public SDK tier1/utlmap.h MaxElement (the bound of FOR_EACH_MAP_FAST)
    IndexType_t MaxElement() const { return m_Tree.MaxElement(); }
    bool IsValidIndex(IndexType_t i) const { return m_Tree.IsValidIndex(i); }
    static IndexType_t InvalidIndex() { return CTree::InvalidIndex(); }

    IndexType_t Find(const KeyType_t& key) const
    {
        Node_t dummyNode;
        dummyNode.key = key;
        return m_Tree.Find(dummyNode);
    }

    // The search most maps of the shipped modules inline: the bare key goes to the less function by reference and no
    // node is built (client.dll:0x808a70 passes the caller's `const unsigned int&` through; 0x808870 the parameter home).
    // guess: name; the public Find above builds a dummy node and stays for its users.
    IndexType_t FindKey(const KeyType_t& key) const
    {
        const LessFunc_t& lessFunc = m_Tree.m_LessFunc.m_LessFunc;
        IndexType_t current = m_Tree.Root();
        while (current != InvalidIndex()) {
            if (lessFunc(key, Key(current)))
                current = m_Tree.LeftChild(current);
            else if (lessFunc(Key(current), key))
                current = m_Tree.RightChild(current);
            else
                break;
        }
        return current;
    }

    // src: public SDK
    IndexType_t Insert(const KeyType_t& key, const ElemType_t& insert);
    // src: guess - key-only insertion (server.dll 0x9d0520).
    IndexType_t Insert(const KeyType_t& key);

    // src: public SDK; server.dll:0x999899, client.dll:0x8e5d19 (an equal key goes to the right)
    IndexType_t InsertWithDupes(const KeyType_t& key, const ElemType_t& insert)
    {
        Node_t node;
        node.key = key;
        node.elem = insert;
        return m_Tree.InsertAllowDuplicates(node);
    }

    // src: public SDK 1-arg Insert(key) pattern with duplicate-allowing tree insertion (client.dll:0x81e050)
    IndexType_t InsertWithDupes(const KeyType_t& key)
    {
        Node_t node(key);
        return m_Tree.InsertAllowDuplicates(node);
    }

    // src: public SDK. An equal key goes to the right (server.dll:0x3c31b0).
    IndexType_t InsertOrReplace(const KeyType_t& key, const ElemType_t& insert)
    {
        IndexType_t i = FindKey(key);
        if (i != InvalidIndex()) {
            Element(i) = insert;
            return i;
        }
        Node_t node;
        node.key = key;
        node.elem = insert;
        return m_Tree.InsertAllowDuplicates(node);
    }

    void RemoveAt(IndexType_t i) { m_Tree.RemoveAt(i); }
    // src: public SDK; server.dll:0x3c0051, 0x951ad0
    bool Remove(const KeyType_t& key)
    {
        Node_t node(key);
        return m_Tree.Remove(node);
    }
    void RemoveAll() { m_Tree.RemoveAll(); }
    void Purge() { m_Tree.Purge(); }
    // src: server.dll:0x9a600, 0x9cada0; client.dll:0x921c90. The public texts of this member walk the indices
    // (0 to MaxElement with IsValidIndex); the shipped functions walk in key order.
    void PurgeAndDeleteElements() {
        for (I i = m_Tree.FirstInorder(); i != m_Tree.InvalidIndex(); i = m_Tree.NextInorder(i))
            delete m_Tree.Element(i).elem;
        Purge();
    }

    IndexType_t FirstInorder() const { return m_Tree.FirstInorder(); }
    IndexType_t NextInorder(IndexType_t i) const { return m_Tree.NextInorder(i); }
    IndexType_t PrevInorder(IndexType_t i) const { return m_Tree.PrevInorder(i); }

    struct Node_t {
        Node_t() {}
        explicit Node_t(const KeyType_t& k) : key(k), elem() {} // the element is set to zero (server.dll:0x3c0055)
        Node_t(const KeyType_t& k, const ElemType_t& e) : key(k), elem(e) {} // copy-constructs key then elem (server.dll:0x9ca140, client.dll:0x920460)
        KeyType_t key;
        ElemType_t elem;
    };

    class CKeyLess {
    public:
        CKeyLess(const LessFunc_t& lessFunc) : m_LessFunc(lessFunc) {}
        bool operator!() { return !m_LessFunc; }
        bool operator()(const Node_t& left, const Node_t& right) const { return m_LessFunc(left.key, right.key); }
        LessFunc_t m_LessFunc;
    };

    typedef CUtlRBTree<Node_t, I, CKeyLess> CTree;

protected:
    CTree m_Tree;
};

template <typename K, typename T, typename I, typename LessFunc_t>
inline typename CUtlMap<K, T, I, LessFunc_t>::IndexType_t
CUtlMap<K, T, I, LessFunc_t>::Insert(const KeyType_t& key, const ElemType_t& insert)
{
    Node_t node;
    node.key = key;
    node.elem = insert;
    return m_Tree.Insert(node);
}
