// src: disasm (server.dll:0x9e5a40..0x9e5c77, 567 B, 5 chunks);
//      called by server.dll:0xa29ced (nav mesh area collection/generation), sibling right after 0x9e5850.

#include "source2/tier1/utlvector.h"

class CNavArea;

// src: guess - scoped nav area collector that flushes collected areas to an optional output vector on destruction (server.dll:0x9e5a40)
class CNavAreaCollector {
public:
    ~CNavAreaCollector();

    CUtlVector<CNavArea*> m_vecCollectedAreas;  // +0x00
    CUtlVector<CNavArea*> m_vecPendingAreas;    // +0x18
    CUtlVector<CNavArea*> m_vecAuxAreas;        // +0x30
    CUtlVector<CNavArea*>* m_pOutAreas;         // +0x48
};

// src: guess - flushes collected areas to m_pOutAreas if set, clears list, and destroys member vectors (server.dll:0x9e5a40, 567 B)
CNavAreaCollector::~CNavAreaCollector() {
    if (m_vecCollectedAreas.Count() != 0 && m_pOutAreas != nullptr) {
        for (int i = 0; i < m_vecCollectedAreas.Count(); ++i) {
            CNavArea* pArea = m_vecCollectedAreas[i];
            m_pOutAreas->AddToTail(pArea);
        }
    }
    m_vecCollectedAreas.RemoveAll();
}
