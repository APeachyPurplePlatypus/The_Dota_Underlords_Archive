// src: disasm (server.dll:0xa2e630..0xa2e766, 310 B, 7 CHAININFO chunks);
//      called by nav area collection search (server.dll:0xa520c4).
// src: guess - CNavAreaCollector::VisitArea (collects areas not present in optional exclude list).

#include "source2/tier1/utlvector.h"

class CNavArea;

class CNavAreaCollector {
public:
    int VisitArea(CNavArea* pArea);

    CUtlVector<CNavArea*> m_Areas;        // +0x00
    CUtlVector<CNavArea*>* m_pExclude;    // +0x18
};

// server.dll:0xa2e630 (310 B)
int CNavAreaCollector::VisitArea(CNavArea* pArea) {
    if (!m_pExclude || m_pExclude->Find(pArea) != -1) {
        return 2;
    }
    m_Areas.AddToTail(pArea);
    return 1;
}
