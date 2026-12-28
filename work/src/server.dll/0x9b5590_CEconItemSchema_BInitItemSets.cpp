// src: public Source SDK 2013 / TF2 econ_item_schema.cpp (CEconItemSchema::BInitItemSets);
//      str "All itemsets must have names.", "Duplicate itemset name (%s) found!";
//      server.dll:0x9b5590 (1,138 B), client.dll:0x90ddb0 (1,138 B).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/econ_item_schema.h"
#include "source2/econ_item_set_definition.h"
#include "source2/econ_item_tools.h"
#include "source2/tier1/keyvalues.h"
#include "source2/tier1/utlrbtree_insert.h"

// server.dll:0x9b5590 / client.dll:0x90ddb0 (1,138 B)
bool CEconItemSchema::BInitItemSets(KeyValues* pKVItemSets, CUtlVector<CUtlString>* pVecErrors) {
    m_mapItemSets.PurgeAndDeleteElements();
    m_mapTestItemSets.RemoveAll();

    if (pKVItemSets) {
        FOR_EACH_SUBKEY(pKVItemSets, pKVItemSet) {
            const char* pszName = pKVItemSet->GetName();
            SCHEMA_INIT_CHECK(pszName != nullptr, "All itemsets must have names.");
            SCHEMA_INIT_CHECK(
                m_mapItemSets.Find(CEconSchemaSymbol(g_pEconSymbolTable->AddString(pszName))) == m_mapItemSets.InvalidIndex(),
                "Duplicate itemset name (%s) found!", pszName);

            CEconItemSetDefinition* pItemSet = new CEconItemSetDefinition();
            int idx = m_mapItemSets.InsertWithDupes(CEconSchemaSymbol(g_pEconSymbolTable->AddString(pszName)), pItemSet);
            if (!m_mapItemSets[idx]->BInitFromKV(pKVItemSet, *this, pVecErrors) && !pVecErrors) {
                return false;
            }
        }
    }
    SCHEMA_INIT_SUCCESS();
}
