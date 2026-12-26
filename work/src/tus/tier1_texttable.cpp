// Text table with aligned columns: filling the table.
// src: server.dll:0xbf8e90..0xbfa407, client.dll:0xc1ce00..

#include "../../include/source2/tier1/texttable.h"

void CTextTable::EnsureColumnCount(int nCount) {
    while (m_Columns.Count() < nCount) {
        m_Columns.AddToTail();
    }
}

void CTextTable::SetColumnName(int nColumn, const char* pszName) {
    EnsureColumnCount(nColumn + 1);
    m_Columns[nColumn].m_Name = m_Strings.AddString(pszName);
}

void CTextTable::SetColumnAlignment(int nColumn, uint8_t nAlignment) {
    EnsureColumnCount(nColumn + 1);
    m_Columns[nColumn].m_nAlignment = nAlignment;
}

void CTextTable::SetCell(int nRow, int nColumn, const char* pszText) {
    EnsureColumnCount(nColumn + 1);
    while (m_Rows.Count() < nRow + 1) {
        m_Rows.AddToTail();
    }

    CUtlVector<CUtlSymbolLarge>& row = m_Rows[nRow];
    while (row.Count() < nColumn + 1) {
        row.AddToTail();
    }
    row[nColumn] = m_Strings.AddString(pszText);
}
