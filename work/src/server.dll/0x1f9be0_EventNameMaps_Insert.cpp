// src: str "CUtlRBTree<struct CUtlMap<char const *,struct EventChallengeDef_t const *,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,..." (tier1/utlrbtree.h)
//      server.dll:0x1f9be0 (354 B) EventChallengeDef_t const* map InsertAllowDuplicates
//      server.dll:0x1f9d50 (354 B) EventChallengeList_t* map InsertAllowDuplicates
//      server.dll:0x1fa0f0 (354 B) EventNoDupeList_t* map InsertAllowDuplicates
//      server.dll:0x1fa850 (354 B) EventClaimRewards_t* map InsertAllowDuplicates
#include "source2/dac_event_challenges.h"
#include "source2/tier1/utlmap.h"

using EventNameLess_t = bool (*)(const char* const&, const char* const&);

using EventChallengeDefMap_t = CUtlMap<const char*, const EventChallengeDef_t*, int, EventNameLess_t>;
using EventChallengeDefTree_t = EventChallengeDefMap_t::CTree;

using EventChallengeListMap_t = CUtlMap<const char*, EventChallengeList_t*, int, EventNameLess_t>;
using EventChallengeListTree_t = EventChallengeListMap_t::CTree;

using EventNoDupeListMap_t = CUtlMap<const char*, EventNoDupeList_t*, int, EventNameLess_t>;
using EventNoDupeListTree_t = EventNoDupeListMap_t::CTree;

using EventClaimRewardsMap_t = CUtlMap<const char*, EventClaimRewards_t*, int, EventNameLess_t>;
using EventClaimRewardsTree_t = EventClaimRewardsMap_t::CTree;

extern template int EventChallengeDefTree_t::NewNode(const EventChallengeDefMap_t::Node_t* pCopyFrom);
extern template void EventChallengeDefTree_t::InsertRebalance(int elem);

extern template int EventChallengeListTree_t::NewNode(const EventChallengeListMap_t::Node_t* pCopyFrom);
extern template void EventChallengeListTree_t::InsertRebalance(int elem);

extern template int EventNoDupeListTree_t::NewNode(const EventNoDupeListMap_t::Node_t* pCopyFrom);
extern template void EventNoDupeListTree_t::InsertRebalance(int elem);

extern template int EventClaimRewardsTree_t::NewNode(const EventClaimRewardsMap_t::Node_t* pCopyFrom);
extern template void EventClaimRewardsTree_t::InsertRebalance(int elem);

template <>
int EventChallengeDefTree_t::InsertAllowDuplicates(const EventChallengeDefMap_t::Node_t& value) {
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

template <>
int EventChallengeListTree_t::InsertAllowDuplicates(const EventChallengeListMap_t::Node_t& value) {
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

template <>
int EventNoDupeListTree_t::InsertAllowDuplicates(const EventNoDupeListMap_t::Node_t& value) {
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

template <>
int EventClaimRewardsTree_t::InsertAllowDuplicates(const EventClaimRewardsMap_t::Node_t& value) {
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
