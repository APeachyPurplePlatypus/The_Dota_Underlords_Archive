// src: disasm (server.dll:0x9dcf80..0x9dd08d, 269 B, 7 CHAININFO chunks);
//      called by nav area collection routines (0x9dfd53, 0x9e03a3, 0x9e043a, 0x9e0552).
// src: guess - CNavAreaSet::AddUnique (unique non-null CNavArea* insertion into CUtlVector).

#include "source2/tier1/utlvector.h"

class CNavArea;

class CNavAreaSet {
public:
    void AddUnique(CNavArea* pArea);

    CUtlVector<CNavArea*> m_Areas;
};

// server.dll:0x9dcf80 (269 B)
void CNavAreaSet::AddUnique(CNavArea* pArea) {
    if (!pArea) {
        return;
    }
    if (m_Areas.Find(pArea) == -1) {
        m_Areas.AddToTail(pArea);
    }
}
