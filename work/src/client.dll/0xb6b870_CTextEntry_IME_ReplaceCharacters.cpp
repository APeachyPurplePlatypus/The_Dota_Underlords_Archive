// src: RTTI (.?AVCTextEntry@panorama@@, .?AVIIMEUITextField@@ in client.dll);
//      str "panorama::CTextEntry::IME_ReplaceCharacters" (client.dll:0xcd2420),
//      "%s: nLen:%d, nStart:%d, nEnd:%d\n" (client.dll:0xcd2450);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled,
//      imp:tier0.dll!?LoggingSystem_Log@@YA?AW4LoggingResponse_t@@HW4LoggingSeverity_t@@VColor@@PEBDZZ.
// Reconstructed panorama::CTextEntry::IME_ReplaceCharacters (client.dll:0xb6b870, 525 B across 3 chunks).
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

// Inlined from same TU (textentry.cpp) under /Ob3; recorded out-of-line at client.dll:0xb713b0
void CTextEntry::RemoveCharacter(int32_t nIndex) {
    SaveUndoText();
    m_bTextChanged = true;
    m_vecText.Remove(nIndex);
    m_bDirtyFlag41 = true;
    m_pPanel->InvalidateSizeAndPosition();
    OnTextChanged();
}

void CTextEntry::ClearSelection() {
    if (!m_bReadOnly) {
        m_nSelStart = -1;
        m_nSelEnd = -1;
        m_bDirtyFlagB1 = true;
    }
}

// client.dll:0xb6b870 (525 B across 3 chunks: 0xb6b870 + 0xb6b87d + 0xb6ba3a)
void CTextEntry::IME_ReplaceCharacters(const uchar32* pchText, uint32_t nStart, uint32_t nEnd) {
    if (LoggingSystem_IsChannelEnabled(m_nIMELogChannel, LS_MESSAGE)) {
        int nLen = CountChars32(pchText);
        LoggingSystem_Log(m_nIMELogChannel, LS_MESSAGE, GetIMELogColor(__FUNCTION__),
                          "%s: nLen:%d, nStart:%d, nEnd:%d\n", __FUNCTION__, nLen, nStart, nEnd);
    }

    ClearSelection();

    if (nStart == (uint32_t)-1) {
        nStart = 0;
    }

    uint32_t nCharCount = GetCharCount();
    if (nEnd >= nCharCount) {
        if (nCharCount > 0) {
            nEnd = nCharCount - 1;
        }
    }

    if (nCharCount > 0) {
        for (uint32_t i = 0; i <= nEnd - nStart; ++i) {
            RemoveCharacter(nStart + i);
        }
    }

    int nLen = CountChars32(pchText);
    if (nLen != 0) {
        SetCursorOffset(nStart);
        InsertCharacters(pchText, nLen);
    }
}

} // namespace panorama
