// src: str - CDACNetwork_Server message stats map at +0x130 (NewNode __FUNCTION__ at server.dll:0x2db2f0 names
//      `CUtlMap<enum EDACGameMessages,struct CDACNetwork_Server::MsgStats_t,int,class CDefLess<enum EDACGameMessages> >`);
//      called from server.dll:0x2a955d and 0x2ac2fc.
#include "source2/tier1/utlmap.h"

enum EDACGameMessages : int32_t {
    k_EDACGameMessages_None = 0
};

class CDACNetwork_Server {
public:
    // src: guess - 20-byte per-message stats updated at server.dll:0x2ac3a7..0x2ac3ce
    struct MsgStats_t {
        uint32_t m_unTotalCount;
        uint32_t m_unRoundCount;
        uint32_t m_unMaxBytes;
        uint32_t m_unTotalBytes;
        uint32_t m_unRoundBytes;
        MsgStats_t()
            : m_unTotalCount(0),
              m_unRoundCount(0),
              m_unMaxBytes(0),
              m_unTotalBytes(0),
              m_unRoundBytes(0) {}
    };
};
static_assert(sizeof(CDACNetwork_Server::MsgStats_t) == 20, "MsgStats_t size");

using MsgStatsMap = CUtlMap<EDACGameMessages, CDACNetwork_Server::MsgStats_t, int, CDefLess<EDACGameMessages>>;
static_assert(sizeof(MsgStatsMap::CTree::Node_t) == 0x28, "MsgStatsMap tree node stride");

// src: guess - equal-key path allocates a right child without descending (public SDK CUtlRBTree::Insert).
template <>
int MsgStatsMap::CTree::InsertAllowDuplicates(const MsgStatsMap::Node_t& value) {
    int parent = InvalidIndex();
    bool left = false;
    int current = Root();
    while (current != InvalidIndex()) {
        parent = current;
        if (m_LessFunc(value, Element(current))) {
            left = true;
            current = Links(current).m_Left;
        } else if (m_LessFunc(Element(current), value)) {
            left = false;
            current = Links(current).m_Right;
        } else {
            int node = NewNode(&value);
            LinkToParent(node, current, false);
            InsertRebalance(node);
            ++m_NumElements;
            return node;
        }
    }

    int node = NewNode(&value);
    LinkToParent(node, parent, left);
    InsertRebalance(node);
    ++m_NumElements;
    return node;
}

// src: public SDK - CUtlMap::Insert(const KeyType_t&).
template <>
int MsgStatsMap::Insert(const EDACGameMessages& key) {
    return m_Tree.InsertAllowDuplicates(Node_t(key));
}
