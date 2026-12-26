// src: str "CUtlRBTree<struct CUtlMap<char const *,struct EventChallengeSlot_t const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,..." (tier1/utlrbtree.h)
//      server.dll:0x1f9f80 (354 B) CUtlRBTree<CUtlMap<const char*, const EventChallengeSlot_t*, int, bool(*)(const char* const&, const char* const&)>::Node_t, int, ...>::Insert
#include "source2/dac_event_challenges.h"
#include "source2/tier1/utlmap.h"

using EventChallengeSlotMap_t = CUtlMap<const char*, const EventChallengeSlot_t*, int, bool (*)(const char* const&, const char* const&)>;
using EventChallengeSlotTree_t = EventChallengeSlotMap_t::CTree;

extern template int EventChallengeSlotTree_t::NewNode(const EventChallengeSlotMap_t::Node_t* pCopyFrom);
extern template void EventChallengeSlotTree_t::InsertRebalance(int elem);

template <>
int EventChallengeSlotTree_t::InsertAllowDuplicates(const EventChallengeSlotMap_t::Node_t& value) {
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
