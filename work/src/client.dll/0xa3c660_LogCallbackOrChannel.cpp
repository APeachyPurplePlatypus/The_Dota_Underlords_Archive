// src: guess - formatted log helper dispatching to callback or logging channel (client.dll:0xa3c660, 136 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) int V_vsnprintf(char* pDest, int nDestLen, const char* pFormat, va_list params);
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int nChannelID, int eSeverity);
__declspec(dllimport) int LoggingSystem_Log(int nChannelID, int eSeverity, const char* pMessageFormat, ...);
}

class CLogger_a3c660 {
public:
    uint8_t m_bField00[0xc0];
    void (*m_pfnLogCallback)(const char* pszMsg); // +0xc0
    uint64_t m_nFieldC8;
    int32_t m_nLogChannel;                        // +0xd0

    // src: guess - formats message into 2048-byte buffer and emits via callback or channel (client.dll:0xa3c660, 136 B)
    void LogMessage(const char* pszFormat, ...);
};
static_assert(offsetof(CLogger_a3c660, m_pfnLogCallback) == 0xc0, "m_pfnLogCallback offset");
static_assert(offsetof(CLogger_a3c660, m_nLogChannel) == 0xd0, "m_nLogChannel offset");

void CLogger_a3c660::LogMessage(const char* pszFormat, ...) {
    char szBuffer[2048];
    va_list args;
    va_start(args, pszFormat);
    V_vsnprintf(szBuffer, sizeof(szBuffer), pszFormat, args);
    va_end(args);

    if (m_pfnLogCallback) {
        m_pfnLogCallback(szBuffer);
        return;
    }
    if (LoggingSystem_IsChannelEnabled(m_nLogChannel, 1)) {
        LoggingSystem_Log(m_nLogChannel, 1, "%s", szBuffer);
    }
}
