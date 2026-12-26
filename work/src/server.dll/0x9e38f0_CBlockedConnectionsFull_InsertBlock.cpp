// src: str "CUtlRBTree<struct CBlockedConnectionsFull::Block_t,unsigned int,..." at server.dll:0xfaa0f0 (NewNode 0xa4dc50, InsertRebalance 0xa52150):
//      server.dll:0x9e38f0 (413 B) CBlockedConnectionsFull::InsertBlock (guess: inserts a Block_t into both m_TreeA and m_TreeB via InsertIfNotFound)
#include <stdint.h>

#include "source2/server_blocked_connections.h"

extern template uint32_t CBlockedConnectionsFull::BlockTree_t::NewNode(const CBlockedConnectionsFull::Block_t* pCopyFrom);
extern template void CBlockedConnectionsFull::BlockTree_t::InsertRebalance(uint32_t elem);

void CBlockedConnectionsFull::InsertBlock(const Block_t& block) {
    auto insertIfNotFound = [&](BlockTree_t& tree) {
        uint32_t current = tree.Root();
        uint32_t parent = BlockTree_t::InvalidIndex();
        bool leftchild = false;
        while (current != BlockTree_t::InvalidIndex()) {
            parent = current;
            if (tree.m_LessFunc(block, tree.Element(current))) {
                leftchild = true;
                current = tree.LeftChild(current);
            } else if (tree.m_LessFunc(tree.Element(current), block)) {
                leftchild = false;
                current = tree.RightChild(current);
            } else {
                return;
            }
        }

        uint32_t newNode = tree.NewNode(&block);
        tree.LinkToParent(newNode, parent, leftchild);
        tree.InsertRebalance(newNode);
        ++tree.m_NumElements;
    };

    insertIfNotFound(m_TreeA);
    insertIfNotFound(m_TreeB);
}
