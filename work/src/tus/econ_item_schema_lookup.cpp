// src: public Source SDK 2013 econ_item_schema.cpp / econ_item_schema.h (CEconItemSchema lookups by name, CSchemaColorDefHandle).
#include "source2/econ_item_def_attributes.h"
#include "source2/econ_item_tools.h"
#include "source2/tier0/vprof.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // tier0.dll

// server.dll:0x9bc880 (294 B)
const CEconItemAttributeDefinition* CEconItemSchema::GetAttributeDefinitionByName(const char* pszDefName) const {
    VPROF_BUDGET("CEconItemSchema::GetAttributeDefinitionByName", "Steam");
    FOR_EACH_MAP_FAST(m_mapAttributes, i) {
        if (!strcmp(pszDefName, m_mapAttributes[i].GetDefinitionName())) {
            return &m_mapAttributes[i];
        }
    }
    return nullptr;
}

// server.dll:0x9bc420 (401 B)
void CEconItemSchema::GetItemDefinitions(CUtlVector<CEconItemDefinition*>& vecDefs) const {
    vecDefs.EnsureCapacity(GetItemDefinitionCount());
    FOR_EACH_MAP_FAST(m_mapItems, i) {
        CEconItemDefinition* pItemDef = m_mapItems[i];
        vecDefs.AddToTail(pItemDef);
    }
}

// server.dll:0x9bc6c0 (305 B)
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

inline const CEconColorDefinition* CEconItemSchema::GetColorDefinitionByName(const char* pszDefName) const {
    for (int i = 0; i < m_vecColors.Count(); ++i) {
        if (!V_stricmp_fast(m_vecColors[i]->GetName(), pszDefName)) {
            return m_vecColors[i];
        }
    }
    return nullptr;
}

template <>
inline const CEconColorDefinition* CSchemaFieldHandle<CEconColorDefinition>::GetTypedRef() const {
    return GetItemSchema()->GetColorDefinitionByName(m_szName);
}

// server.dll:0x9d0c10 (253 B)
template <>
CSchemaFieldHandle<CEconColorDefinition>::operator const CEconColorDefinition*() const {
    if (!m_szName) {
        return nullptr;
    }
    uint32_t unSchemaGeneration = GetItemSchema()->GetResetCount();
    if (m_unSchemaGeneration != unSchemaGeneration) {
        m_pRef = GetTypedRef();
        m_unSchemaGeneration = unSchemaGeneration;
    }
    return m_pRef;
}

// server.dll:0x9bb1d0 (450 B)
void CEconItemSchema::GetItemDefinitionIndices(CUtlVector<item_definition_index_t>& vecIndices) const {
    vecIndices.Purge();
    vecIndices.EnsureCapacity(GetItemDefinitionCount());
    FOR_EACH_MAP_FAST(m_mapItems, i) {
        vecIndices.AddToTail(m_mapItems.Key(i));
    }
}

// server.dll:0x9b96c0 (316 B)
econ_tag_handle_t CEconItemSchema::GetHandleForTag(const char* pszTagName) {
    int i = m_mapTags.Find(pszTagName);
    if (m_mapTags.IsValidIndex(i)) {
        return i;
    }
    return m_mapTags.Insert(pszTagName, 0);
}

// server.dll:0x9bc9b0 (497 B)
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
