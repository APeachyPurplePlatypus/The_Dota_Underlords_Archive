// src: str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h" and shipped NewNode __FUNCTION__ strings:
//      server.dll:0x76cc80 / client.dll:0x71f430 (383 B) CUtlMap<int, Entity2Networkable_t, unsigned short>::CTree::InsertAllowDuplicates (NewNode 0x772a60 / 0x72acf0)
//      server.dll:0xa434b0 (349 B) CUtlRBTree<CNavObstacleOverlap::Overlap_t, unsigned int>::InsertAllowDuplicates (NewNode 0xa4e7d0)
//      server.dll:0xa43610 (349 B) CUtlRBTree<CNavObstacleSplit2Mgr::CutPoly_t, unsigned int>::InsertAllowDuplicates (NewNode 0xa4ee60)
//      server.dll:0xa43770 (349 B) CUtlRBTree<CNavObstacleSplit2Mgr::CutArea_t, unsigned int>::InsertAllowDuplicates (NewNode 0xa4f0b0)
#include <stdint.h>

#include "source2/entity2_network_classes.h"
#include "source2/server_nav_obstacle_overlap.h"
#include "source2/tier1/utlmap.h"

class CNavObstacleSplit2Mgr {
public:
    struct CutPoly_t {
        void* m_pPoly;
        uint32_t m_nPolyId;
        uint32_t m_nFlags;
    };

    struct CutArea_t {
        void* m_pArea;
        uint32_t m_nAreaId;
        uint32_t m_nFlags;
    };
};
static_assert(sizeof(CNavObstacleSplit2Mgr::CutPoly_t) == 16, "CutPoly_t size");
static_assert(sizeof(CNavObstacleSplit2Mgr::CutArea_t) == 16, "CutArea_t size");

using IntKeyLess_t = bool (*)(const int&, const int&);
using Entity2NetworkableMap_t = CUtlMap<int, Entity2Networkable_t, unsigned short, IntKeyLess_t>;
using Entity2NetworkableTree_t = Entity2NetworkableMap_t::CTree;

using NavOverlapTree_t =
    CUtlRBTree<CNavObstacleOverlap::Overlap_t, unsigned int,
               bool (*)(const CNavObstacleOverlap::Overlap_t&, const CNavObstacleOverlap::Overlap_t&)>;
using NavCutPolyTree_t =
    CUtlRBTree<CNavObstacleSplit2Mgr::CutPoly_t, unsigned int,
               bool (*)(const CNavObstacleSplit2Mgr::CutPoly_t&, const CNavObstacleSplit2Mgr::CutPoly_t&)>;
using NavCutAreaTree_t =
    CUtlRBTree<CNavObstacleSplit2Mgr::CutArea_t, unsigned int,
               bool (*)(const CNavObstacleSplit2Mgr::CutArea_t&, const CNavObstacleSplit2Mgr::CutArea_t&)>;

extern template unsigned short Entity2NetworkableTree_t::NewNode(const Entity2NetworkableMap_t::Node_t* pCopyFrom);
extern template void Entity2NetworkableTree_t::InsertRebalance(unsigned short elem);

extern template unsigned int NavOverlapTree_t::NewNode(const CNavObstacleOverlap::Overlap_t* pCopyFrom);
extern template void NavOverlapTree_t::InsertRebalance(unsigned int elem);

extern template unsigned int NavCutPolyTree_t::NewNode(const CNavObstacleSplit2Mgr::CutPoly_t* pCopyFrom);
extern template void NavCutPolyTree_t::InsertRebalance(unsigned int elem);

extern template unsigned int NavCutAreaTree_t::NewNode(const CNavObstacleSplit2Mgr::CutArea_t* pCopyFrom);
extern template void NavCutAreaTree_t::InsertRebalance(unsigned int elem);

template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::InsertAllowDuplicates(const T& value) {
    I parent = InvalidIndex();
    bool left = false;

    auto findPosition = [&]() -> bool {
        I current = Root();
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

    auto insertAt = [&](I p, bool isLeft) -> I {
        I node = NewNode(&value);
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

template unsigned short Entity2NetworkableTree_t::InsertAllowDuplicates(const Entity2NetworkableMap_t::Node_t& value);
template unsigned int NavOverlapTree_t::InsertAllowDuplicates(const CNavObstacleOverlap::Overlap_t& value);
template unsigned int NavCutPolyTree_t::InsertAllowDuplicates(const CNavObstacleSplit2Mgr::CutPoly_t& value);
template unsigned int NavCutAreaTree_t::InsertAllowDuplicates(const CNavObstacleSplit2Mgr::CutArea_t& value);
