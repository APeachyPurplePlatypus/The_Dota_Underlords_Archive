// src: imp tier0 V_vsnprintf; g_pDebugOverlay slot 23. Callers server.dll:0x6f072c, 0x6f0853 ("Footstep sound event invalid: %s
//      (Anim: %s)") pass the origin, a line counter, 1000.0, four colour bytes, a duration and the format.
#include "source2/debug_visualizer.h"
#include "source2/interfaces/idebugoverlay.h"
#include <stdarg.h>

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int maxLen, const char* pFormat, va_list params); // src: imp:tier0.dll!V_vsnprintf

// server.dll:0x721fb0, client.dll:0x090460 (181 B)
void IVDebugOverlay::AddTextOverlayAtLinef(const Vector& vOrigin, int nLine, float flMaxDistance, int r, int g, int b, int a,
                                           double flDuration, const char* pszFormat, ...) {
    char szText[2048];
    va_list args;
    va_start(args, pszFormat);
    V_vsnprintf(szText, sizeof(szText), pszFormat, args);
    va_end(args);
    if (szText[0]) {
        ColorRGBA_t color = {(uint8_t)r, (uint8_t)g, (uint8_t)b, (uint8_t)a};
        AddTextOverlayAtLine(vOrigin, nLine, szText, flMaxDistance, color, flDuration);
    }
}
