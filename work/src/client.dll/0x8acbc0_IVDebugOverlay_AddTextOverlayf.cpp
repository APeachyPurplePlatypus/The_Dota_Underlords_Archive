// src: imp tier0 V_vsnprintf; g_pDebugOverlay slot 23. The only caller, client.dll:0x8a1a96, prints
//      "Hand: %d: Active: %s" at line 0 in white.
#include "../../include/source2/debug_visualizer.h"
#include "../../include/source2/interfaces/idebugoverlay.h"
#include <stdarg.h>
extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int maxLen, const char* pFormat, va_list params); // src: imp:tier0.dll!V_vsnprintf

// client.dll:0x8acbc0 (133 B)
void IVDebugOverlay::AddTextOverlayf(const Vector& vOrigin, double flDuration, const char* pszFormat, ...) {
    char szText[2048];
    va_list args;
    va_start(args, pszFormat);
    V_vsnprintf(szText, sizeof(szText), pszFormat, args);
    va_end(args);
    if (szText[0]) {
        ColorRGBA_t color = {255, 255, 255, 255};
        AddTextOverlayAtLine(vOrigin, 0, szText, 0.0f, color, flDuration);
    }
}
