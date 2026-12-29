// src: RTTI (.?AVCEconItemSchema@@, .?AVCDACItemSchema@@ slot 74);
//      str "Unable to find item definition '%s' for bundle '%s'." (callee 0x9acba0),
//      "Bundle has circular reference: " (callee 0x9b4410);
//      server.dll:0x9b4780 (627 B), client.dll:0x90cfa0 (627 B).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/econ_item_schema.h"
#include "source2/econ_item_def.h"

// src: guess - server.dll:0x9b4410, client.dll:0x90cc30 ("Bundle has circular reference: ")
bool BCheckBundleCircularReferences(
    CEconItemDefinition* pItemDef,
    CUtlVector<CEconItemDefinition*>& vecVisited,
    CUtlVector<CUtlString>* pVecErrors);

// server.dll:0x9b4780 / client.dll:0x90cfa0 (627 B)
bool CEconItemSchema::BInitBundles(CUtlVector<CUtlString>* pVecErrors) {
    bool bSuccess = true;
    FOR_EACH_MAP_FAST(m_mapItems, i) {
        CEconItemDefinition* pItemDef = m_mapItems[i];
        if (pItemDef) {
            if (!pItemDef->BInitBundle(*this, pVecErrors)) {
                bSuccess = false;
            }
            if (pItemDef->IsBundle()) {
                m_vecItemDefinitions.AddToTail(pItemDef);
            }
        }
    }

    for (int i = 0; i < m_vecItemDefinitions.Count(); ++i) {
        CUtlVector<CEconItemDefinition*> vecVisited;
        if (!BCheckBundleCircularReferences(m_vecItemDefinitions[i], vecVisited, pVecErrors)) {
            bSuccess = false;
        }
    }

    return bSuccess;
}
