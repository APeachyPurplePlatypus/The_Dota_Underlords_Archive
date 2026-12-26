// src: public/tier1/utlsymbol.h; host.dll:0x1e7270, server.dll:0x76b130, client.dll:0x71d650 (210B, 3-DLL shared).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include "source2/tier1/tier1_symboltable_dtor.h"

CUtlSymbolTableCleanup::~CUtlSymbolTableCleanup() {
    m_StringPool.Clear();
}
