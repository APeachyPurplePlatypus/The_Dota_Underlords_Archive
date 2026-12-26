// src: guess - format and emit indented message to callback and logging channel (server.dll:0xb08a50, 241 B, 2-DLL twin)
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int destLen, const char* pFormat, va_list args); // src: imp:tier0.dll!V_vsnprintf
extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int nChannel, int nSeverity);             // src: imp:tier0.dll!LoggingSystem_IsChannelEnabled
extern "C" __declspec(dllimport) void LoggingSystem_Log(int nChannel, int nSeverity, const char* pMsg, ...);   // src: imp:tier0.dll!LoggingSystem_Log

void DefaultConsoleLog(const char* pFmt, ...); // src: server.dll:0x2de4b0

typedef void (*PrintFn_t)(const char* pText);

class CIndentedLogger {
public:
    uint64_t m_Reserved00[24];
    PrintFn_t m_pfnPrint;       // +0xc0
    uint64_t m_ReservedC8;      // +0xc8
    int m_nChannel;             // +0xd0

    void PrintfIndented(int nIndent, const char* pszFmt, ...);
};

void CIndentedLogger::PrintfIndented(int nIndent, const char* pszFmt, ...) {
    char szBuf[2048];
    va_list args;
    va_start(args, pszFmt);
    V_vsnprintf(szBuf, sizeof(szBuf), pszFmt, args);
    va_end(args);

    if (nIndent > 0) {
        do {
            --nIndent;
            if (m_pfnPrint) {
                m_pfnPrint("  ");
            } else {
                DefaultConsoleLog("  ");
            }
            if (LoggingSystem_IsChannelEnabled(m_nChannel, 1)) {
                LoggingSystem_Log(m_nChannel, 1, "  ");
            }
        } while (nIndent > 0);
    }

    if (m_pfnPrint) {
        m_pfnPrint(szBuf);
    } else {
        DefaultConsoleLog("%s", szBuf);
    }
    if (LoggingSystem_IsChannelEnabled(m_nChannel, 1)) {
        LoggingSystem_Log(m_nChannel, 1, "%s", szBuf);
    }
}
