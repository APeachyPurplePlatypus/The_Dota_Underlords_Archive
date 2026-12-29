// src: GCSDK::CConsoleTable::~CConsoleTable (server.dll:0xb4de10, client.dll:0xa9d760, 338 B)
#include "source2/gcsdk_console_table.h"

namespace GCSDK {

// server.dll:0xb4de10, client.dll:0xa9d760
CConsoleTable::~CConsoleTable() {
    m_vecRows.PurgeAndDeleteElements();
    m_vecColumns.Purge();
}

} // namespace GCSDK
