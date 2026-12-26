// server.dll:0x7826a0 / client.dll:0x735d00 (308 B): CUtlStringBuilder::Format with VFormat expanded
// src: public Source SDK 2013 tier1/utlstring.cpp CUtlStringBuilder::VFormat (text kept, asserts compiled out);
//      imp:tier0.dll!V_vscprintf, imp:tier0.dll!V_vsnprintf
#include "source2/tier1/utlstringbuilder.h"

extern "C" __declspec(dllimport) int V_vscprintf(const char* pFormat, va_list args);
extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int nDestLen, const char* pFormat, va_list args);

inline size_t CUtlStringBuilder::VFormat(const char* pFormat, va_list args) {
    if (HasError())
        return 0;

    int len = V_vscprintf(pFormat, args);

    if (len < 0) {
        m_data.Clear();
        m_data.SetError(true);
        return 0;
    }

    if (len == 0) {
        m_data.Clear();
        return 0;
    }

    char* pszString = PrepareBuffer(len);
    if (pszString)
        len = V_vsnprintf(pszString, len + 1, pFormat, args);
    else
        len = 0;

    return len;
}

size_t CUtlStringBuilder::Format(const char* pFormat, ...) {
    va_list args;
    va_start(args, pFormat);
    size_t nLen = VFormat(pFormat, args);
    va_end(args);
    return nLen;
}
