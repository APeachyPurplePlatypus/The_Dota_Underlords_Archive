// src: RTTI (.?AVCDefaultResponseSystemSaveRestoreBlockHandler@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x6eb2d0 (57 B).
// Reconstructed Source 2 server CDefaultResponseSystemSaveRestoreBlockHandler method (1 RVA / 57 B):
//   ReadSaveHeader (0x6eb2d0, 57 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_response_saverestore.h"

// server.dll:0x6eb2d0 (57 B)
void CDefaultResponseSystemSaveRestoreBlockHandler::ReadSaveHeader(IResponseSaveRestoreReader* pRestore) {
    int16_t nVersion;
    pRestore->ReadShort(&nVersion, 1, nullptr);
    m_bVersionMatches = (nVersion == g_nResponseSystemSaveVersion);
}
