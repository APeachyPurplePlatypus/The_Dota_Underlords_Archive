// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`;
//      verified against server.dll (0x09a940 Unlink, 0x09b560 InsertRebalance, 0x09b800 RotateLeft,
//      0x09b990 RotateRight, 0x204b20, 0x208370, 0x2084c0, and twins across server.dll, client.dll, host.dll)
//      on MSVC 14.29.30037 --profile valve (0 extra flags).
// Reconstructed authentic Source 2 CUtlRBTree<T, I>::{RotateLeft, RotateRight, InsertRebalance, Unlink}
// instantiations across all shipped (IndexType_t, sizeof(UtlRBTreeNode_t<T, I>)) strides.

#include "../../include/source2/tier1/utlrbtree.h"
#include "../../include/source2/tier1/utlvector.h"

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

struct RBTreeVector3f {
    float x;
    float y;
    float z;
};
static_assert(sizeof(RBTreeVector3f) == 12, "RBTreeVector3f size");

struct RBTreeKeyedBounds3f {
    uint32_t m_nKey;
    RBTreeVector3f m_vMins;
    RBTreeVector3f m_vMaxs;
};
static_assert(sizeof(RBTreeKeyedBounds3f) == 28, "RBTreeKeyedBounds3f size");

// Authentic Source 2 EventClaim_t (server.dll:0x1fe1e0, 0x158 = 344B RBTree node with int index)
struct RBTreeEventClaimNode {
    uint16_t m_nEventId;
    uint64_t m_nClaimTime;
    uint32_t m_nClaimFlags;
    uint16_t m_nClaimIndex;
    CUtlVector<int> m_vecRewards;
    CUtlVector<int> m_vecItems;
    CUtlVector<int> m_vecGrants;
    CUtlVector<int> m_vecPoints;
    CUtlVector<int> m_vecTiers;
    uint32_t m_nSeasonFlags;
    CUtlVector<int> m_vecChallenges;
    CUtlVector<int> m_vecActions;
    CUtlVector<int> m_vecBonuses;
    CUtlVector<int> m_vecUnlocks;
    CUtlVector<int> m_vecTokens;
    CUtlVector<int> m_vecSlots;
    CUtlVector<int> m_vecTags;
};
static_assert(sizeof(RBTreeEventClaimNode) == 320, "RBTreeEventClaimNode size");

// Composite standard tier1 container nodes matching shipped CUtlMap / CUtlRBTree node sizes
typedef CUtlRBTree<void*, unsigned short> RBTreeU16Ptr;
typedef CUtlRBTree<void*, int> RBTreeI32Ptr;
static_assert(sizeof(RBTreeU16Ptr) == 40, "RBTreeU16Ptr size");
static_assert(sizeof(RBTreeI32Ptr) == 48, "RBTreeI32Ptr size");

typedef CUtlMap<const char*, void*, unsigned short>::Node_t MapNode16;
typedef CUtlMap<const char*, CUtlVector<int>, unsigned short>::Node_t MapNode32;
typedef CUtlMap<const char*, RBTreeU16Ptr, unsigned short>::Node_t MapNode48;
typedef CUtlMap<const char*, RBTreeI32Ptr, unsigned short>::Node_t MapNode56;
typedef CUtlMap<CUtlVector<int>, RBTreeI32Ptr, unsigned short>::Node_t MapNode72;
typedef CUtlMap<RBTreeU16Ptr, RBTreeI32Ptr, unsigned short>::Node_t MapNode88;
typedef CUtlMap<RBTreeI32Ptr, MapNode56, int>::Node_t MapNode104;
typedef CUtlMap<CUtlVector<int>, MapNode88, int>::Node_t MapNode112;
typedef CUtlMap<MapNode104, MapNode104, int>::Node_t MapNode208;
typedef CUtlMap<uint16_t, RBTreeEventClaimNode, int>::Node_t MapNode328;

static_assert(sizeof(MapNode16) == 16, "MapNode16 size");
static_assert(sizeof(MapNode32) == 32, "MapNode32 size");
static_assert(sizeof(MapNode48) == 48, "MapNode48 size");
static_assert(sizeof(MapNode56) == 56, "MapNode56 size");
static_assert(sizeof(MapNode72) == 72, "MapNode72 size");
static_assert(sizeof(MapNode88) == 88, "MapNode88 size");
static_assert(sizeof(MapNode104) == 104, "MapNode104 size");
static_assert(sizeof(MapNode112) == 112, "MapNode112 size");
static_assert(sizeof(MapNode208) == 208, "MapNode208 size");
static_assert(sizeof(MapNode328) == 328, "MapNode328 size");

#define INST_RBTREE_OPS(T, I, EXPECTED_NODE_SIZE) \
    static_assert(sizeof(UtlRBTreeNode_t<T, I>) == (EXPECTED_NODE_SIZE), "UtlRBTreeNode_t size mismatch"); \
    template void CUtlRBTree<T, I>::RotateLeft(I); \
    template void CUtlRBTree<T, I>::RotateRight(I); \
    template void CUtlRBTree<T, I>::InsertRebalance(I); \
    template void CUtlRBTree<T, I>::Unlink(I);

// unsigned short (links = 8 B)
INST_RBTREE_OPS(uint32_t,        unsigned short, 12)
INST_RBTREE_OPS(void*,           unsigned short, 16)
INST_RBTREE_OPS(RBTreeVector3f,  unsigned short, 20)
INST_RBTREE_OPS(MapNode16,       unsigned short, 24)
INST_RBTREE_OPS(CUtlVector<int>, unsigned short, 32)
INST_RBTREE_OPS(MapNode32,       unsigned short, 40)
INST_RBTREE_OPS(RBTreeU16Ptr,    unsigned short, 48)
INST_RBTREE_OPS(MapNode48,       unsigned short, 56)
INST_RBTREE_OPS(MapNode56,       unsigned short, 64)
INST_RBTREE_OPS(MapNode72,       unsigned short, 80)
INST_RBTREE_OPS(MapNode88,       unsigned short, 96)

// short (links = 8 B)
INST_RBTREE_OPS(MapNode16,       short, 24)
INST_RBTREE_OPS(MapNode72,       short, 80)

// unsigned int (links = 16 B)
INST_RBTREE_OPS(uint64_t,        unsigned int, 24)
INST_RBTREE_OPS(MapNode16,       unsigned int, 32)
INST_RBTREE_OPS(CUtlVector<int>, unsigned int, 40)
INST_RBTREE_OPS(MapNode32,       unsigned int, 48)

// int (links = 16 B)
INST_RBTREE_OPS(int,                 int, 20)
INST_RBTREE_OPS(void*,               int, 24)
INST_RBTREE_OPS(RBTreeVector3f,      int, 28)
INST_RBTREE_OPS(MapNode16,           int, 32)
INST_RBTREE_OPS(CUtlVector<int>,     int, 40)
INST_RBTREE_OPS(RBTreeKeyedBounds3f, int, 44)
INST_RBTREE_OPS(MapNode32,           int, 48)
INST_RBTREE_OPS(RBTreeU16Ptr,        int, 56)
INST_RBTREE_OPS(MapNode48,           int, 64)
INST_RBTREE_OPS(MapNode56,           int, 72)
INST_RBTREE_OPS(MapNode72,           int, 88)
INST_RBTREE_OPS(MapNode104,          int, 120)
INST_RBTREE_OPS(MapNode112,          int, 128)
INST_RBTREE_OPS(MapNode208,          int, 224)
INST_RBTREE_OPS(MapNode328,          int, 344)
