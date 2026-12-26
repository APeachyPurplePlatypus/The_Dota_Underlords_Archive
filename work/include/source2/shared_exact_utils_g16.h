#pragma once
// src: disasm server.dll / client.dll 0-call exact-refs & tier1 shared utilities:
//      CFmtStrQuietN<256>::Format:    0x1f0670/0x27f3f0 (81 B x2, exact-refs)
//      CFmtStrQuietN<1024>::Format:   0x410810/0x2cfd90 (81 B x2, exact-refs)
//      SharedVarArgs:            0x98b7e0/0x8200e0 (62 B x2)
//      CUtlStringCharAppend::AppendChar: 0x20e7e0/0x12ed00 (28 B x2, exact-refs)
//      CLoopModeGameCompletionHelper::RunCompletion: 0x40ffa0/0x188a50 (31 B x2, exact-refs)
//      reuses frozen tier1_containers.h (CUtlString) read-only (0 shadow structs, 0 ODR).
// Canonical Source 2 shared formatting, string, & completion utilities header.

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1_containers.h"

extern "C" {
__declspec(dllimport) int V_vsnprintf(char* pDest, int destLen, const char* pFormat, va_list params);
__declspec(dllimport) int V_vsnprintfWarnTrunc(char* pDest, int destLen, bool bQuiet, const char* pFormat, va_list params);
}

template <int SIZE_BUF>
class CFmtStrQuietN {
public:
    virtual void Clear(); // slot 0 (+0x00)

    bool m_bQuietTruncation; // +0x08
    char m_szBuf[SIZE_BUF];  // +0x09
    int32_t m_nLength;       // +0x09 + SIZE_BUF (4-byte aligned)

    const char* Format(const char* pszFormat, ...);
};
static_assert(offsetof(CFmtStrQuietN<256>, m_nLength) == 0x10c, "CFmtStrQuietN<256>::m_nLength offset");
static_assert(offsetof(CFmtStrQuietN<1024>, m_nLength) == 0x40c, "CFmtStrQuietN<1024>::m_nLength offset");

template <int SIZE_BUF>
const char* CFmtStrQuietN<SIZE_BUF>::Format(const char* pszFormat, ...) {
    Clear();
    va_list marker;
    va_start(marker, pszFormat);
    m_nLength = V_vsnprintfWarnTrunc(m_szBuf, SIZE_BUF, m_bQuietTruncation, pszFormat, marker);
    va_end(marker);
    return m_szBuf;
}

extern char g_szSharedVarArgsBuf[1024]; // src: server.dll:0x1307570, client.dll

char* SharedVarArgs(const char* pszFormat, ...);

struct CUtlStringCharAppend : public CUtlString {
    void Append(const char* pszSuffix); // src: server.dll:0xbdccd0
    void AppendChar(char ch);           // src: server.dll:0x20e7e0, client.dll:0x12ed00
};
static_assert(sizeof(CUtlStringCharAppend) == sizeof(CUtlString), "CUtlStringCharAppend size");

class __multiple_inheritance CLoopModeGameOwner;

struct CLoopModeGameCompletionHelper {
    virtual ~CLoopModeGameCompletionHelper();

    CLoopModeGameOwner* m_pOwner; // +0x08
    void* m_pCommandCallback;     // +0x10
    void* m_pCommandArg;          // +0x18
    int32_t (CLoopModeGameOwner::*m_pfnCompletion)(const char* pszPartial, int32_t* pCommands); // +0x20 (+0x28 adj)

    int32_t RunCompletion(const char* pszPartial, int32_t* pCommands);
};
static_assert(offsetof(CLoopModeGameCompletionHelper, m_pOwner) == 0x08, "m_pOwner offset");
static_assert(offsetof(CLoopModeGameCompletionHelper, m_pfnCompletion) == 0x20, "m_pfnCompletion offset");
static_assert(sizeof(CLoopModeGameCompletionHelper) == 0x30, "CLoopModeGameCompletionHelper size");
