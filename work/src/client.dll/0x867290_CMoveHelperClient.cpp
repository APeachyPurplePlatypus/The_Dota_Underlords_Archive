// src: RTTI (.?AVCMoveHelperClient@@, .?AVIMoveHelper@@ in client.dll:0x867290)
// Reconstructed Source 2 CMoveHelperClient::Con_NPrintf.

#include "../../include/source2/client_move_helper.h"

// client.dll:0x867290 (80 B)
void CMoveHelperClient::Con_NPrintf(int idx, const char* fmt, ...) {
    va_list argptr;
    char string[8192];
    va_start(argptr, fmt);
    V_vsnprintf(string, sizeof(string), fmt, argptr);
    va_end(argptr);
    g_pMoveHelperEngine->Con_NPrintf(idx, string);
}
