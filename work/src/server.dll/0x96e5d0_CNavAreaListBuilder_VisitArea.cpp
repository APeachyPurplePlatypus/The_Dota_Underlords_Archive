// src: disasm (server.dll:0x96e5d0..0x96e705, 309 B, 6 CHAININFO chunks);
//      called by nav area collection routines (0x98db00, 0x9e2ba4, 0x9e2bc8, 0xa14b08).
// src: guess - CNavAreaListBuilder::VisitArea (collects CNavArea* skipping areas with bit 10 of m_nAreaState84 set).

#include "source2/navlib_volumes.h"
#include "source2/tier1/utlvector.h"

class CNavAreaListBuilder {
public:
    bool VisitArea(CNavArea* pArea);

    bool m_bSkipDuplicates;        // +0x00
    CUtlVector<CNavArea*> m_Areas; // +0x08
};

// server.dll:0x96e5d0 (309 B)
bool CNavAreaListBuilder::VisitArea(CNavArea* pArea) {
    if (static_cast<bool>((pArea->m_nAreaState84 >> 10) & 1u)) {
        return true;
    }
    if (m_bSkipDuplicates && m_Areas.HasElement(pArea)) {
        return true;
    }
    m_Areas.AddToTail(pArea);
    return true;
}
