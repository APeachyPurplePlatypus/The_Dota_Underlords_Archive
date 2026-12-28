// src: public/tier1/utlrbtree.h; RTTI CUtlRBTree<T, I, L, M>;
//      server.dll:0x7706e0 (404 B), 0xa58500 (423 B), 0xbee390 (408 B),
//      client.dll:0x7254b0 (404 B), 0x725990 (404 B), 0xc07b80 (408 B).
// Reconstructed Source 2 CUtlRBTree<T, I, L, M>::Insert(const T& insert, int nMode) out-of-line
// instantiations (uses the real CUtlRBTree declaration in source2/tier1/utlrbtree.h without modifying
// the frozen header so CEconItemSchema::GetHandleForTag keeps its out-of-line call).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /d2OptimizeMagicStatics- /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlmap.h"

namespace {
template <class T, class I, typename L, class M>
inline I RBTree_InsertAt(CUtlRBTree<T, I, L, M>& tree, I parent, bool leftchild, const T& insert) {
    I newNode = tree.NewNode(&insert);
    tree.LinkToParent(newNode, parent, leftchild);
    tree.InsertRebalance(newNode);
    ++tree.m_NumElements;
    return newNode;
}

template <class T, class I, typename L, class M>
inline bool RBTree_FindInsertionPosition(const CUtlRBTree<T, I, L, M>& tree, const T& insert,
                                         bool bCheckForDuplicates, I& parent, bool& leftchild,
                                         bool& bIsDuplicate) {
    I current = tree.m_Root;
    parent = CUtlRBTree<T, I, L, M>::InvalidIndex();
    leftchild = false;
    bIsDuplicate = false;
    while (current != CUtlRBTree<T, I, L, M>::InvalidIndex()) {
        parent = current;
        if (tree.m_LessFunc(insert, tree.Element(current))) {
            leftchild = true;
            current = tree.LeftChild(current);
        } else if (!bCheckForDuplicates || tree.m_LessFunc(tree.Element(current), insert)) {
            leftchild = false;
            current = tree.RightChild(current);
        } else {
            bIsDuplicate = true;
            return false;
        }
    }
    return true;
}
} // namespace

template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::Insert(const T& insert, int nMode) {
    I parent = InvalidIndex();
    bool leftchild = false;
    bool bIsDuplicate = false;
    RBTree_FindInsertionPosition(*this, insert, nMode != 1, parent, leftchild, bIsDuplicate);
    if (bIsDuplicate) {
        if (nMode == 2) {
            Element(parent) = insert;
            return parent;
        }
        if (nMode == 0) {
            return RBTree_InsertAt(*this, parent, false, insert);
        }
        return parent;
    }
    return RBTree_InsertAt(*this, parent, leftchild, insert);
}

// CEconItemSchema::m_mapTags, tag name -> handle: server.dll:0x7706e0 (404 B; called at 0x9b97ea), client.dll:0x725990.
// src: str of the NewNode that both call (server.dll:0xeed8b0, client.dll:0xe4e270): key "char const *", value and index "int"
typedef CUtlMap<const char*, int, int> TagMap_t;
template int CUtlRBTree<TagMap_t::Node_t, int, TagMap_t::CKeyLess>::Insert(const TagMap_t::Node_t&, int);

// A set of names, the value is a bool that is set to true: client.dll:0x7254b0 (404 B; called at 0x707a7c and 0x7cf034)
typedef CUtlMap<const char*, bool, int> NameSet_t;
template int CUtlRBTree<NameSet_t::Node_t, int, NameSet_t::CKeyLess>::Insert(const NameSet_t::Node_t&, int);

// CStringRegistry, public SDK stringregistry.h (CUtlDict<int, unsigned short>): server.dll:0xa58500 (423 B; called at
// 0x960bd6 by the soundscape loader)
typedef CUtlMap<const char*, int, unsigned short> StringRegistryMap_t;
template unsigned short CUtlRBTree<StringRegistryMap_t::Node_t, unsigned short, StringRegistryMap_t::CKeyLess>::Insert(const StringRegistryMap_t::Node_t&, int);

// The block addresses of a memory pool (mempool.cpp): server.dll:0xbee390 (408 B; called at 0xbed6e9), client.dll:0xc07b80
template int CUtlRBTree<void*, int>::Insert(void* const&, int);
