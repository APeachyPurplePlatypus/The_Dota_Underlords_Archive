// src: str "BGCPostSchemaInitStartupChecks(): tool '%s' is invalid."; public TF2 econ_item_schema.cpp. The server copy
//      (0x9bc9b0) is in tus/econ_item_schema_lookup.cpp; IEconTool::IsValid stands two slots later on the client.
#define CLIENT_DLL
#include "source2/econ_item_def_attributes.h"
#include "source2/econ_item_tools.h"

// client.dll:0x915090 (497 B)
bool CEconItemSchema::BGCPostSchemaInitStartupChecks(CUtlVector<CUtlString>* pVecErrors) const {
    bool bResult = true;
    FOR_EACH_MAP_FAST(m_mapItems, i) {
        const CEconItemDefinition* pItemDef = m_mapItems[i];
        const IEconTool* pTool = pItemDef->m_pTool;
        if (pTool && !pTool->IsValid()) {
            bResult = false;
            pVecErrors->AddToTail(CUtlString(CFmtStr("BGCPostSchemaInitStartupChecks(): tool '%s' is invalid.", pItemDef->m_pszDefinitionName)));
        }
    }
    return bResult;
}
