// server.dll:0x20f340 / client.dll:0x6d8ac0 (257 B): CUtlStringBuilder::AppendFormat with VAppendFormat expanded
// src: public Source SDK 2013 tier1/utlstring.cpp CUtlStringBuilder::VAppendFormat (text kept, asserts compiled out);
//      imp:tier0.dll!V_vscprintf, imp:tier0.dll!V_vsnprintf
#include "source2/tier1/utlstringbuilder.h"

extern "C" __declspec(dllimport) int V_vscprintf(const char* pFormat, va_list args);
extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int nDestLen, const char* pFormat, va_list args);

inline size_t CUtlStringBuilder::VAppendFormat(const char* pFormat, va_list args) {
    if (HasError())
        return 0;

    // how much space will we need?
    int len = V_vscprintf(pFormat, args);
    size_t nOldLen = Length();

    if (len < 0) {
        m_data.SetError(true);
    } else if (len > 0) {
        char* pszString = PrepareBuffer(nOldLen + len, true);
        if (pszString)
            len = V_vsnprintf(pszString + nOldLen, len + 1, pFormat, args);
        else
            len = 0;
    }

    return nOldLen + len;
}

size_t CUtlStringBuilder::AppendFormat(const char* pFormat, ...) {
    va_list args;
    va_start(args, pFormat);
    size_t nLen = VAppendFormat(pFormat, args);
    va_end(args);
    return nLen;
}
