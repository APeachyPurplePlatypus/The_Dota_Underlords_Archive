// src: disasm server.dll:0x9dfda0..0x9dff04 (356 B, 5 chunks); sibling of 0x9df320 (CNavItemCollector::Visit).
// guess: CNavUniqueAreaCollector::Visit (skips duplicate area with return 2, else appends unique non-null area, increments count, returns 1).
#include <stdint.h>

#include "source2/tier1/utlvector.h"

class CNavArea;

struct CNavUniqueAreaCollector {
    int m_nVisitedCount;             // +0x00
    CUtlVector<CNavArea*>* m_pAreas; // +0x08

    int Visit(CNavArea* pArea);
};
static_assert(sizeof(CNavUniqueAreaCollector) == 0x10, "CNavUniqueAreaCollector size");

// server.dll:0x9dfda0 (356 B, 5 chunks)
int CNavUniqueAreaCollector::Visit(CNavArea* pArea) {
    if (m_pAreas->Find(pArea) != m_pAreas->InvalidIndex()) {
        return 2;
    }
    if (pArea && m_pAreas->Find(pArea) == m_pAreas->InvalidIndex()) {
        m_pAreas->AddToTail(pArea);
    }
    ++m_nVisitedCount;
    return 1;
}
