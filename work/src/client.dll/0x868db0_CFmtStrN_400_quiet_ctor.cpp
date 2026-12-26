// src: RTTI .?AV?$CFmtStrN@$0BJA@$00@@ (vtable client.dll:0xe8b8e8 stored at this+0); tier0 import V_vsnprintfWarnTrunc
// client.dll 0x868db0 (83 B): CFmtStrN<400, true>::CFmtStrN(const char*, ...) - the public tier1/fmtstr.h formatting
// constructor (quiet-truncation instantiation; one caller, client.dll:0x8682c8).
#include <stdarg.h>
#include "../../include/source2/tier1/fmtstr.h"

extern "C" __declspec(dllimport) int V_vsnprintfWarnTrunc(char* pDest, int nDestLen, bool bQuiet, const char* pFormat, va_list params);

template <int SIZE_BUF, bool QUIET_TRUNCATION>
CFmtStrN<SIZE_BUF, QUIET_TRUNCATION>::CFmtStrN(const char* pszFormat, ...) {
    InitQuietTruncation();
    va_list args;
    va_start(args, pszFormat);
    m_nLength = V_vsnprintfWarnTrunc(m_szBuf, SIZE_BUF, m_bQuietTruncation, pszFormat, args);
    va_end(args);
}

template class CFmtStrN<400, true>;
