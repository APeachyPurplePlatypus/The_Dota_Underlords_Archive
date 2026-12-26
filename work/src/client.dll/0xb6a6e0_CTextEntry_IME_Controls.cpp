// src: RTTI (.?AVCTextEntry@panorama@@, .?AVCTextEntryIMEControls@panorama@@, .?AVIIMEUITextField@@ in client.dll);
//      str "panorama::CTextEntry::IME_*" (client.dll:0xcd2590..0xcd2760, 0xcd22e0, 0xda9050);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled,
//      imp:tier0.dll!?LoggingSystem_Log@@YA?AW4LoggingResponse_t@@HW4LoggingSeverity_t@@VColor@@PEBDZZ.
// Reconstructed panorama::CTextEntry IME controls-dispatch methods (client.dll:0xb6a6e0..0xb6c7e7).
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

#define IME_LOG_TEXTLEN(pchText)                                                           \
    do {                                                                                   \
        if (LoggingSystem_IsChannelEnabled(m_nIMELogChannel, LS_MESSAGE)) {                \
            int nLen = 0;                                                                  \
            if (pchText) {                                                                 \
                while ((pchText)[nLen] != 0) {                                             \
                    ++nLen;                                                                \
                }                                                                          \
            }                                                                              \
            LoggingSystem_Log(m_nIMELogChannel, LS_MESSAGE, GetIMELogColor(__FUNCTION__),  \
                              "%s: nLen:%d\n", __FUNCTION__, nLen);                        \
        }                                                                                  \
    } while (0)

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

// src: RTTI (.?AVCTextEntryIMEControls@panorama@@ in client.dll)
class CTextEntryIMEControls : public CPanel2D {
public:
    CPanelPtr<CTextEntry> m_pTextEntry;   // +0x20
    CPanelPtr<CLabel> m_pInputWindow;     // +0x28
    CPanelPtr<CPanel2D> m_pCandidateList; // +0x30
    int32_t m_nPageSize;                  // +0x38
    int32_t m_nSelectedItem;              // +0x3c
    bool m_bShowList;                     // +0x40

    void ClearList();                                // src: client.dll:0xb67580
    void SetInputWindowText(const uchar32* pchText); // src: client.dll:0xb71590
    void SelectItemInList(int32_t nItem);            // src: client.dll:0xb71a10

    void CreateList(int nPageSize, int nListStartsAt1) {
        (void)nListStartsAt1;
        m_nPageSize = nPageSize;
        ClearList();
    }

    void ShowList(bool bShow) {
        m_bShowList = bShow;
        if (m_pCandidateList.Get()) {
            m_pCandidateList.Get()->m_pPanel->SetVisible(m_bShowList);
        }
        if (m_bShowList) {
            SelectItemInList(m_nSelectedItem);
        }
    }
};
static_assert(offsetof(CTextEntryIMEControls, m_pTextEntry) == 0x20, "m_pTextEntry");
static_assert(offsetof(CTextEntryIMEControls, m_pInputWindow) == 0x28, "m_pInputWindow");
static_assert(offsetof(CTextEntryIMEControls, m_pCandidateList) == 0x30, "m_pCandidateList");
static_assert(offsetof(CTextEntryIMEControls, m_nPageSize) == 0x38, "m_nPageSize");
static_assert(offsetof(CTextEntryIMEControls, m_nSelectedItem) == 0x3c, "m_nSelectedItem");
static_assert(offsetof(CTextEntryIMEControls, m_bShowList) == 0x40, "m_bShowList");

static inline IUIInputEngine* UIInputEngine() {
    return UIEngine() ? UIEngine()->UIInputEngine() : nullptr;
}

// client.dll:0xb6a6e0 (377 B across 3 chunks: 0xb6a6e0 + 0xb6a6ff + 0xb6a79a)
void CTextEntry::IME_ClearList() {
    IME_LOG_FUNC();
    if (m_pIMEControls.Get()) {
        m_pIMEControls.Get()->ClearList();
    }
}

// client.dll:0xb6abf0 (493 B across 3 chunks: 0xb6abf0 + 0xb6ac1d + 0xb6acc0)
void CTextEntry::IME_CreateList(int nPageSize, int nListStartsAt1) {
    IME_LOG("nPageSize:%d, nListStartsAt1:%d", nPageSize, nListStartsAt1);
    if (m_pIMEControls.Get() && UIInputEngine()->Unk_40()) {
        m_pIMEControls.Get()->CreateList(nPageSize, nListStartsAt1);
    }
}

// client.dll:0xb6aed0 (521 B across 5 chunks: 0xb6aed0 + 0xb6aee2 + 0xb6af02 + 0xb6afb9 + 0xb6afcf)
void CTextEntry::IME_DisplayInputWindow(const uchar32* pchText, const IMERectF* pRect) {
    (void)pRect;
    IME_LOG_TEXTLEN(pchText);
    if (m_pIMEControls.Get() && UIInputEngine()->Unk_40()) {
        m_pIMEControls.Get()->SetInputWindowText(pchText);
    }
}

// client.dll:0xb6b570 (381 B across 3 chunks: 0xb6b570 + 0xb6b58f + 0xb6b62a)
void CTextEntry::IME_RemoveInputWindow() {
    IME_LOG_FUNC();
    if (m_pIMEControls.Get()) {
        m_pIMEControls.Get()->SetInputWindowText(nullptr);
    }
}

// client.dll:0xb6b6f0 (377 B across 3 chunks: 0xb6b6f0 + 0xb6b70f + 0xb6b7aa)
void CTextEntry::IME_RemoveList() {
    IME_LOG_FUNC();
    if (m_pIMEControls.Get()) {
        m_pIMEControls.Get()->ClearList();
    }
}

// client.dll:0xb6bc00 (474 B)
void CTextEntry::IME_SelectItemInList(int32_t nItem) {
    IME_LOG("nItemToSelect:%d", nItem);
    if (m_pIMEControls.Get() && UIInputEngine()->Unk_40()) {
        m_pIMEControls.Get()->SelectItemInList(nItem);
    }
}

// client.dll:0xb6c560 (647 B)
void CTextEntry::IME_ShowList(bool bShow) {
    IME_LOG("bShow:%d", bShow);
    if (m_pIMEControls.Get() && UIInputEngine()->Unk_40()) {
        m_pIMEControls.Get()->ShowList(bShow);
    }
}

} // namespace panorama
