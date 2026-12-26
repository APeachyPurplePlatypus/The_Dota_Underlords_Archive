// src: guess - formatted error/diagnostic callback forwarder (client.dll:0x319a00, 136 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int nDestLen, const char* pFormat, va_list params);

using ReportCallbackFn_319a00 = void (*)(
    void* pContext,
    void* pCategory,
    void* pTag,
    const char* pszMessage,
    void* pTagCopy,
    const char* pszFile,
    int nLine,
    const char* pszFunction);

class CErrorReporter_319a00 {
public:
    uint8_t m_bField00[0x40];
    void* m_pContext;                      // +0x40
    ReportCallbackFn_319a00 m_pfnCallback; // +0x48

    // src: guess - formats varargs into 1024-byte buffer and invokes callback (client.dll:0x319a00, 136 B)
    void Report(void* pCategory, int nUnused, void* pTag, const char* pszFormat, ...);
};
static_assert(offsetof(CErrorReporter_319a00, m_pContext) == 0x40, "m_pContext offset");
static_assert(offsetof(CErrorReporter_319a00, m_pfnCallback) == 0x48, "m_pfnCallback offset");

void CErrorReporter_319a00::Report(void* pCategory, int nUnused, void* pTag, const char* pszFormat, ...) {
    (void)nUnused;
    if (!m_pContext && !m_pfnCallback) {
        return;
    }

    char szBuffer[1024];
    va_list args;
    va_start(args, pszFormat);
    V_vsnprintf(szBuffer, sizeof(szBuffer), pszFormat, args);
    va_end(args);

    if (m_pContext || m_pfnCallback) {
        m_pfnCallback(m_pContext, pCategory, pTag, szBuffer, pTag, "", 16, "");
    }
}
