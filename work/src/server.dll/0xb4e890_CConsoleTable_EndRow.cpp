// src: guess - GCSDK::CConsoleTable::EndRow (commits current m_Row into m_vecRows and clears m_Row);
//      server.dll:0xb4e890 (560 B, 7-chunk), client.dll:0xa9e150 (560 B, 7-chunk).
// Canonical recipe: gcsdk (14.29.30148 --profile valve -- /Iwork/include).

#include "source2/gcsdk_console_table.h"

namespace GCSDK {

bool CConsoleTable::EndRow() {
    CConsoleTableRow* pRow = new CConsoleTableRow(m_Row);
    m_vecRows.AddToTail(pRow);
    m_Row.Clear();
    return true;
}

} // namespace GCSDK
