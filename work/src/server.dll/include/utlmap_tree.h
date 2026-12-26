#pragma once
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h` (CUtlRBTree overflow);
//      __FUNCTION__ text "CUtlRBTree<struct CUtlMap<K,V,I,L>::Node_t,I,class CUtlMap<K,V,I,L>::CKeyLess,class CUtlMemory<...> >::NewNode"
// public/tier1/utlmap.h: the parts of CUtlMap that its CUtlRBTree<Node_t, I, CKeyLess> instantiation needs,
// plus the CDefLess default less functor from public/tier1/utlrbtree.h.
#include "../../../include/source2/tier1/utlrbtree.h"

template <typename T>
class CDefLess {
public:
    CDefLess() {}
    CDefLess(int) {}
    bool operator()(const T& lhs, const T& rhs) const { return lhs < rhs; }
};

template <typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)(const K&, const K&)>
class CUtlMap {
public:
    typedef K KeyType_t;
    typedef T ElemType_t;
    typedef I IndexType_t;

    struct Node_t {
        K key;
        T elem;
    };

    class CKeyLess {
    public:
        CKeyLess(const LessFunc_t& lessFunc) : m_LessFunc(lessFunc) {}
        bool operator()(const Node_t& left, const Node_t& right) const { return m_LessFunc(left.key, right.key); }
        LessFunc_t m_LessFunc;
    };

    typedef CUtlRBTree<Node_t, I, CKeyLess, CUtlMemory<UtlRBTreeNode_t<Node_t, I>, I> > CTree;
};
