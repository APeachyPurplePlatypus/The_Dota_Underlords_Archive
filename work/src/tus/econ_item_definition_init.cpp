// src: public Source SDK 2013 / TF2 econ_item_schema.cpp (CEconItemDefinition::BInitItemMappings);
//      str "Item %s: Armory remap definition \"%s\" was not found"
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_item_def.h"
#include "source2/econ_item_schema.h"
#include "source2/econ_item_tools.h"

// server.dll:0x9ac5c0 / client.dll:0x904cc0 (636 B)
bool CEconItemDefinition::BInitItemMappings(CEconItemSchema& schema, CUtlVector<CUtlString>* pVecErrors) {
    // Armory remapping
    if (m_pszArmoryRemap.m_pString) {
        const CEconItemDefinition* pDef = schema.GetItemDefinitionByName(m_pszArmoryRemap.String());
        if (pDef) {
            m_unArmoryRemap = pDef->GetDefinitionIndex().m_nValue;
        }
        SCHEMA_INIT_CHECK(pDef != nullptr, "Item %s: Armory remap definition \"%s\" was not found", m_pszItemBaseName.String(), m_pszArmoryRemap.String());
    }

    // Store remapping
    if (m_pszStoreRemap.m_pString) {
        const CEconItemDefinition* pDef = schema.GetItemDefinitionByName(m_pszStoreRemap.String());
        if (pDef) {
            m_unStoreRemap = pDef->GetDefinitionIndex().m_nValue;
        }
        SCHEMA_INIT_CHECK(pDef != nullptr, "Item %s: Store remap definition \"%s\" was not found", m_pszItemBaseName.String(), m_pszStoreRemap.String());
    }

    SCHEMA_INIT_SUCCESS();
}
