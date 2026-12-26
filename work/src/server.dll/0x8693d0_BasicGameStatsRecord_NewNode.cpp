// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`, "CUtlRBTree overflow with %u elements!\n").
#include "../../include/source2/tier1/utlrbtree.h"
#include <string.h>

// The map without a user-written node copy: shipped copies the 48 byte node as one block (server.dll:0x8695fa..0x869610).
// tier1/utlmap.h has the copy constructor of the public SDK, which copies key and element apart; other recorded functions need it.
template <typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)(K const&, K const&)>
class CUtlMap {
public:
    struct Node_t {
        K key;
        T elem;
    };

    class CKeyLess {
    public:
        CKeyLess(const LessFunc_t& lessFunc) : m_LessFunc(lessFunc) {}
        bool operator()(const Node_t& left, const Node_t& right) const {
            return m_LessFunc(left.key, right.key);
        }
        LessFunc_t m_LessFunc;
    };

    typedef CUtlRBTree<Node_t, I, CKeyLess, CUtlMemory<UtlRBTreeNode_t<Node_t, I>, I> > CTree;
};

// server.dll:0x8693d0 — BasicGameStatsRecord_t (642 B)
struct BasicGameStatsRecord_t {
    uint64_t m_nCount;
    uint64_t m_nSeconds;
    uint32_t m_nFirst;
    uint32_t m_nMax;
    uint32_t m_nMin;
    uint32_t m_nAvg;
    bool m_bFlag1;
    bool m_bFlag2;
    uint32_t m_nLast;
    BasicGameStatsRecord_t()
        : m_nCount(0), m_nSeconds(0), m_nFirst(0), m_bFlag1(true), m_bFlag2(false), m_nLast(0) {
        memset(&m_nMax, 0, 12);
    }
};
static_assert(sizeof(BasicGameStatsRecord_t) == 40, "BasicGameStatsRecord_t size");

template unsigned short CUtlMap<const char*, BasicGameStatsRecord_t, unsigned short, bool (*)(const char* const&, const char* const&)>::CTree::NewNode(const CUtlMap<const char*, BasicGameStatsRecord_t, unsigned short, bool (*)(const char* const&, const char* const&)>::Node_t*);
