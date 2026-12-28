// src: public Source SDK 2013 static_attrib_t::BInitFromKV (CEconItemAttrEntry::BInitFromKV);
//      str "Context '%s': Attribute \"%s\" in \"attributes\" did not match any attribute definitions",
//      "Context '%s': Attribute \"%s\" could not parse value \"%s\"!";
//      server.dll:0x9ac2c0 (757 B), client.dll:0x9049c0 (757 B).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_item_def_attributes.h"
#include "source2/econ_item_tools.h"
#include "source2/tier1/keyvalues.h"

// server.dll:0x9ac2c0 / client.dll:0x9049c0 (757 B)
bool CEconItemAttrEntry::BInitFromKV(const char* pszContext, KeyValues* pKVKey, CUtlVector<CUtlString>* pVecErrors) {
    const CEconItemAttributeDefinition* pAttrDef =
        static_cast<const CEconItemSchema*>(GetItemSchema())->GetAttributeDefinitionByName(pKVKey->GetName());
    SCHEMA_INIT_CHECK(
        pAttrDef != nullptr,
        "Context '%s': Attribute \"%s\" in \"attributes\" did not match any attribute definitions",
        pszContext, pKVKey->GetName());

    m_unDefIndex = pAttrDef->GetDefinitionIndex();
    const ISchemaAttributeType* pAttrType = pAttrDef->m_pAttrType;
    pAttrType->InitializeNewEconAttributeValue(&m_Value);

    static CKeyValuesSymbol s_symValue("value");
    KeyValues* pKVValue = pKVKey->FindKey(s_symValue);
    char szBuf[256];
    const char* pszValue = pKVValue ? pKVValue->Internal_GetString(nullptr, szBuf, sizeof(szBuf)) : nullptr;

    SCHEMA_INIT_CHECK(
        pAttrType->BConvertStringToEconAttributeValue(pAttrDef, pszValue, &m_Value, true),
        "Context '%s': Attribute \"%s\" could not parse value \"%s\"!",
        pszContext, pKVKey->GetName(), pszValue ? pszValue : "(null)");

    SCHEMA_INIT_SUCCESS();
}
