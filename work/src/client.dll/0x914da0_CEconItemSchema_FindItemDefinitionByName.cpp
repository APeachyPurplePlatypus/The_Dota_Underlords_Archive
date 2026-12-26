// src: public Source SDK 2013 econ_item_schema.cpp; twin of server.dll:0x9bc6c0
#define CLIENT_DLL
#include "../../include/source2/econ_item_def_attributes.h"
#include "../../include/source2/econ_item_tools.h"

// client.dll:0x914da0 (305 B)
CEconItemDefinition* CEconItemSchema::FindItemDefinitionByName(const CUtlSymbolLarge& sName) const {
    if (m_bSchemaInitialized) {
        return nullptr;
    }
    int iIndex = m_mapItemsByName.Find(sName);
    if (iIndex != m_mapItemsByName.InvalidIndex()) {
        return m_mapItemsByName[iIndex];
    }
    return nullptr;
}
