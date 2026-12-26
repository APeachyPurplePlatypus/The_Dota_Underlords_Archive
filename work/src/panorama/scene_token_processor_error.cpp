// src: str - CSceneTokenProcessor::Error (client.dll:0xa48ac0 / server.dll:0xb142e0, 227 B x 2)
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int destLen, const char* pFormat, va_list params);
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

class CFmtStrN256 {
public:
    CFmtStrN256(const char* pszFormat, ...);
    const char* Access() const { return m_szString; }

    void* m_pVtable;
    bool m_bQuietTruncation;
    char m_szString[256];
    int m_nLength;
};

class CSceneTokenProcessor {
public:
    void* m_pVtable;
    const char* m_pBuffer;
    char m_szToken[1024];
    size_t m_nOffset;
    char m_szPreviousToken[256];
    const char* m_pszFilename;
    bool m_bError;

    void Error(const char* pMsg, ...);
};

void CSceneTokenProcessor::Error(const char* pMsg, ...) {
    if (m_bError) {
        return;
    }

    char szBuffer[2048];
    va_list args;
    va_start(args, pMsg);
    V_vsnprintf(szBuffer, sizeof(szBuffer), pMsg, args);
    va_end(args);

    unsigned int nLine = 1;
    size_t nLastNewline = 0;
    for (size_t i = 0; i < m_nOffset; ++i) {
        if (m_pBuffer[i] == '\n') {
            nLastNewline = i;
            ++nLine;
        }
    }

    const char* pszFile = m_pszFilename ? m_pszFilename : "";
    CFmtStrN256 fmt(
        "CSceneTokenProcessor::Error:  %s in '%s' at offset %llu : line %u : char %llu",
        szBuffer,
        pszFile,
        m_nOffset,
        nLine,
        m_nOffset - nLastNewline);
    Warning("%s\n", fmt.Access());
    m_bError = true;
}
