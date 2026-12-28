// src: public Source SDK 2013 / TF2 econ_item_schema.cpp (CEconItemSchema::BInitPrefabs);
//      str "Duplicate prefab name (%s)";
//      server.dll:0x9b1ef0 (884 B), client.dll:0x90a740 (884 B).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_item_schema.h"
#include "source2/econ_item_tools.h"
#include "source2/tier1/keyvalues.h"
#include "source2/tier1/utlrbtree_insert.h"

// server.dll:0x9b1ef0 / client.dll:0x90a740 (884 B)
bool CEconItemSchema::BInitPrefabs(KeyValues* pKVPrefabs, CUtlVector<CUtlString>* pVecErrors) {
    FOR_EACH_SUBKEY(pKVPrefabs, pKVPrefab) {
        const char* pszName = pKVPrefab->GetName();
        int idx = m_mapPrefabs.Find(CEconSchemaSymbol(g_pEconSymbolTable->AddString(pszName)));
        SCHEMA_INIT_CHECK(!m_mapPrefabs.IsValidIndex(idx), "Duplicate prefab name (%s)", pszName);

        KeyValues* pCopy = pKVPrefab->MakeCopy();
        m_mapPrefabs.InsertWithDupes(CEconSchemaSymbol(g_pEconSymbolTable->AddString(pszName)), pCopy);
    }
    SCHEMA_INIT_SUCCESS();
}
