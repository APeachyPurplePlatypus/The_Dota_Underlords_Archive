// src: disasm server.dll:0x726f70 / client.dll:0x6ebc80 (~CSaveModelSymbolTables, 3ch 216 B x2),
//             server.dll:0x727da0 / client.dll:0x6ec950 (CSaveContextDetail::Clear, 5ch 228 B x2);
//      layout grounded in server.dll:0x726c50 (CSaveRestoreData ctor) & 0x727e90 (~CSaveContext).
// Reconstructed Source 2 SaveRestore model symbol tables dtor & CSaveContextDetail::Clear.
// Compiler: MSVC 14.29.30037 (`--profile valve -- /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/saverestore_symbol_tables.h"

// server.dll:0x726f70 / client.dll:0x6ebc80 (3ch, 216 B x2)
CSaveModelSymbolTables::~CSaveModelSymbolTables() {}

// server.dll:0x727da0 / client.dll:0x6ec950 (5ch, 228 B x2)
void CSaveContextDetail::Clear() {
    m_sFileName.Clear();
    m_nEntryCount = 0;
    m_sBlockName.Clear();
    m_sSectionName.Clear();
    m_vecRecords.Purge();
    m_nCurrentIndex = -1;
}
