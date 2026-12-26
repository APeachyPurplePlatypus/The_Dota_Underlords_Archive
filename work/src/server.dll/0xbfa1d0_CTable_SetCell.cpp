// src: guess - table row/column cell setter interning string via CUtlSymbolTableLarge (server.dll:0xbfa1d0 / client.dll:0xc1e140, 568 B x 2 = +1,136 B, unchained)
//      Reuses matched sibling EnsureColumnCount (server.dll:0xbf8e90 / client.dll:0xc1ce00, utlvec_batch25_bf8e90.cpp).
// Canonical recipe: tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier1/utlvector.h"

struct CUtlSymbolLargeEntry {
    const char* m_pString;
    CUtlSymbolLargeEntry() : m_pString(nullptr) {}
};
static_assert(sizeof(CUtlSymbolLargeEntry) == 0x8, "CUtlSymbolLargeEntry size");

struct CUtlSymbolTableLargeStub {
    CUtlSymbolLargeEntry AddString(const char* pString, int nLength);
};

class CStringTableGrid {
public:
    CUtlVector<CUtlVector<CUtlSymbolLargeEntry>> m_Rows; // +0x00
    CUtlVector<CUtlSymbolLargeEntry> m_ColumnNames;      // +0x18
    CUtlSymbolTableLargeStub m_SymbolTable;              // +0x30

    void EnsureColumnCount(int nMinCols);
    void SetCell(int nRow, int nCol, const char* pszText);
};
static_assert(offsetof(CStringTableGrid, m_SymbolTable) == 0x30, "m_SymbolTable offset");

void CStringTableGrid::SetCell(int nRow, int nCol, const char* pszText) {
    EnsureColumnCount(nCol + 1);
    while (m_Rows.Count() < nRow + 1) {
        m_Rows.AddToTail();
    }
    CUtlVector<CUtlSymbolLargeEntry>& row = m_Rows[nRow];
    while (row.Count() < nCol + 1) {
        row.AddToTail();
    }
    int nLen = pszText ? (int)strlen(pszText) : 0;
    CUtlSymbolLargeEntry sym = m_SymbolTable.AddString(pszText, nLen);
    row[nCol] = sym;
}
