// src: disasm server.dll / client.dll 0-call exact-refs & tier1 shared utilities (5 pairs = 10 rows)
#include "source2/shared_exact_utils_g16.h"

template const char* CFmtStrQuietN<256>::Format(const char* pszFormat, ...);
template const char* CFmtStrQuietN<1024>::Format(const char* pszFormat, ...);

char* SharedVarArgs(const char* pszFormat, ...) {
    va_list marker;
    va_start(marker, pszFormat);
    V_vsnprintf(g_szSharedVarArgsBuf, sizeof(g_szSharedVarArgsBuf), pszFormat, marker);
    va_end(marker);
    return g_szSharedVarArgsBuf;
}

void CUtlStringCharAppend::AppendChar(char ch) {
    char szBuf[2];
    szBuf[0] = ch;
    szBuf[1] = '\0';
    Append(szBuf);
}

int32_t CLoopModeGameCompletionHelper::RunCompletion(const char* pszPartial, int32_t* pCommands) {
    (m_pOwner->*m_pfnCompletion)(pszPartial, pCommands);
    return *pCommands;
}
