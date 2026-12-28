// src: public Source SDK 2013 tier1/utlsortvector.h CUtlSortVector<CEconItemView*, CInventoryListLess>::CompareHelper;
//      called via V_qsort_s from CPlayerInventory::SOCacheSubscribed (server.dll:0x99b6a0, 0x99bc31);
//      server.dll:0x9d1ac0 (148 B), client.dll:0x928ac0 (148 B).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_item_view_styles.h"
#include "source2/dac_inventory.h"
#include "source2/server_econ_item_view.h"

static inline bool operator<(const CEconAttrItemID& lhs, const CEconAttrItemID& rhs) {
    return lhs.m_ulID < rhs.m_ulID;
}

inline bool CInventoryListLess::Less(CEconItemView* const& src1, CEconItemView* const& src2, void* pCtx) {
    (void)pCtx;
    const CEconItemView* p1 = src1;
    const CEconItemView* p2 = src2;
    return p1->GetItemID() < p2->GetItemID();
}

// server.dll:0x9d1ac0 / client.dll:0x928ac0 (148 B, exact-refs)
template int CUtlSortVector<CEconItemView*, CInventoryListLess>::CompareHelper(
    void* pContext, CEconItemView* const* lhs, CEconItemView* const* rhs);
