// src: RTTI (.?AVCMoveHelperServer@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!V_vsnprintf);
//      reads work/include/source2/server_move_helper.h & server_entities.h read-only.
// Reconstructed Source 2 server CMoveHelperServer methods (1 RVA / 80 B):
//   Con_NPrintf (0x8976f0, 80 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_move_helper.h"

// server.dll:0x8976f0 (80 B)
void CMoveHelperServer::Con_NPrintf(int32_t nIdx, const char* pszFmt, ...) {
    char szBuf[8192];
    va_list args;
    va_start(args, pszFmt);
    V_vsnprintf(szBuf, sizeof(szBuf), pszFmt, args);
    va_end(args);
    g_pMoveHelperEngine->Con_NPrintf(nIdx, szBuf);
}
