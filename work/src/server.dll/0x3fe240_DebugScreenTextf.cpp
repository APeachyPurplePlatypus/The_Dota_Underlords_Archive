// src: disasm server.dll:0x3fe240 (174 B), client.dll:0x2bf010 (174 B, yellow vs white twin);
//      work/include/source2/interfaces/idebugoverlay.h (g_pDebugOverlay slot 63 AddScreenTextOverlay).
// src: guess - DebugScreenTextf (formats text with vsprintf and calls g_pDebugOverlay->AddScreenTextOverlay).
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stdarg.h>
#include <stdio.h>

#include "source2/interfaces/idebugoverlay.h"

void DebugScreenTextf(int x, int y, const char* pszFmt, ...) {
    char szBuf[512];
    va_list args;
    va_start(args, pszFmt);
    vsprintf(szBuf, pszFmt, args);
    va_end(args);

    if (g_pDebugOverlay) {
        g_pDebugOverlay->AddScreenTextOverlay(static_cast<float>(x), static_cast<float>(y), 0.0f, 255, 255, 255, 255, szBuf);
    }
}