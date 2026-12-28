// src: CEconItemSchema::BInitArmory (guess: name; str "armory_item_types",
//      "armory_item_classes", "armory_attributes", "armory_items");
//      server.dll:0x9bb420 (1,517 B), client.dll:0x913b00 (1,517 B).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/econ_item_schema.h"
#include "source2/econ_item_tools.h"
#include "source2/tier1/keyvalues.h"

// server.dll:0x9bb420 / client.dll:0x913b00 (1,517 B)
bool CEconItemSchema::BInitArmory(KeyValues* pKVArmory, CUtlVector<CUtlString>* pVecErrors) {
    m_mapArmoryItems.RemoveAll();
    m_mapArmoryAttributes.RemoveAll();

    if (pKVArmory) {
        static CKeyValuesSymbol s_symArmoryItemTypes("armory_item_types");
        if (KeyValues* pKVTypes = pKVArmory->FindKey(s_symArmoryItemTypes)) {
            FOR_EACH_SUBKEY(pKVTypes, pKVEntry) {
                const char* pszKey = pKVEntry->GetName();
                CEconSchemaSymbol sVal(g_pEconSymbolTable->AddString(pKVEntry->GetString()));
                m_mapArmoryItemTypes.InsertWithDupes(pszKey, sVal);
            }
        }

        static CKeyValuesSymbol s_symArmoryItemClasses("armory_item_classes");
        if (KeyValues* pKVClasses = pKVArmory->FindKey(s_symArmoryItemClasses)) {
            FOR_EACH_SUBKEY(pKVClasses, pKVEntry) {
                const char* pszKey = pKVEntry->GetName();
                CEconSchemaSymbol sVal(g_pEconSymbolTable->AddString(pKVEntry->GetString()));
                m_mapArmoryItemClasses.InsertWithDupes(pszKey, sVal);
            }
        }

        static CKeyValuesSymbol s_symArmoryAttributes("armory_attributes");
        if (KeyValues* pKVAttrs = pKVArmory->FindKey(s_symArmoryAttributes)) {
            FOR_EACH_SUBKEY(pKVAttrs, pKVEntry) {
                const char* pszKey = pKVEntry->GetName();
                CEconSchemaSymbol sVal(g_pEconSymbolTable->AddString(pKVEntry->GetString()));
                m_mapArmoryAttributes.InsertWithDupes(pszKey, sVal);
            }
        }

        static CKeyValuesSymbol s_symArmoryItems("armory_items");
        if (KeyValues* pKVItems = pKVArmory->FindKey(s_symArmoryItems)) {
            FOR_EACH_SUBKEY(pKVItems, pKVEntry) {
                const char* pszKey = pKVEntry->GetName();
                CEconSchemaSymbol sVal(g_pEconSymbolTable->AddString(pKVEntry->GetString()));
                m_mapArmoryItems.InsertWithDupes(pszKey, sVal);
            }
        }
    }

    SCHEMA_INIT_SUCCESS();
}
