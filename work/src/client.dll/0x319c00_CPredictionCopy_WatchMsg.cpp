// src: str "%s %s : %s\n" (client.dll:0xda8240); public Source SDK game/shared/predictioncopy.cpp CPredictionCopy::WatchMsg
// client.dll:0x319c00 (92 B)

#include "source2/predictioncopy.h"

#include <stdarg.h>

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int nDestLen, const char* pFormat, va_list params);

void CPredictionCopy_WatchMsg(const CPredictionCopy* pCopy, const typedescription_t* pField, const char* fmt, ...) {
    char data[4096];
    va_list argptr;
    va_start(argptr, fmt);
    V_vsnprintf(data, sizeof(data), fmt, argptr);
    va_end(argptr);

    Msg("%s %s : %s\n", static_cast<const char*>(pCopy->m_pUnk88), pField->m_pszFieldName, data);
}
