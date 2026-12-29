// src: client.dll:0x6bf740 (363 B, called by CDACClientSimulation at 0x66b110 for net buffer IDs 0..9 and global
//      handler ctor at 0x038cd0; NewNode callee 0x6d7f50 is
//      CUtlRBTree<CUtlMap<EDACNetBuffer, IGameNetBufferHandler*, int, CDefLess<EDACNetBuffer>>::Node_t, int>::NewNode;
//      layout of CDACGameMessageRegistry from singleton constructor client.dll:0x6be050).
#include "source2/client_game_message_handlers.h"

template <class T, class I, typename L, class M>
static inline I RBTree_InsertAt(CUtlRBTree<T, I, L, M>& tree, I parent, bool leftchild, const T& insert) {
    I newNode = tree.NewNode(&insert);
    tree.LinkToParent(newNode, parent, leftchild);
    tree.InsertRebalance(newNode);
    ++tree.m_NumElements;
    return newNode;
}

template <class T, class I, typename L, class M>
static inline bool RBTree_FindInsertionPosition(const CUtlRBTree<T, I, L, M>& tree, const T& insert,
                                                I& parent, bool& leftchild) {
    I current = tree.m_Root;
    parent = CUtlRBTree<T, I, L, M>::InvalidIndex();
    leftchild = false;
    while (current != CUtlRBTree<T, I, L, M>::InvalidIndex()) {
        parent = current;
        if (tree.m_LessFunc(insert, tree.Element(current))) {
            leftchild = true;
            current = tree.LeftChild(current);
        } else if (tree.m_LessFunc(tree.Element(current), insert)) {
            leftchild = false;
            current = tree.RightChild(current);
        } else {
            return false;
        }
    }
    return true;
}

template <class T, class I, typename L, class M>
inline I CUtlRBTree<T, I, L, M>::InsertAllowDuplicates(const T& insert) {
    I parent = InvalidIndex();
    bool leftchild = false;
    if (!RBTree_FindInsertionPosition(*this, insert, parent, leftchild)) {
        return RBTree_InsertAt(*this, parent, false, insert);
    }
    return RBTree_InsertAt(*this, parent, leftchild, insert);
}

// client.dll:0x6bf740
void CDACGameMessageRegistry::RegisterNetBufferHandler(EDACNetBuffer eNetBuffer, IGameNetBufferHandler* pHandler) {
    if (m_mapNetBufferHandlers.FindKey(eNetBuffer) != m_mapNetBufferHandlers.InvalidIndex())
        return;

    m_mapNetBufferHandlers.InsertWithDupes(eNetBuffer, pHandler);
}
