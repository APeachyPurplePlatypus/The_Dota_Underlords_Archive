// src: RTTI .?AVCEconItemSchema@@; str "No default item definition set up for item schema (m_pDefaultItemDefinition == NULL).\n"
//      (client.dll 0xeb4090 / server.dll 0xf9f2b0); public SDK 2013 econ_item_schema.cpp CEconItemSchema::GetItemDefinition.
// client.dll:0x914ca0 (254 B), server.dll:0x9bc5c0 (254 B).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE

#include "source2/econ_item_schema.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

template <>
CUtlHashMapLarge<item_definition_index_t, CEconItemDefinition*>::IndexType_t
CUtlHashMapLarge<item_definition_index_t, CEconItemDefinition*>::Find(const item_definition_index_t& key) const;

const CEconItemDefinition* CEconItemSchema::GetItemDefinition(uint32_t nDefIndex, bool bNoDefault) const
{
    if (!m_pDefaultItemDefinition) {
        static int s_nWarnCount = 0;
        if (s_nWarnCount < 1) {
            ++s_nWarnCount;
            Warning("No default item definition set up for item schema (m_pDefaultItemDefinition == NULL).\n");
        }
    }

    int iIndex = m_mapItems.Find(reinterpret_cast<const item_definition_index_t&>(nDefIndex));
    if (m_mapItems.IsValidIndex(iIndex)) {
        return m_mapItems.Element(iIndex);
    }

    if (bNoDefault) {
        return nullptr;
    }

    if (m_pDefaultItemDefinition) {
        return m_pDefaultItemDefinition;
    }

    static CEconItemDefinition* s_pDummyDef = const_cast<CEconItemSchema*>(this)->CreateItemDefinition();
    return s_pDummyDef;
}
