// src: RTTI (.?AVCTextEntry@panorama@@, .?AVIIMEUITextField@@ in client.dll);
//      str "panorama::CTextEntry::IME_SetCompositionStringText" (client.dll:0xcd22f0),
//      "%s: nLen:%d\n" (client.dll:0xcd22e0);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled,
//      imp:tier0.dll!?LoggingSystem_Log@@YA?AW4LoggingResponse_t@@HW4LoggingSeverity_t@@VColor@@PEBDZZ.
// Reconstructed panorama::CTextEntry::IME_SetCompositionStringText (client.dll:0xb6bec0, 958 B across 3 chunks).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast /Iwork/include).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/color.h"
#include "source2/panorama_panel2d.h"

__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(
    int channelID, LoggingSeverity_t severity, Color color, const char* pMessageFormat, ...);

// src: client.dll:0xbf8830 (string hash used to pick an IME trace color)
uint32_t HashString(const char* pchStr);

namespace panorama {

// src: client.dll:0x104cf20 (.data color channel palette { 160, 255, 191, 223 })
static int s_rgIMEColorPalette[4] = { 160, 255, 191, 223 };
// src: client.dll:0x112389c (.data static Color filled before LoggingSystem_Log)
static Color s_IMELogColor;

static Color GetIMELogColor(const char* pchFuncName) {
    uint32_t nHash = HashString(pchFuncName) & 63;
    int nR = ((nHash >> 4) & 2) | (nHash & 1);
    int nG = ((nHash >> 3) & 2) | ((nHash >> 1) & 1);
    int nB = (nHash >> 2) & 3;
    s_IMELogColor.SetColor(
        s_rgIMEColorPalette[nR], s_rgIMEColorPalette[nG], s_rgIMEColorPalette[nB], 255);
    return s_IMELogColor;
}

// src: guess - helper counting null-terminated UTF-32 code points
static int CountChars32(const uchar32* pchText) {
    if (!pchText) {
        return 0;
    }
    int nLen = 0;
    while (pchText[nLen]) {
        ++nLen;
    }
    return nLen;
}

// CPanel2D forwarder to its IUIPanel (same pattern as 0xb698b0_CTextEntry_Editing.cpp)
inline void InvalidatePosition(CPanel2D* pPanel) { pPanel->m_pPanel->InvalidatePosition(); }

// Inlined from same TU (textentry.cpp) under /Ob3; recorded out-of-line at client.dll:0xb713b0
void CTextEntry::RemoveCharacter(int32_t nIndex) {
    SaveUndoText();
    m_bTextChanged = true;
    m_vecText.Remove(nIndex);
    m_bDirtyFlag41 = true;
    m_pPanel->InvalidateSizeAndPosition();
    OnTextChanged();
}

// client.dll:0xb6bec0 (958 B across 3 chunks: 0xb6bec0 + 0xb6bec7 + 0xb6c1a2)
void CTextEntry::IME_SetCompositionStringText(const uchar32* pchText) {
    int nLen = CountChars32(pchText);
    if (LoggingSystem_IsChannelEnabled(m_nIMELogChannel, LS_MESSAGE)) {
        LoggingSystem_Log(m_nIMELogChannel, LS_MESSAGE, GetIMELogColor(__FUNCTION__),
                          "%s: nLen:%d\n", __FUNCTION__, nLen);
    }

    int nOldLen = m_vecIMECompositionString.Count() - 1;
    int i = 0;
    if (nOldLen > 0) {
        for (; i < nOldLen; ++i) {
            if (m_nCursorPos <= 0) {
                break;
            }
            RemoveCharacter(m_nCursorPos - 1);
            m_nCursorPos--;
            m_bDirtyFlag4C = true;
            InvalidatePosition(this);
        }
        m_bIMEReadingStringVertical = true;
    }

    m_vecIMECompositionString.RemoveAll();
    for (int j = 0; j < nLen; ++j) {
        m_vecIMECompositionString.AddToTail(pchText[j]);
        InsertCharacter(&pchText[j]);
    }
    m_vecIMECompositionString.AddToTail(0);
    m_nIMECompositionEnd = GetCursorOffset();
}

} // namespace panorama
