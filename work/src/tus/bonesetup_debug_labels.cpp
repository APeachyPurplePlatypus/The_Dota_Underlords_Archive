// src: str "C:\buildworker\dac_rel_win64\build\src\bonesetup\clabelleddebughelper.cpp" (server.dll:0xb00790);
//      server.dll:0xafff20, 0xb00090, 0xafffd0, 0xb016e0, 0xb01780 / client.dll:0xa34ec0, 0xa35030, 0xa34f70,
//      0xa36680, 0xa36720

#include <stdarg.h>

#include "source2/debug_visualizer_abstime.h"

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int maxLen, const char* pFormat, va_list params);

extern ConVar labelled_debug_helper_enabled;       // src: server.dll:0x124ff90
extern ConVar labelled_debug_helper_show_text;     // src: server.dll:0x1250030

static const int k_nMaxLabelLength = 1024;

// Expands the variable arguments of the calling function into its label buffer.
#define FORMAT_LABEL(szLabel, pszFormat)                                   \
    if (pszFormat) {                                                       \
        va_list args;                                                      \
        va_start(args, pszFormat);                                         \
        V_vsnprintf(szLabel, sizeof(szLabel), pszFormat, args);            \
        va_end(args);                                                      \
    } else {                                                               \
        szLabel[0] = '\0';                                                 \
    }

void CDebugVisualizerAbsTime::AddLine(float flDuration, const VectorAligned& vecStart, const VectorAligned& vecEnd, const Color& color,
                                      const char* pszFormat, ...) {
    if (labelled_debug_helper_enabled.GetBool()) {
        static char s_szLabel[k_nMaxLabelLength];
        FORMAT_LABEL(s_szLabel, pszFormat)
        AddLineWithWidth(flDuration, vecStart, vecEnd, color, 3.0f, "%s", s_szLabel);
    }
}

void CDebugVisualizerAbsTime::AddAxis(const VectorAligned& vecOrigin, const QuaternionAligned& qRotation, float flSize, const char* pszFormat, ...) {
    if (labelled_debug_helper_enabled.GetBool()) {
        static char s_szLabel[k_nMaxLabelLength];
        FORMAT_LABEL(s_szLabel, pszFormat)
        AddAxis(0.0f, vecOrigin, qRotation, flSize, "%s", s_szLabel);
    }
}

void CDebugVisualizerAbsTime::AddText(const VectorAligned& vecPosition, const Color& color, const char* pszFormat, ...) {
    if (labelled_debug_helper_enabled.GetBool() && labelled_debug_helper_show_text.GetBool()) {
        static char s_szLabel[k_nMaxLabelLength];
        FORMAT_LABEL(s_szLabel, pszFormat)
        AddTextLine(0.0f, vecPosition, 0, color, "%s", s_szLabel);
    }
}

void CDebugVisualizerAbsTime::AddText(float flDuration, const VectorAligned& vecPosition, const Color& color, const char* pszFormat, ...) {
    if (labelled_debug_helper_enabled.GetBool() && labelled_debug_helper_show_text.GetBool()) {
        static char s_szLabel[k_nMaxLabelLength];
        FORMAT_LABEL(s_szLabel, pszFormat)
        AddTextLine(flDuration, vecPosition, 0, color, "%s", s_szLabel);
    }
}

void CDebugVisualizerAbsTime::AddAxis(const CTransform& transform, float flSize, const char* pszFormat, ...) {
    if (labelled_debug_helper_enabled.GetBool()) {
        static char s_szLabel[k_nMaxLabelLength];
        FORMAT_LABEL(s_szLabel, pszFormat)
        const QuaternionAligned& q = transform.m_orientation;
        QuaternionAligned qRotation(q.GetX(), q.GetY(), q.GetZ(), q.GetW());
        AddAxis(transform.m_vPosition, qRotation, flSize, "%s", s_szLabel);
    }
}
