// src: str "CUtlRBTree<struct CUtlMap<char const *,class CUtlVector<class ChatLineID_t,class CUtlMemory<class ChatLineID_t,int> >,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,..." (tier1/utlrbtree.h)
//      server.dll:0x1fba30 (364 B) CUtlRBTree<CUtlMap<const char*, CUtlVector<ChatLineID_t>, int, StrLess_t>::Node_t, ...>::InsertAllowDuplicates
//      server.dll:0x2051a0 (663 B) CUtlRBTree<CUtlMap<const char*, CUtlVector<ChatLineID_t>, int, StrLess_t>::Node_t, ...>::NewNode
#include <stdint.h>

#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlvector.h"

class ChatLineID_t {
public:
    ChatLineID_t() : m_nValue(0) {}
    uint32_t m_nValue;
};
static_assert(sizeof(ChatLineID_t) == 4, "ChatLineID_t size");

using ChatLineNameLess_t = bool (*)(const char* const&, const char* const&);
using ChatLineTagMap_t = CUtlMap<const char*, CUtlVector<ChatLineID_t>, int, ChatLineNameLess_t>;
using ChatLineTagTree_t = ChatLineTagMap_t::CTree;

extern template int CUtlVector<ChatLineID_t>::InsertMultipleBefore(int elem, int num);
extern template void ChatLineTagTree_t::InsertRebalance(int elem);

template int ChatLineTagTree_t::NewNode(const ChatLineTagMap_t::Node_t* pCopyFrom);

template <>
int ChatLineTagTree_t::InsertAllowDuplicates(const ChatLineTagMap_t::Node_t& value) {
    int parent = InvalidIndex();
    bool left = false;

    auto findPosition = [&]() -> bool {
        int current = Root();
        while (current != InvalidIndex()) {
            parent = current;
            if (m_LessFunc(value, Element(current))) {
                left = true;
                current = LeftChild(current);
            } else if (m_LessFunc(Element(current), value)) {
                left = false;
                current = RightChild(current);
            } else {
                return false;
            }
        }
        return true;
    };

    auto insertAt = [&](int p, bool isLeft) -> int {
        int node = NewNode(&value);
        LinkToParent(node, p, isLeft);
        InsertRebalance(node);
        ++m_NumElements;
        return node;
    };

    if (!findPosition()) {
        return insertAt(parent, false);
    }
    return insertAt(parent, left);
}
