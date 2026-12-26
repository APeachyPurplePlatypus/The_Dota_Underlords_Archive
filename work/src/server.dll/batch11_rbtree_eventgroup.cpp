// src: str "CUtlRBTree<struct CUtlMap<char const *,struct EventGroup,int,bool (__cdecl*)(char const * const &,char const * const &)>::Node_t,int,...>::NewNode"
//      str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h" (line 0x322, CUtlRBTree overflow)
// Targets: server.dll:0xb095f0 (613 B, 3-chunk chained)
#include <stdint.h>
#include "source2/tier1/utlrbtree.h"

struct EventGroupEntry {
    const char* m_pszName;
    void* m_pData;
};
extern bool EventGroupLess(const EventGroupEntry& a, const EventGroupEntry& b); // src: server.dll:0xb09080

// src: server.dll:0xb09811..0xb09832 (0x28 B CUtlRBTree<EventGroupEntry, unsigned short> wrapper)
struct EventGroup {
    EventGroup() : m_Tree(&EventGroupLess) {}
    EventGroup(const EventGroup& other); // src: server.dll:0xb08d20

    CUtlRBTree<EventGroupEntry, unsigned short> m_Tree;
};
static_assert(sizeof(EventGroup) == 0x28, "EventGroup size");

template <typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)(const K&, const K&)>
class CUtlMap {
public:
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
};

typedef CUtlMap<const char*, EventGroup, int, bool (*)(const char* const&, const char* const&)> EventGroupMap_t;
template int CUtlRBTree<EventGroupMap_t::Node_t, int, EventGroupMap_t::CKeyLess, CUtlMemory<UtlRBTreeNode_t<EventGroupMap_t::Node_t, int>, int> >::NewNode(const EventGroupMap_t::Node_t*);
