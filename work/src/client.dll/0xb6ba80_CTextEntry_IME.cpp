// src: RTTI (.?AVCTextEntry@panorama@@, .?AVIIMEUITextField@@ in client.dll);
//      str "panorama::CTextEntry::IME_*" (client.dll:0xcd2208..0xcd27a0, 0xda9050);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled,
//      imp:tier0.dll!?LoggingSystem_Log@@YA?AW4LoggingResponse_t@@HW4LoggingSeverity_t@@VColor@@PEBDZZ.
// Reconstructed panorama::CTextEntry IME interface methods (client.dll:0xb6ab20..0xb6c557).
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

#define IME_LOG_FUNC()                                                                     \
    do {                                                                                   \
        if (LoggingSystem_IsChannelEnabled(m_nIMELogChannel, LS_MESSAGE)) {                \
            LoggingSystem_Log(m_nIMELogChannel, LS_MESSAGE, GetIMELogColor(__FUNCTION__),  \
                              "%s:\n", __FUNCTION__);                                      \
        }                                                                                  \
    } while (0)

#define IME_LOG(fmt, ...)                                                                  \
    do {                                                                                   \
        if (LoggingSystem_IsChannelEnabled(m_nIMELogChannel, LS_MESSAGE)) {                \
            LoggingSystem_Log(m_nIMELogChannel, LS_MESSAGE, GetIMELogColor(__FUNCTION__),  \
                              "%s: " fmt "\n", __FUNCTION__, __VA_ARGS__);                 \
        }                                                                                  \
    } while (0)

// client.dll:0xb6ab20 (201 B across 3 chunks: 0xb6ab20 + 0xb6ab3f + 0xb6abda)
void CTextEntry::IME_CreateCompositionString() {
    IME_LOG_FUNC();
    IME_ClearCompositionString();
}

// client.dll:0xb6ade0 (226 B across 3 chunks: 0xb6ade0 + 0xb6adff + 0xb6ae9a)
void CTextEntry::IME_DeleteSelection() {
    IME_LOG_FUNC();
    if (m_nSelStart != -1 && m_nSelEnd != -1) {
        DeleteSelection(true);
    }
}

// client.dll:0xb6b0e0 (205 B across 3 chunks: 0xb6b0e0 + 0xb6b0ff + 0xb6b19a)
uint32_t CTextEntry::IME_GetBeginIndex() {
    IME_LOG_FUNC();
    return m_nSelStart < 0 ? 0 : m_nSelStart;
}

// client.dll:0xb6b1b0 (203 B across 3 chunks: 0xb6b1b0 + 0xb6b1cf + 0xb6b26a)
uint32_t CTextEntry::IME_GetCaretIndex() {
    IME_LOG_FUNC();
    return GetCursorOffset();
}

// client.dll:0xb6b280 (216 B across 3 chunks: 0xb6b280 + 0xb6b29f + 0xb6b33a)
uchar32* CTextEntry::IME_GetCompositionString() {
    IME_LOG_FUNC();
    if (m_vecIMECompositionString.Count() != 0) {
        return m_vecIMECompositionString.Base();
    }
    return nullptr;
}

// client.dll:0xb6b360 (205 B across 3 chunks: 0xb6b360 + 0xb6b37f + 0xb6b41a)
uint32_t CTextEntry::IME_GetEndIndex() {
    IME_LOG_FUNC();
    return m_nSelEnd < 0 ? 0 : m_nSelEnd;
}

// client.dll:0xb6b430 (241 B across 3 chunks: 0xb6b430 + 0xb6b465 + 0xb6b50c)
void CTextEntry::IME_HighlightCompositionStringText(
    uint32_t nPos, uint32_t nLen, IMETextHighlightStyle highlightStyle) {
    IME_LOG("nPos:%d, nLen:%d, highlightStyle:%d", nPos, nLen, highlightStyle);
}

// client.dll:0xb6ba80 (192 B across 3 chunks: 0xb6ba80 + 0xb6ba9f + 0xb6bb3a)
void CTextEntry::IME_RepositionCandidateList(const IMERectF* pRect) {
    IME_LOG_FUNC();
}

// client.dll:0xb6bb40 (192 B across 3 chunks: 0xb6bb40 + 0xb6bb5f + 0xb6bbfa)
void CTextEntry::IME_RepositionInputWindow(const IMERectF* pRect) {
    IME_LOG_FUNC();
}

// client.dll:0xb6bdf0 (207 B across 3 chunks: 0xb6bdf0 + 0xb6be15 + 0xb6beb4)
void CTextEntry::IME_SetCompositionStringPosition(uint32_t nPos) {
    IME_LOG("nPos:%d", nPos);
}

// client.dll:0xb6c280 (257 B across 3 chunks: 0xb6c280 + 0xb6c2a5 + 0xb6c344)
void CTextEntry::IME_SetCursorInCompositionString(uint32_t nPos) {
    IME_LOG("nPos:%d", nPos);
    m_nIMECursorInCompositionString = (int32_t)nPos;
    if (m_nIMECursorInCompositionString < 0) {
        m_nIMECursorInCompositionString = 0;
    } else if (m_nIMECursorInCompositionString > m_vecIMECompositionString.Count()) {
        m_nIMECursorInCompositionString = m_vecIMECompositionString.Count();
    }
}

// client.dll:0xb6c3a0 (224 B across 3 chunks: 0xb6c3a0 + 0xb6c3cd + 0xb6c470)
void CTextEntry::IME_SetSelection(uint32_t nStart, uint32_t nEnd) {
    IME_LOG("nStart:%d, nEnd:%d", nStart, nEnd);
}

// client.dll:0xb6c480 (215 B across 3 chunks: 0xb6c480 + 0xb6c4a6 + 0xb6c545)
void CTextEntry::IME_SetWideCursor(bool bWide) {
    IME_LOG("bWide:%d", bWide);
    m_bIMEWideCursor = bWide;
}

} // namespace panorama
