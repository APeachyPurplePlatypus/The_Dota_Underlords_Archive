// client.dll:0x127560 (658 B) CUtlRBTree<CUtlMap<item_definition_index_t, CDACPurchaseController::MobilePrice_t, int,
// CDefLess<item_definition_index_t>>::Node_t, ...>::NewNode
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`; __FUNCTION__ text of the instantiation
//      (names item_definition_index_t and CDACPurchaseController::MobilePrice_t).
#include "../../include/source2/tier1/utlstring.h"
#include "../../include/source2/econ_item_tools.h"
// CUtlMap / CDefLess: source2/tier1/utlmap.h, through econ_item_tools.h -> econ_item_schema.h (cl2 2026-11-30; was
// the private include/utlmap_tree.h)

// CDefLess<item_definition_index_t> compares the definition indices (shipped: unsigned compare of the keys).
inline bool operator<(const item_definition_index_t& lhs, const item_definition_index_t& rhs)
{
    return lhs.m_nValue < rhs.m_nValue;
}

class CDACPurchaseController {
public:
    // src: node copy at client.dll:0x127560: two CUtlString members at +0x18 / +0x20 of the node.
    // guess: member names. CDACPurchaseController's vfunc 0x106f90 fills them from its 3rd / 4th string arguments.
    struct MobilePrice_t {
        CUtlString m_strPrice;
        CUtlString m_strBasePrice;
    };
};

typedef CUtlMap<item_definition_index_t, CDACPurchaseController::MobilePrice_t, int, CDefLess<item_definition_index_t> > MobilePriceMap_t;
template int MobilePriceMap_t::CTree::NewNode(MobilePriceMap_t::Node_t const*);
