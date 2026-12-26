// src: client.dll:0x31a6a0 (CPredictionFieldTable::AddDataMap, called by PrintDataMapFields / CPredictionCopyBuilder::Optimize)
#include "source2/client_prediction_field_table.h"

// src: guess - client.dll:0x31a400, 0x31a7c0 (private helpers on CPredictionFieldTable)
extern void CPredictionFieldTable_AddField(CPredictionFieldTable* pTable, const char* pszClassName, const char* pszFieldName,
                                           int nCopyType, int nOffset, int nSize);
extern void CPredictionFieldTable_PrintRow(CPredictionFieldTable* pTable, const char* pszName, const void* pRow);

// client.dll:0x31a6a0 (275 B)
void CPredictionFieldTable::AddDataMap(datamap_t* pMap) {
    const char* pszClassName = pMap->dataClassName;
    for (int nCopyType = 0; nCopyType < PC_COPYTYPE_COUNT; ++nCopyType) {
        CUtlVector<typedescription_t>& flatList = pMap->m_pOptimizedDataMap->m_Info[nCopyType].m_Flat.m_Flattened;
        for (int i = 0; i < flatList.Count(); ++i) {
            const typedescription_t& field = flatList[i];
            CPredictionFieldTable_AddField(this, pszClassName, field.m_pszFieldName, nCopyType, field.m_nFieldOffset,
                                           field.m_nFieldSizeInBytes);
        }
    }

    m_nColumns = (m_nColumns > 25) ? m_nColumns : 25;

    for (uint32_t i = 0; i < static_cast<uint32_t>(m_Rows.Count()); ++i) {
        int nSym = static_cast<UtlSymId_t>(i);
        const char* pszName = m_Names.String(CUtlSymbol(static_cast<UtlSymId_t>(nSym)));
        CPredictionFieldTable_PrintRow(this, pszName, &m_Rows[nSym]);
    }
}
