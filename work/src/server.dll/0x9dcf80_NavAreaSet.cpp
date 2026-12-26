// src: public Source SDK 2013 game/server/nav_edit.cpp (CNavMesh::AddToSelectedSet, class SelectCollector);
//      RTTI .?AV?$_Func_impl_no_alloc@V?$reference_wrapper@VSelectCollector@@@std@@... (its call operator jumps to 0x9dfda0)
#include "source2/nav_breadth_first_search.h"

// server.dll:0x9dcf80 (269 B)
void NavAreaSet::Add(CNavArea* pArea) { // public Source SDK CNavMesh::AddToSelectedSet
    if (!pArea)
        return;

    // make sure area is not already in list
    if (m_areas.Find(pArea) != m_areas.InvalidIndex())
        return;

    m_areas.AddToTail(pArea);
}

// server.dll:0x9dfda0 (356 B)
NavSearchAreaResult_t SelectCollector::operator()(CNavArea& area, NavSearchAreaInfo_t* pInfo) {
    // already selected areas terminate flood select
    if (m_pSelectedSet->IsInSet(&area))
        return NAV_SEARCH_AREA_SKIP;

    m_pSelectedSet->Add(&area);
    ++m_count;

    return NAV_SEARCH_AREA_CONTINUE;
}
