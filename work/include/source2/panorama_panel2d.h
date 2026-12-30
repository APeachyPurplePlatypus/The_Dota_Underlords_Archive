#pragma once
// src: RTTI (.?AVIUIPanelClient@panorama@@, .?AVCPanel2D@panorama@@, .?AVIUIScrollBar@panorama@@,
//      .?AVCBaseScrollBar@panorama@@, .?AVCScrollBar@panorama@@, .?AVCHorizontalScrollBar@panorama@@,
//      .?AVCVerticalScrollBar@panorama@@, .?AVITextInputControl@panorama@@, .?AVCTextEntry@panorama@@,
//      .?AVILocalizationStringSizeResolver@panorama@@, .?AVCLabel@panorama@@ in client.dll)
// Source 2 Panorama widget classes (CScrollBar / CTextEntry / CLabel / CImagePanel / CGrid ...) on top of the
// canonical panorama/panel2d.h; owner since 2026-11-28: i10.
// shared across 0xaf6260_CPanel2D_StraightLine.cpp, 0xaf9e70_CScrollBar_Panorama.cpp,
// 0xaf9d00_CPanel2D_Tooltips.cpp, and 0xb66f80_CTextEntry_Panorama.cpp.

#include <stddef.h>
#include <stdint.h>

#include "panorama_event.h"
#include "panorama/panel2d.h"
#include "panorama/scroll_bar.h"
#include "panorama/iuiinputengine.h"
#include "panorama/iuiimagemanager.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

// panorama::CPanoramaSymbol: panorama/panorama_types.h.  IUIEngine / IUIPanel / IUIPanelClient / CPanel2D: canonical
// full-vtable declarations in panorama/iuiengine.h, panorama/iuipanel.h, panorama/panel2d.h (i10, 2026-11-28).

class CUtlBuffer; // tier1/utlbuffer.h

namespace panorama {

struct PanelVec3_t {
    float x;
    float y;
    float z;
};
static_assert(sizeof(PanelVec3_t) == 12, "PanelVec3_t size");

struct MouseData_t {
    uint32_t m_nEventType;
    int32_t m_nButton;
    // The rest is read by CGrid::OnMouseWheel (client.dll:0xb9e9b0). guess: names
    uint32_t m_unModifiers;        // +0x08 bits 0x03: a left / right modifier pair, as in KeyData_t::m_unModifiers
    uint8_t m_nRepeats;            // +0x0c
    int32_t m_nDelta;              // +0x10 wheel direction by its sign
};
static_assert(offsetof(MouseData_t, m_nDelta) == 0x10, "MouseData_t::m_nDelta offset");

struct KeyData_t {
    uint32_t m_nEventType;         // +0x00
    int32_t m_nKeyCode;            // +0x04 guess: name (public SDK ButtonCode_t value, escape = 70: client.dll:0x1ad3d0, 0x1bd6c0; converted at 0xb82ecc)
    uint8_t m_nRepeats;            // +0x08 guess: name (key repeat count read in CHTML::OnKeyDown client.dll:0xb82828, same as MouseData_t::m_nRepeats)
    bool m_bFromHTML;              // +0x09
    uint32_t m_unCode;             // +0x0c
    uint32_t m_unModifiers;        // +0x10 left/right pairs: 0x03, 0x0c, 0x30 (client.dll:0xb82e9e)

    // guess: names. The three tests are made one by one in CTextEntry::OnKeyDown (client.dll:0xb6dc79).
    bool IsControlDown() const { return (m_unModifiers & 0x01) || (m_unModifiers & 0x02); }
    bool IsAltDown() const { return (m_unModifiers & 0x04) || (m_unModifiers & 0x08); }
    bool IsShiftDown() const { return (m_unModifiers & 0x10) || (m_unModifiers & 0x20); }
};
static_assert(offsetof(KeyData_t, m_nKeyCode) == 0x04, "KeyData_t::m_nKeyCode offset");
static_assert(offsetof(KeyData_t, m_unCode) == 0x0c, "KeyData_t::m_unCode offset");

struct GamePadData_t {
    uint32_t m_nEventType; // +0x00 guess: name (same place as in KeyData_t)
    int32_t m_eCode;       // +0x04 guess: name (button code; CGrid::OnGamePadDown client.dll:0xb9dc30)
    uint32_t m_nRepeats;   // +0x08 guess: name
    uint32_t m_unValue;    // +0x0c guess: name
    float m_flAnalogX;     // +0x10 guess: name (client.dll:0xafb8a0)
    float m_flAnalogY;     // +0x14 guess: name (client.dll:0xafb8a0)
};
static_assert(offsetof(GamePadData_t, m_flAnalogX) == 0x10, "GamePadData_t::m_flAnalogX offset");

class ILocalizedVar {
public:
    virtual const char* GetString() const; // slot 0 (+0x00)
};

// src: RTTI (.?AVILocalizationStringSizeResolver@panorama@@)
class ILocalizationStringSizeResolver {
public:
    virtual void v00();
};

// src: RTTI (.?AVCLabel@panorama@@, sizeof 0x108)
// guess: names. The text of a label (client.dll:0xb0b6c0, 0xb0d770).
class ILabelTextBuffer {
public:
    virtual void v00() = 0;
    virtual uint32_t GetCharCount() = 0; // slot 1 (+0x08) guess: name; client.dll:0xb0e2d0 limits the cursor with it
    virtual void v02() = 0;
    virtual const char* GetText() = 0; // slot 3 (+0x18)
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void AppendText(const char* pchText) = 0;  // slot 6 (+0x30) guess: name; client.dll:0xb0a049
    virtual void Release() = 0;                        // slot 7 (+0x38) guess: name; client.dll:0xb09a16, 0xb09fd1
    virtual void v08() = 0;
    virtual const IUIPanel* GetOwnerPanel() = 0;       // slot 9 (+0x48) guess: name; client.dll:0xb09fa9
};

// Holds a text of a label that is shared with the localization system, or a copy that only the label has.
// src: client.dll:0xb13030 needs both members in one object to match; the pairs are at CLabel +0x78 and +0x88. guess: names
struct LabelTextBufferRef_t {
    bool m_bOwned;               // +0x00 the text is a copy of this label's own (client.dll:0xb09f7b)
    ILabelTextBuffer* m_pBuffer; // +0x08

    ILabelTextBuffer* operator->() const { return m_pBuffer; }
    void Clear() {
        if (m_pBuffer) {
            m_pBuffer->Release();
            m_pBuffer = nullptr;
        }
    }
    void SetShared(ILabelTextBuffer* pBuffer) {
        if (m_pBuffer != pBuffer) {
            if (m_pBuffer)
                m_pBuffer->Release();
            m_bOwned = false;
            m_pBuffer = pBuffer;
        }
    }
};
static_assert(sizeof(LabelTextBufferRef_t) == 0x10, "LabelTextBufferRef_t size");

// One line box of a text range, in the coordinates of the text. src: client.dll:0xb0b3c0. guess: names
struct LabelRangeRect_t {
    float m_flLeft;   // +0x00
    float m_flTop;    // +0x04
    float m_flRight;  // +0x08
    float m_flBottom; // +0x0c

    bool Contains(float x, float y) const { return x >= m_flLeft && x <= m_flRight && y >= m_flTop && y <= m_flBottom; }
};

// 4-byte RGBA colour for LabelTextRange_t (+0x44, avoids colliding with global Color redefinitions across entity headers).
struct LabelColor_t {
    uint8_t m_rgba[4];
    LabelColor_t() { *((int*)this) = 0; }
    LabelColor_t(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
        m_rgba[0] = r;
        m_rgba[1] = g;
        m_rgba[2] = b;
        m_rgba[3] = a;
    }
};
static_assert(sizeof(LabelColor_t) == 4, "LabelColor_t size");

extern LabelColor_t g_DefaultTextRangeColor; // client.dll:0x104ba70 (127, 127, 127, 0); guess: name

// A range of the text with its own style, link or mouse state; the label markup parser client.dll:0xb10d10 fills it, the
// destructor is expanded in client.dll:0xb10670. guess: names
struct LabelTextRange_t {
    int32_t m_nStart;                       // +0x00 client.dll:0xb12c60
    int32_t m_nEnd;                         // +0x04 last character; -1 while the range is open
    uint32_t m_unColor;                     // +0x08 client.dll:0xb12e43
    CUtlVector<CPanoramaSymbol> m_vecClasses; // +0x10
    int32_t m_nLinkEvent;                   // +0x28 index into CLabel::m_pvecLinkEvents, -1 for none (client.dll:0xb1272c)
    int32_t m_nMouseOverEvent;              // +0x2c
    int32_t m_nMouseOutEvent;               // +0x30 client.dll:0xb0b386
    int32_t m_nContextMenuEvent;            // +0x34
    IUIPanelStyle* m_pStyle;                // +0x38 client.dll:0xb107f7
    uint32_t m_unFlags;                     // +0x40 bit 0: the mouse is over it
    LabelColor_t m_ColorHover;              // +0x44 client.dll:0xb0cc14 (initialized from 0x104ba70)
    CUtlString m_strInlinePanelID;          // +0x48 child panel shown in the text (client.dll:0xb10818)
    bool m_bOwnsInlinePanel;                // +0x50 made from the markup, so the label deletes it
    CUtlVector<LabelRangeRect_t> m_vecRects; // +0x58

    LabelTextRange_t() {
        m_nStart = -1;
        m_nEnd = -1;
        m_unColor = 0;
        m_nLinkEvent = -1;
        m_nMouseOverEvent = -1;
        m_nMouseOutEvent = -1;
        m_nContextMenuEvent = -1;
        m_pStyle = nullptr;
        m_unFlags = 0;
        m_ColorHover = g_DefaultTextRangeColor;
        m_bOwnsInlinePanel = false;
    }

    LabelTextRange_t& operator=(const LabelTextRange_t& rhs) {
        m_nStart = rhs.m_nStart;
        m_nEnd = rhs.m_nEnd;
        m_unColor = rhs.m_unColor;
        m_vecClasses.RemoveAll();
        m_vecClasses.AddVectorToTail(rhs.m_vecClasses);
        m_nLinkEvent = rhs.m_nLinkEvent;
        m_unFlags = rhs.m_unFlags;
        m_ColorHover = rhs.m_ColorHover;
        m_strInlinePanelID = rhs.m_strInlinePanelID;
        m_bOwnsInlinePanel = rhs.m_bOwnsInlinePanel;
        if (m_pStyle) {
            UIEngine()->FreePanelStyle(m_pStyle);
            m_pStyle = nullptr;
        }
        m_vecRects.RemoveAll();
        return *this;
    }
};
static_assert(offsetof(LabelTextRange_t, m_unFlags) == 0x40, "LabelTextRange_t::m_unFlags offset");
static_assert(sizeof(LabelTextRange_t) == 0x70, "LabelTextRange_t size");

// src: guess - the layout returns 28-byte records for a selection (client.dll:0xb0efb2, 0xb0f0a0).
struct LabelSelectionRect_t {
    LabelRangeRect_t m_bounds;
    uint32_t m_layoutData[3]; // The label only translates and paints the bounds.
};
static_assert(sizeof(LabelSelectionRect_t) == 0x1c, "Selection rectangle stride");

class CLabel : public CPanel2D, public ILocalizationStringSizeResolver {
public:
    // guess: member names
    bool m_bTextChanged;             // +0x28 set whenever the text is replaced or extended (client.dll:0xb0a05f)
    float m_flContentWidth, m_flContentHeight; // +0x2c, +0x30 client.dll:0xb0d473
    float m_flUIScaleX, m_flUIScaleY;       // +0x34, +0x38 client.dll:0xb0d48e
    bool m_bMouseDown;               // +0x3c the left button went down on the label (client.dll:0xb0e2fc)
    float m_flMouseX;                // +0x40 last mouse position, in the coordinates of the text (client.dll:0xb0b3ea)
    float m_flMouseY;                // +0x44
    bool m_bSelectionDirty;          // +0x48 (client.dll:0xb0d770)
    int32_t m_nSelectionStart;       // +0x4c
    int32_t m_nSelectionEnd;         // +0x50, -1 for no selection
    CUtlVector<LabelSelectionRect_t> m_vecSelectionRects; // +0x58 client.dll:0xb0efa3
    bool m_bUnk70;                   // +0x70 client.dll:0xb0ca23
    bool m_bAllowTextSelection;      // +0x71 str "allowtextselection" (client.dll:0xb0a080)
    LabelTextBufferRef_t m_Text;     // +0x78 the text without markup (client.dll:0xb0b6c0, 0xb0d770)
    LabelTextBufferRef_t m_HTML;     // +0x88 the text with markup, for the text type 3
    int32_t m_nMaxTextLength;        // +0x98 client.dll:0xb12c50
    int32_t m_eTextLimitMode;        // +0x9c
    CUtlVector<LabelTextRange_t> m_vecRanges;     // +0xa0
    CUtlVector<CUtlString>* m_pvecLinkEvents;        // +0xb8 values of the attribute "href" (client.dll:0xb123c1)
    CUtlVector<CUtlString>* m_pvecMouseOverEvents;   // +0xc0 "onmouseover"
    CUtlVector<CUtlString>* m_pvecMouseOutEvents;    // +0xc8 "onmouseout"
    CUtlVector<CUtlString>* m_pvecContextMenuEvents; // +0xd0 "oncontextmenu"
    LabelTextRange_t* m_pHoverRange; // +0xd8
    LabelTextRange_t* m_pMouseDownRange; // +0xe0 the hover range at the time of a mouse button down (client.dll:0xb0e2e4)
    int32_t m_nUnkE8;                // +0xe8
    int32_t m_eTextType;             // +0xec
    float m_flLayoutWidth;           // +0xf0 size the text layout was made for (client.dll:0xb0a840)
    float m_flLayoutHeight;          // +0xf4
    IUITextLayout* m_pTextLayout;    // +0xf8
    uint32_t m_nUnk100;              // +0x100
    float m_flShrinkLimit;           // +0x104 used with the text overflow mode 2 (client.dll:0xb0a974)

#ifndef PANORAMA_GAME_INLINE_NEW // as in CPanel2D; expanded in game code: client.dll:0x206d74
    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0
#endif

    CLabel(CPanel2D* pParent, const char* pszID); // src: client.dll:0xb09470

    CLabel* Clone();

    // Takes the class "ProbablyUnlocalizedText" away again. src: client.dll:0xb10b30; guess: name
    void ClearProbablyUnlocalizedClass();
    // src: client.dll:0xb13320 (non-virtual; tail-calls client.dll:0xb13030 with a fourth argument true). guess: name; p7
    void SetTextWithType(const char* pchText, int32_t eTextType);
    void SetTextLimit(int32_t eLimitMode, int32_t nMaxLength); // src: client.dll:0xb12c50 (stores +0x9c, +0x98). guess: names
    // Gives a range of characters of the text a style class. src: client.dll:0xb12c60. guess: names
    void AddTextClassRange(int32_t nStart, int32_t nEnd, const CPanoramaSymbol& symClass);

    // Own virtual slots 79..83 (client.dll CLabel vtable 0xcc0520, 84 slots; research map "CLabel own slots"); p1.
    virtual void GetDebugPropertyInfo(CUtlVector<DebugPropertyOutput_t*>* pvecProperties) override; // slot 69: client.dll:0xb0b6c0
    virtual void SetText(const char* pchText, int32_t eTextType); // slot 79 (+0x278) [M] stores the type at +0xec
    // slot 80 (+0x280) guess: name; calls slot 79 when the text layout (+0x80) is null. The debugger console adds its lines
    // with it (client.dll:0xb042b0, type 0).
    virtual void AppendText(const char* pchText, int32_t eTextType);
    virtual const char* GetText();                                // slot 81 (+0x288) guess: name (forwards to the text layout's slot 3; client 0x115420 takes the string length of the result)
    void CopySelectionToClipboard();                              // src: client.dll:0xb0a7c0
    CUtlString GetTextRange(int32_t nStart, int32_t nEnd);        // src: client.dll:0xb0b9c0
    CUtlString GetSelectedText() { // guess: name; inline in client.dll:0xb0a7c0
        if (m_nSelectionEnd == -1)
            return CUtlString("");
        return GetTextRange(m_nSelectionStart, m_nSelectionEnd);
    }
    // guess: names; both inline in client.dll:0xb09f30. Text type 0 is the type the label has.
    bool IsHTML(int32_t eTextType) const {
        if (eTextType == 0)
            return m_eTextType == 3;
        return eTextType == 3;
    }
    ILabelTextBuffer* GetWritableBuffer(int32_t eTextType);
    bool OnSelectionMenu(const CPanelPtr<IUIPanel>& panel); // src: guess - client.dll:0xb0d5c0, "#UI_Paste_Selection"
    bool OnFindLongestStringForLocVariable(const CPanelPtr<IUIPanel>& panel); // src: guess - client.dll:0xb0d6c0
    bool OnMouseLeft();                                           // src: client.dll:0xb0b360
    bool FireRangeEvent(CUtlVector<CUtlString>* pvecEvents, int nEvent); // src: client.dll:0xb0c8b0 str "event:", "javascript:"
    // Range under the last mouse position, or -1; inline in client.dll:0xb0b3c0. guess: name
    int FindRangeAtPoint(float x, float y) const {
        for (int i = 0; i < m_vecRanges.Count(); ++i) {
            const LabelTextRange_t& range = m_vecRanges[i];
            for (int j = 0; j < range.m_vecRects.Count(); ++j) {
                if (range.m_vecRects[j].Contains(x, y))
                    return i;
            }
        }
        return -1;
    }
    virtual bool GetContextUIBounds(float* px, float* py, float* pflWidth, float* pflHeight) override; // slot 58: client.dll:0xb0b3c0
    virtual void InitClonedPanel(CPanel2D* pOther) override;                                           // slot 76: client.dll:0xb0ca00
    virtual bool OnMouseButtonDown(const MouseData_t& code) override;                   // slot 14: client.dll:0xb0e2d0
    virtual bool OnMouseButtonUp(const MouseData_t& code) override;                     // slot 15: client.dll:0xb0e4c0
    virtual void OnMouseMove(float x, float y) override;                                // slot 19: client.dll:0xb0e9d0
    void SetTextInternal(const char* pchText, int32_t eTextType, bool bUnk3);           // src: client.dll:0xb13030 guess: name
    bool OnTextBufferChanged(const CPanelPtr<IUIPanel>& pPanel, ILabelTextBuffer* pBuffer, int nFirstChanged); // src: client.dll:0xb0e260
    // Each stores the value of one attribute of a tag and returns its index, or -1 without the attribute.
    int ParseMouseOutAttribute(const char* pchTag);                                    // src: client.dll:0xb0fe60
    int ParseMouseOverAttribute(const char* pchTag);                                   // src: client.dll:0xb0ff80
    int ParseEventAttribute(const char* pchTag, const char* pchAttribute, CUtlVector<CUtlString>** ppvecEvents); // src: client.dll:0xb100a0
    void ClearRanges();                                                                // src: client.dll:0xb107c0
    void ParseMarkup(const char* pchText, bool bAppend, bool bUnk3);                   // src: client.dll:0xb10d10
    void OnRangeStyleChanged();                                   // src: client.dll:0xb13330
    ILabelTextBuffer* FindString(const char* pchText, int nMaxLength, int eLimitMode, int eTextType, bool bUnk5); // src: client.dll:0xb0b840
    IUITextLayout* GetTextLayout();                               // src: client.dll:0xb0a840
    IUITextLayout* CreateTextLayout(float flWidth, float flHeight, int nUnk3, void* pUnk4, float flShrinkLimit); // src: client.dll:0xb0acc0
    virtual bool Unk_82();                                        // slot 82 (+0x290) [L] returns false (placeholder)
    virtual void Unk_83(const char* pchText);                     // slot 83 (+0x298) [L] SetText(pchText, current type == 3 ? 3 : 2) (placeholder)
};
static_assert(offsetof(CLabel, m_vecSelectionRects) == 0x58, "CLabel selection rectangles");
static_assert(offsetof(CLabel, m_Text) == 0x78, "CLabel::m_Text offset");
static_assert(offsetof(CLabel, m_vecRanges) == 0xa0, "CLabel::m_vecRanges offset");
static_assert(offsetof(CLabel, m_pHoverRange) == 0xd8, "CLabel::m_pHoverRange offset");
static_assert(offsetof(CLabel, m_pTextLayout) == 0xf8, "CLabel::m_pTextLayout offset");
static_assert(sizeof(CLabel) == 0x108, "CLabel size");

// src: RTTI (.?AVITextInputControl@panorama@@)
class CTextInputDaisyWheel;

class ITextInputControl {
public:
    ~ITextInputControl() {} // src: client.dll:0xb66858 (resets sub-vtable to 0xcd1928 in ~CTextEntry)
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04();
    virtual uint32_t GetCursorOffset(); // slot 5 (+0x28) guess: name; CTextEntry::IME_GetCaretIndex (client.dll:0xb6b1b0) returns it (xp2)
    virtual uint32_t GetCharCount(); // slot 6 (+0x30) guess: name; client.dll:0xb05a10 puts the cursor there after SetText
    virtual const char* GetText();   // slot 7 (+0x38) guess: name; client.dll:0xb05440 tests the text of the search entry
    virtual void v08();
    virtual void InsertCharacter(const uint32_t* pChar); // slot 9 (+0x48)
    virtual void InsertCharacters(const uint32_t* pchText, size_t nCount); // slot 10 (+0x50) guess: name; the paste command (client.dll:0xb6cbc0) calls it
    virtual IUIPanelClient* GetPanel(); // slot 11 (+0x58) guess: name; client.dll:0xbba550 dispatches TextInputFinished to it
    virtual void SetTextInputHandler(CTextInputDaisyWheel* pHandler); // slot 12 (+0x60) guess: name; client.dll:0xbb3c70 gives it the new handler
};

} // namespace panorama

// ---- IME text-field interface (global namespace: RTTI .?AVIIMEUITextField@@, .?AVIIMEUIObject@@) ----
// src: RTTI base list of panorama::CTextEntry (CPanel2D, ITextInputControl +0x20, IIMEUITextField +0x28, IIMEUIObject);
//      vtable client.dll:0xcd1ca0 (29 slots); slots 3..27 named and typed by mac552 __PRETTY_FUNCTION__ strings
//      ("virtual void panorama::CTextEntry::IME_SetSelection(uint32, uint32)" ...), order = the Windows vtable. (xp2)
typedef uint32_t uchar32; // public tier0 basetypes name (mac552 signatures spell the parameter `const uchar32 *`)
struct IMERectF;          // src: mac552 signature "IME_RepositionInputWindow(const IMERectF *)"; never read by the game module
enum IMETextHighlightStyle : int32_t; // src: mac552 signature of IME_HighlightCompositionStringText; values unknown

class IIMEUIObject {
public:
    virtual int32_t IME_GetObjectType() = 0; // slot 0 guess: name; CTextEntry returns 1 (client.dll:0x8a580)
};

class IIMEUITextField : public IIMEUIObject {
public:
    virtual void IME_SetLogChannel(int32_t nChannel) = 0;   // slot 1 guess: name; stores the logging channel every IME_ method tests (client.dll:0xb6c390)
    virtual bool IME_IsInputEnabled() = 0;                  // slot 2 guess: name; client.dll:0xb6b530 returns IUIInputEngine slot 40
    virtual uchar32* IME_GetCompositionString() = 0;                                                    // slot 3
    virtual void IME_CreateCompositionString() = 0;                                                     // slot 4
    virtual void IME_ClearCompositionString() = 0;                                                      // slot 5
    virtual void IME_CommitCompositionString(const uchar32* pchText) = 0;                               // slot 6
    virtual void IME_SetCompositionStringText(const uchar32* pchText) = 0;                              // slot 7
    virtual void IME_SetCompositionStringPosition(uint32_t nPos) = 0;                                   // slot 8
    virtual void IME_SetCursorInCompositionString(uint32_t nPos) = 0;                                   // slot 9
    virtual uint32_t IME_GetCaretIndex() = 0;                                                           // slot 10
    virtual uint32_t IME_GetBeginIndex() = 0;                                                           // slot 11
    virtual uint32_t IME_GetEndIndex() = 0;                                                             // slot 12
    virtual void IME_ReplaceCharacters(const uchar32* pchText, uint32_t nStart, uint32_t nEnd) = 0;     // slot 13
    virtual void IME_SetSelection(uint32_t nStart, uint32_t nEnd) = 0;                                  // slot 14
    virtual void IME_SetWideCursor(bool bWide) = 0;                                                     // slot 15
    virtual void IME_HighlightCompositionStringText(uint32_t nPos, uint32_t nLen, IMETextHighlightStyle highlightStyle) = 0; // slot 16
    virtual void IME_DeleteSelection() = 0;                                                             // slot 17
    virtual void IME_RemoveInputWindow() = 0;                                                           // slot 18
    virtual void IME_DisplayInputWindow(const uchar32* pchText, const IMERectF* pRect) = 0;             // slot 19
    virtual void IME_RepositionInputWindow(const IMERectF* pRect) = 0;                                  // slot 20
    virtual void IME_CreateList(int nPageSize, int nListStartsAt1) = 0;                                 // slot 21
    virtual void IME_RemoveList() = 0;                                                                  // slot 22
    virtual void IME_ClearList() = 0;                                                                   // slot 23
    virtual void IME_ShowList(bool bShow) = 0;                                                          // slot 24
    virtual void IME_RepositionCandidateList(const IMERectF* pRect) = 0;                                // slot 25
    virtual void IME_SelectItemInList(int32_t nItem) = 0;                                               // slot 26
    virtual void IME_AddToList(const uchar32* pchText) = 0;                                             // slot 27
    virtual void IME_SetReadingStringVertical(bool bVertical) = 0; // slot 28 guess: name; stores one bool (client.dll:0xb6bde0)
};

namespace panorama {

// A delegate the engine calls once after a delay. guess: names; the constructor client.dll:0xb63a70 takes the delegate.
// Its Cancel and IsScheduled are recorded as CUIScheduledEventHandle (panorama_style_helpers_p20.h).
class CUIScheduledDel {
public:
    ~CUIScheduledDel();            // src: client.dll:0xb63aa0 (called at 0xb665c0)
    void Schedule(double flDelay); // src: client.dll:0xb63b30

    double m_flTime;                    // +0x00
    int32_t m_nScheduledID;             // +0x08 -1 while nothing is scheduled
    CUtlAbstractDelegate m_del;         // +0x10
};
static_assert(sizeof(CUIScheduledDel) == 0x20, "CUIScheduledDel size");

class CTextEntryIMEControls; // src: mac552 typeinfo N8panorama21CTextEntryIMEControlsE (candidate list / input window panel)

// src: client.dll:0xbb3ed0 (BSetProperty strings), 0xb666a9..0xb6670a (~CTextEntry destroys 6 CUtlStrings), 0xb6fa40.
struct TextInputHandlerSettings_t {
    bool m_bCancellable;             // +0x00 str "textinputcancellable" (client.dll:0xbb3fcd)
    bool m_bHideSuggestions;         // +0x01 str "textinputhidesuggestions" (client.dll:0xbb4025)
    bool m_bDoubleSpace;             // +0x02 str "textinputdoublespace" (client.dll:0xbb4052)
    bool m_bAutoCaps;                // +0x03 str "textinputautocaps" (client.dll:0xbb4038)
    CUtlString m_strTextInputID;     // +0x08 str "textinputid" (client.dll:0xbb3fa3)
    CUtlString m_strTextInputClass;  // +0x10 str "textinputclass" (client.dll:0xbb3ffb)
    CUtlString m_strDoneAction;      // +0x18 str "textinputdoneactionstring" (client.dll:0xbb3fdf)
    CUtlString m_strExtraLabel;      // +0x20 guess: name; destroyed in ~CTextEntry (client.dll:0xb666dc)
    CUtlString m_strHeaderLabel;     // +0x28 str "headerlabel" (client.dll:0xbb4084)
    CUtlString m_strHeaderDetail;    // +0x30 str "headerdetaillabel" (client.dll:0xbb409d)
    int32_t m_eInputMode;            // +0x38 str "textinputmode" (client.dll:0xbb4074)
    uint8_t m_Opaque3c[0x04];        // +0x3c // RULE-EXCEPTION: filler-member, settings not used here
};
static_assert(offsetof(TextInputHandlerSettings_t, m_strTextInputID) == 0x08, "TextInputHandlerSettings_t::m_strTextInputID");
static_assert(offsetof(TextInputHandlerSettings_t, m_eInputMode) == 0x38, "TextInputHandlerSettings_t::m_eInputMode");
static_assert(sizeof(TextInputHandlerSettings_t) == 0x40, "TextInputHandlerSettings_t size");

// src: RTTI (.?AVCTextEntry@panorama@@: CPanel2D + ITextInputControl at +0x20 + IIMEUITextField at +0x28)
class CTextEntry : public CPanel2D, public ITextInputControl, public IIMEUITextField {
public:
    virtual ~CTextEntry() override; // src: client.dll:0xb66270 (1541 B, 5 chunks)
    uint8_t m_OpaqueEntryHead[0x10]; // +0x30..+0x40 // RULE-EXCEPTION: filler-member, opaque CTextEntry state before m_bUndoEnabled (+0x40)
    bool m_bUndoEnabled;             // +0x40
    bool m_bDirtyFlag41;             // +0x41
    uint8_t m_OpaqueEntryMid1[0x0a]; // +0x42..+0x4c // RULE-EXCEPTION: filler-member, opaque CTextEntry state before m_bDirtyFlag4C (+0x4c)
    bool m_bDirtyFlag4C;             // +0x4c
    uint8_t m_OpaqueEntryMid2[0x02]; // +0x4d..+0x4f // RULE-EXCEPTION: filler-member, opaque CTextEntry flags before m_bActivateOnClick (+0x4f)
    bool m_bActivateOnClick;         // +0x4f guess: name; a left click sends Activated and selects no text
    bool m_bReadOnly;                // +0x50
    bool m_bMultiline;               // +0x51 the enter key adds a line break
    uint8_t m_OpaqueEntryMid3[0x0e]; // +0x52..+0x60 // RULE-EXCEPTION: filler-member, opaque CTextEntry state before m_vecText (+0x60)
    CUtlVector<uchar32> m_vecText;   // +0x60 the characters and a closing zero
    CUtlVector<uint32_t> m_vecDisplayText; // +0x78 src: client.dll:0xb66792; guess: name
    CUtlString m_strInitialText;     // +0x90 src: client.dll:0xb66781, 0xb670f8 str "text"; guess: name
    bool m_bTextChanged;             // +0x98
    int32_t m_nMaxChars;             // +0x9c
    int32_t m_nCursorPos;            // +0xa0
    float m_flCursorX;               // +0xa4 place and height of the cursor in the text layout
    float m_flCursorY;               // +0xa8
    float m_flCursorHeight;          // +0xac
    bool m_bMouseSelecting;          // +0xb0 guess: name; cleared when the left button goes up
    bool m_bDirtyFlagB1;             // +0xb1
    uint8_t m_OpaqueEntryMid6[0x02]; // +0xb2..+0xb4 // RULE-EXCEPTION: filler-member, opaque CTextEntry state before m_nSelStart (+0xb4)
    int32_t m_nSelStart;             // +0xb4
    int32_t m_nSelEnd;               // +0xb8
    uint8_t m_OpaqueEntryMid7[0x10]; // +0xbc..+0xcc // RULE-EXCEPTION: filler-member, opaque CTextEntry state before m_flScrollX (+0xcc)
    float m_flScrollX;               // +0xcc
    CPanelPtr<CTextInputDaisyWheel> m_hTextInputHandler; // +0xd0 the daisy wheel while it is open
    CUtlVector<uint32_t> m_vecHighlights; // +0xd8 src: client.dll:0xb6670f; guess: name
    TextInputHandlerSettings_t m_TextInputSettings; // +0xf0
    CUtlVector<uchar32*> m_vecUndo;  // +0x130 earlier texts, newest last; at most 64
    CUtlVector<uchar32*> m_vecRedo;  // +0x148 the texts taken back by Undo, newest last
    double m_flLastChangeTime;       // +0x160
    bool m_bRaiseChangeEvents;       // +0x168
    int32_t m_eInputMode;            // +0x16c 2 (password entry): words are not told apart
    bool m_bAllowCopyPaste;          // +0x170 src: client.dll:0xb663c9, 0xb672ec; guess: name
    bool m_bCapsLockWarning;         // +0x171 the panel gets the class CapsLock while the lock is on
    CUIScheduledDel m_ScheduledCapsLockCheck; // +0x178
    CLabel* m_pPlaceholderLabel;     // +0x198 src: client.dll:0xb67346 str "PlaceholderText"; guess: name
    CPanelPtr<CPanel2D> m_hAutoComplete; // +0x1a0 src: client.dll:0xb663f9; guess: name
    // IME state (xp2): every member below is read or written by an IME_ method; names are guesses except where an
    // IME log format names the value.
    bool m_bIMEWideCursor;                           // +0x1a8 IME_SetWideCursor(bWide) stores it
    CUtlVector<uchar32> m_vecIMECompositionString;   // +0x1b0 IME_GetCompositionString returns Base() when Count() != 0
    int32_t m_nIMECursorInCompositionString;         // +0x1c8 IME_SetCursorInCompositionString, clamped to the string length
    int32_t m_nIMECompositionStart;                  // +0x1cc guess
    int32_t m_nIMECompositionEnd;                    // +0x1d0 guess
    bool m_bIMEReadingStringVertical;                // +0x1d4 guess: slot 28 stores it
    CPanelPtr<CTextEntryIMEControls> m_pIMEControls; // +0x1d8 guess: name; "TextEntryIMEControls" panel
    int32_t m_nIMELogChannel;                        // +0x1e0 guess: name; LoggingSystem channel of the IME trace

    // IIMEUIObject / IIMEUITextField slots 0..2 and 28 (names are the interface guesses).
    int32_t IME_GetObjectType() override;                  // src: client.dll:0x8a580 (shared `return 1` stub)
    void IME_SetLogChannel(int32_t nChannel) override;     // src: client.dll:0xb6c390
    bool IME_IsInputEnabled() override;                    // src: client.dll:0xb6b530 (the body recorded as GetFontMetric below)
    void IME_SetReadingStringVertical(bool bVertical) override; // src: client.dll:0xb6bde0

    // IIMEUITextField overrides present in the module with their mac552 signatures (slots 3..27).
    uchar32* IME_GetCompositionString() override;                                       // src: client.dll:0xb6b280
    void IME_CreateCompositionString() override;                                        // src: client.dll:0xb6ab20
    void IME_ClearCompositionString() override;                                         // src: client.dll:0xb6a450
    void IME_CommitCompositionString(const uchar32* pchText) override;                  // src: client.dll:0xb6a860
    void IME_SetCompositionStringText(const uchar32* pchText) override;                 // src: client.dll:0xb6bec0
    void IME_SetCompositionStringPosition(uint32_t nPos) override;                      // src: client.dll:0xb6bdf0
    void IME_SetCursorInCompositionString(uint32_t nPos) override;                      // src: client.dll:0xb6c280
    uint32_t IME_GetCaretIndex() override;                                              // src: client.dll:0xb6b1b0
    uint32_t IME_GetBeginIndex() override;                                              // src: client.dll:0xb6b0e0
    uint32_t IME_GetEndIndex() override;                                                // src: client.dll:0xb6b360
    void IME_ReplaceCharacters(const uchar32* pchText, uint32_t nStart, uint32_t nEnd) override; // src: client.dll:0xb6b870
    void IME_SetSelection(uint32_t nStart, uint32_t nEnd) override;                     // src: client.dll:0xb6c3a0
    void IME_SetWideCursor(bool bWide) override;                                        // src: client.dll:0xb6c480
    void IME_HighlightCompositionStringText(uint32_t nPos, uint32_t nLen, IMETextHighlightStyle highlightStyle) override; // src: client.dll:0xb6b430
    void IME_DeleteSelection() override;                                                // src: client.dll:0xb6ade0
    void IME_RemoveInputWindow() override;                                              // src: client.dll:0xb6b570
    void IME_DisplayInputWindow(const uchar32* pchText, const IMERectF* pRect) override; // src: client.dll:0xb6aed0
    void IME_RepositionInputWindow(const IMERectF* pRect) override;                     // src: client.dll:0xb6bb40
    void IME_CreateList(int nPageSize, int nListStartsAt1) override;                    // src: client.dll:0xb6abf0
    void IME_RemoveList() override;                                                     // src: client.dll:0xb6b6f0
    void IME_ClearList() override;                                                      // src: client.dll:0xb6a6e0
    void IME_ShowList(bool bShow) override;                                             // src: client.dll:0xb6c560
    void IME_RepositionCandidateList(const IMERectF* pRect) override;                   // src: client.dll:0xb6ba80
    void IME_SelectItemInList(int32_t nItem) override;                                  // src: client.dll:0xb6bc00
    void IME_AddToList(const uchar32* pchText) override;                                // src: client.dll:0xb6a160

    // ITextInputControl overrides
    void InsertCharacters(const uint32_t* pchText, size_t nCount) override; // src: client.dll:0xb6c800

    // Text editing (guess: names).
    void DeleteSelection(bool bSkipUndo);     // src: client.dll:0xb69b00 (IME_DeleteSelection passes true)
    void RemoveCharacter(int32_t nIndex);     // src: client.dll:0xb713b0
    void SelectAll();                         // src: client.dll:0xb71430
    void ClearSelection();                    // inline, 0xb6d570_CTextEntry_CursorSelection.cpp
    void SetMaxChars(int32_t nMaxChars);      // src: client.dll:0xb714a0
    void SaveUndoText();                      // src: client.dll:0xb70ed0
    void SaveRedoText();                      // src: client.dll:0xb70d30
    void Undo();                              // src: client.dll:0xb72060
    void Redo();                              // src: client.dll:0xb71200
    void OnTextChanged();                     // src: client.dll:0xb71080
    void UpdateCapsLockClass();               // src: client.dll:0xb72210
    // Panel-event handlers, named after the events client.dll:0xb67e8b and 0xb67ef3 register them for.
    bool OnInputFocusTopLevelChanged(const CPanelPtr<IUIPanel>& hPanel);            // src: client.dll:0xb69cf0
    bool OnTextInputFinished(const CPanelPtr<IUIPanel>& hPanel, bool bSubmitted, const char* pchText); // src: client.dll:0xb6a0a0
    bool OpenTextInputHandler(const CPanelPtr<IUIPanel>& hPanel);                   // src: client.dll:0xb6fa40
    void CheckCapsLock();                     // src: client.dll:0xb6f790 (repeats every half second through m_ScheduledCapsLockCheck)
    IUITextLayout* CreateTextLayout(float flMaxWidth, float flMaxHeight);           // src: client.dll:0xb698b0
    const uchar32* GetDisplayText();          // src: client.dll:0xb70590

    virtual void SetCursorOffset(int32_t nOffset); // own slot 79 (+0x278) guess: name; client.dll:0xb05a10
    void SetText(const char* pchText);             // src: client.dll:0xb71c50 guess: name

    int32_t GetCursorType();
    bool GetFontMetric(); // name from the recorded source (guess); returns IUIInputEngine slot 40 (bool)
    virtual void GetDebugPropertyInfo(CUtlVector<DebugPropertyOutput_t*>* pvecProperties) override; // slot 69: client.dll:0xb69e40
    virtual bool OnKeyDown(const KeyData_t& code) override; // slot 8 (vtable client.dll:0xcd19a0): 0xb6dad0
    bool OnKeyTyped(const KeyData_t& code);
    virtual bool OnMouseButtonUp(const MouseData_t& code) override; // slot 15: 0xb6f3c0
    bool OnMouseDoubleClick(const MouseData_t& code);
    void OnFocusChanged();

    // Cursor / selection helpers and panel-event handlers (w252). guess: names (no string names them).
    void UpdateSelection(int32_t nOldCursor, int32_t nNewCursor); // src: client.dll:0xb722c0 (extends or collapses the selection after a cursor move)
    void MoveCursorToEnd(bool bSelect);                           // src: client.dll:0xb6d570
    bool OnMoveCursorToEnd(const CPanelPtr<IUIPanel>& panel);     // src: client.dll:0xb6f8a0 (MoveCursorToEnd(false) when the event targets this panel)
    void FUN_00b68590();                                          // src: client.dll:0xb68590
    void FUN_00b6cbc0();                                          // src: client.dll:0xb6cbc0
    bool FUN_00b6d860(const CPanelPtr<IUIPanel>& panel);          // src: client.dll:0xb6d860 (FUN_00b68590 when the event targets this panel)
    bool FUN_00b6da50(const CPanelPtr<IUIPanel>& panel);          // src: client.dll:0xb6da50 (FUN_00b6cbc0 when the event targets this panel)
};
static_assert(offsetof(CTextEntry, m_bDirtyFlag41) == 0x41, "CTextEntry::m_bDirtyFlag41 offset");
static_assert(offsetof(CTextEntry, m_bDirtyFlag4C) == 0x4c, "CTextEntry::m_bDirtyFlag4C offset");
static_assert(offsetof(CTextEntry, m_bReadOnly) == 0x50, "CTextEntry::m_bReadOnly offset");
static_assert(offsetof(CTextEntry, m_vecText) == 0x60, "CTextEntry::m_vecText offset");
static_assert(offsetof(CTextEntry, m_flScrollX) == 0xcc, "CTextEntry::m_flScrollX offset");
static_assert(offsetof(CTextEntry, m_vecUndo) == 0x130, "CTextEntry::m_vecUndo offset");
static_assert(offsetof(CTextEntry, m_flLastChangeTime) == 0x160, "CTextEntry::m_flLastChangeTime offset");
static_assert(offsetof(CTextEntry, m_TextInputSettings) == 0xf0, "CTextEntry::m_TextInputSettings offset");
static_assert(offsetof(CTextEntry, m_ScheduledCapsLockCheck) == 0x178, "CTextEntry::m_ScheduledCapsLockCheck offset");
static_assert(offsetof(CTextEntry, m_eInputMode) == 0x16c, "CTextEntry::m_eInputMode offset");
static_assert(offsetof(CTextEntry, m_bCapsLockWarning) == 0x171, "CTextEntry::m_bCapsLockWarning offset");
static_assert(offsetof(CTextEntry, m_nCursorPos) == 0xa0, "CTextEntry::m_nCursorPos offset");
static_assert(offsetof(CTextEntry, m_bDirtyFlagB1) == 0xb1, "CTextEntry::m_bDirtyFlagB1 offset");
static_assert(offsetof(CTextEntry, m_nSelStart) == 0xb4, "CTextEntry::m_nSelStart offset");
static_assert(offsetof(CTextEntry, m_nSelEnd) == 0xb8, "CTextEntry::m_nSelEnd offset");
static_assert(offsetof(CTextEntry, m_bIMEWideCursor) == 0x1a8, "CTextEntry::m_bIMEWideCursor offset");
static_assert(offsetof(CTextEntry, m_vecIMECompositionString) == 0x1b0, "CTextEntry::m_vecIMECompositionString offset");
static_assert(offsetof(CTextEntry, m_pIMEControls) == 0x1d8, "CTextEntry::m_pIMEControls offset");
static_assert(offsetof(CTextEntry, m_nIMELogChannel) == 0x1e0, "CTextEntry::m_nIMELogChannel offset");

// One entry of a source set. src: client.dll:0xb06290 (text "<source> <width>w, ..."). guess: names.
struct ImageSourceSetEntry_t {
    CUtlString m_strSource; // +0x00
    int32_t m_nWidth;       // +0x08
};
static_assert(sizeof(ImageSourceSetEntry_t) == 0x10, "ImageSourceSetEntry_t size");
bool BParseSourceSet(CUtlVector<ImageSourceSetEntry_t>* pvecEntries, const char* pchText); // src: client.dll:0xb06290 guess: name

// src: RTTI (.?AVCImagePanel@panorama@@, sizeof 0xd8; base of CAnimatedImageStrip); constructor client.dll:0xb05fc0
class CImagePanel : public CPanel2D {
public:
    int32_t m_nScalingMode;             // +0x20
    int32_t m_nImageAlignX;             // +0x24
    int32_t m_nImageAlignY;             // +0x28
    int32_t m_nUnk2c;                   // +0x2c
    int32_t m_nUnk30;                   // +0x30
    int32_t m_nUnk34;                   // +0x34
    int32_t m_nUnk38;                   // +0x38
    ImageSourceDesc_t m_Image;          // +0x40
    bool m_bLoadWhenReady;              // +0x90 guess: name (set when the image is dropped while not displayed: client.dll:0xb08530)
    CUtlString m_strDefaultImage;       // +0x98
    CUtlString m_strFallbackImage;      // +0xa0
    bool m_bPreserveAspect;             // +0xa8
    CUtlVector<ImageSourceSetEntry_t>* m_pSourceSet; // +0xb0 guess: name; str "srcset_current" (client.dll:0xb076c0)
    int32_t m_nSourceSetWidth;          // +0xb8 guess: name (width of the entry in use: client.dll:0xb08272)
    float m_flSourceSetLayoutWidth;     // +0xbc guess: name (panel width the entry was chosen for: client.dll:0xb081f4)
    IImageSourceRef* m_pLoadingImage;   // +0xc0 guess: name (becomes m_pImageSource with the event "ImageLoaded")
    IImageSourceRef* m_pImageSource;    // +0xc8
    float m_flDrawnWidth;               // +0xd0 guess: name (compared and stored with the next one: client.dll:0xb08e04)
    float m_flDrawnHeight;              // +0xd4 guess: name

#ifndef PANORAMA_GAME_INLINE_NEW // as in CPanel2D; expanded in game code: client.dll:0x2392e2
    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0
#endif

    CImagePanel(CPanel2D* pParent, const char* pszID); // src: client.dll:0xb05fc0
    virtual ~CImagePanel();                            // slot 57: client.dll:0xb06210 (complete destructor 0xb061b0)

    CImagePanel* Clone();
    virtual void Paint() override;                                                                  // slot 3: client.dll:0xb085c0
    virtual bool BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) override;   // slot 25: client.dll:0xb06480
    virtual void GetDebugPropertyInfo(CUtlVector<DebugPropertyOutput_t*>* pvecProperties) override; // slot 69: client.dll:0xb076c0

    // The handlers carry the names of the events the constructor registers them for. guess: the other names.
    bool EventImageLoaded(const CPanelPtr<IUIPanel>& pPanel, IImageSourceRef* pImage); // src: client.dll:0xb08090
    bool EventSetImageSource(const CPanelPtr<IUIPanel>& pPanel, const char* pchSource); // src: client.dll:0xb08440
    bool EventClearImageSource();                                                       // src: client.dll:0xb07c60
    bool EventReadyForDisplay();                                                        // src: client.dll:0xb083b0
    bool EventUnreadyForDisplay();                                                      // src: client.dll:0xb08530
    virtual void OnLayoutTraverse(float flFinalWidth, float flFinalHeight) override;    // slot 7: client.dll:0xb08150
    void SetLoadedImage(IImageSourceRef* pImage) { // guess: name; inline in client.dll:0xb08090, 0xb08ea0
        m_flDrawnWidth = 0.0f;
        m_flDrawnHeight = 0.0f;
        m_pPanel->InvalidateSizeAndPosition();
        if (m_pImageSource) {
            m_pImageSource->Release();
            m_pImageSource = nullptr;
        }
        if (pImage)
            pImage->AddRef();
        m_pImageSource = pImage;
        m_bLoadWhenReady = false;
    }
    void SetImage(const CUtlBuffer& buf, int nWidth, int nHeight, const char* pchFallback, int eFormat,
                  const ImageSourceDesc_t& image); // src: client.dll:0xb08ea0 str "CImagePanel::SetImage"
    void Clear(bool bDestroying);                                                       // src: client.dll:0xb07090
    void CheckScaleAndReload();                                                         // src: client.dll:0xb08490
    void SetImage(const char* pchSource, const char* pchDefault, const char* pchUnk, int32_t nWidth, int32_t nHeight,
                  float flScale, const ImageCropRect_t* pCropRect); // src: client.dll:0x91170
    void SetImageInternal(const char* pchSource, const char* pchDefault, const char* pchUnk,
                          const ImageSourceDesc_t& image);          // src: client.dll:0xb09070
};
static_assert(offsetof(CImagePanel, m_Image) == 0x40, "CImagePanel::m_Image offset");
static_assert(offsetof(CImagePanel, m_bLoadWhenReady) == 0x90, "CImagePanel::m_bLoadWhenReady offset");
static_assert(offsetof(CImagePanel, m_strDefaultImage) == 0x98, "CImagePanel::m_strDefaultImage offset");
static_assert(offsetof(CImagePanel, m_bPreserveAspect) == 0xa8, "CImagePanel::m_bPreserveAspect offset");
static_assert(offsetof(CImagePanel, m_pSourceSet) == 0xb0, "CImagePanel::m_pSourceSet offset");
static_assert(offsetof(CImagePanel, m_pImageSource) == 0xc8, "CImagePanel::m_pImageSource offset");
static_assert(sizeof(CImagePanel) == 0xd8, "CImagePanel size");

// src: RTTI (.?AVCAnimatedImageStrip@panorama@@, sizeof 0xf0)
class CAnimatedImageStrip : public CImagePanel {
public:
    int32_t m_nDefaultFrame; // +0xd8
    float m_flFrameTime;     // +0xdc
    int32_t m_nCurrentFrame; // +0xe0
    int32_t m_nStopFrame;    // +0xe4
    bool m_bAnimating;       // +0xe8
    bool m_bStarted;         // +0xe9
    uint16_t m_nStripAlignEA; // +0xea
    uint32_t m_nStripAlignEC; // +0xec

    bool BSetProperty(const CPanoramaSymbol& symName, const char* pchValue);

    // guess: names after the public panorama CAnimatedImageStrip interface (p1).
    CAnimatedImageStrip(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xb63be0
    virtual void Paint() override;             // slot 3: client.dll:0xb64520
    void SetCurrentFrame(int32_t nFrame);      // src: client.dll:0xb64670 (wraps the frame into the strip's frame count)
    void StartAnimating();                     // src: client.dll:0xb64770 (m_nStopFrame = -1, m_bAnimating = true, schedules the next frame)
    void StopAnimating();                      // src: client.dll:0xb64790 (m_bAnimating = false)
    void StopAnimatingAtFrame(int32_t nFrame); // src: client.dll:0xb647a0
};
static_assert(offsetof(CAnimatedImageStrip, m_nDefaultFrame) == 0xd8, "CAnimatedImageStrip::m_nDefaultFrame offset");
static_assert(offsetof(CAnimatedImageStrip, m_flFrameTime) == 0xdc, "CAnimatedImageStrip::m_flFrameTime offset");
static_assert(offsetof(CAnimatedImageStrip, m_bAnimating) == 0xe8, "CAnimatedImageStrip::m_bAnimating offset");
static_assert(sizeof(CAnimatedImageStrip) == 0xf0, "CAnimatedImageStrip size");

// src: RTTI (.?AVCCarousel@panorama@@)
// The children and the focus of a carousel before a change. src: client.dll:0xb19db0. guess: names
struct CarouselPositions_t {
    int32_t m_nFocusedChild;           // +0x00
    CUtlVector<CPanel2D*> m_vecChildren; // +0x08
};
static_assert(sizeof(CarouselPositions_t) == 0x20, "CarouselPositions_t size");

class CCarousel : public CPanel2D {
public:
    CarouselPositions_t* m_pSavedPositions; // +0x20 guess: name (client.dll:0xb19db6)
    CLabel* m_pTitle;                   // +0x28 str "CarouselTitle" (client.dll:0xb170a0)
    CPanel2D* m_pLeftScrollRegion;      // +0x30 str "LeftMouseScrollRegion" (constructor client.dll:0xb144f0)
    CPanel2D* m_pRightScrollRegion;     // +0x38 str "RightMouseScrollRegion"
    CPanelPtr<CPanel2D> m_pFocusedChild; // +0x40
    uint32_t m_nCarouselField48;        // +0x48
    bool m_bWrap;                       // +0x4c
    uint8_t m_bCarouselAlign4D;         // +0x4d
    uint16_t m_nCarouselAlign4E;        // +0x4e
    uint8_t m_OpaqueCarousel50[0x09];   // +0x50..+0x59 // RULE-EXCEPTION: filler-member, layout state not used here
    bool m_bFollowsInputFocus;          // +0x59 guess: name (client.dll:0xb177c4)
    uint8_t m_OpaqueCarousel5A[0x9e];   // +0x5a..+0xf8 // RULE-EXCEPTION: filler-member, layout state not used here
    bool m_bFlowChildrenNone;           // +0xf8 guess: name (client.dll:0xb1b6dc, true when flow-children == 3)
    bool m_bPositionDirty;              // +0xf9 guess: name (client.dll:0xb1777b)
    double m_flLastMouseWheelTime;      // +0x100 guess: name (client.dll:0xb1b3f0)
    uint32_t m_nMouseWheelCount;        // +0x108 guess: name (compared unsigned against 4 in OnMouseWheel client.dll:0xb1a967)
    double m_flLastMoveTime;            // +0x110 guess: name (frame time of the last focus move)
    bool m_bMoveQueued;                 // +0x118 guess: name (a delayed MoveLeft / MoveRight is on its way)
    bool m_bTracksCursor;               // +0x119 guess: name; listens to WindowCursorShown / WindowCursorHidden
    uint8_t m_OpaqueCarousel11A[0x0e];  // +0x11a..+0x128 // RULE-EXCEPTION: filler-member, state not used here
    float m_flAutoScrollDelay;          // +0x128 guess: names of the auto scroll members (client.dll:0xb167a0)
    float m_flAutoScrollRandomDelay;    // +0x12c
    uint8_t m_unAutoScrollSerial;       // +0x130 the event of an older auto scroll is ignored
    bool m_bAutoScrollQueued;           // +0x131
    int32_t m_nMaxChildCount;           // +0x134 most children the carousel has had (client.dll:0xb1a15b)

    bool OnNavigate(int32_t nRepeats, uint8_t eDir);
    virtual bool OnMouseWheel(const MouseData_t& code) override; // slot 18 (vtable client.dll:0xcc0dd0): 0xb1a8c0
    virtual bool OnMoveLeft(int nRepeats) override;  // slot 63 (vtable client.dll:0xcc0dd0): 0xb1ae40
    virtual bool OnMoveRight(int nRepeats) override; // slot 64: 0xb1b110
    virtual void OnAfterChildrenChanged() override;  // slot 30: 0xb1a040
    virtual void OnStylesChanged() override;         // slot 32: 0xb1b680
    // guess: names of the functions below
    void SendFocusedChildChanged();                  // src: client.dll:0xb16680
    void QueueAutoScroll();                          // src: client.dll:0xb167a0
    void StartTrackingCursor();                      // inline in client.dll:0xb177b0
    bool BSetFocusToChild(CPanel2D* pChild);         // src: client.dll:0xb15d50 (only a child that can take it)
    void StopTrackingCursor();                       // src: client.dll:0xb1bec0
    void SavePositionsBeforeChange();                // src: client.dll:0xb19db0 (slot 28 is a jump to it)
    int GetFocusedChildIndex();                      // src: client.dll:0xb18bc0
    CLabel* GetTitleLabel();                         // src: client.dll:0xb17070 (made on first use)
    void UpdateFocusClasses(CPanel2D* pChild, int nChild, int nFocused); // src: client.dll:0xb14b40 str "LeftOfFocus%d", "RightOfFocus%d"
    bool BParseAutoScrollDelay(const char* pchValue); // src: client.dll:0xb1bbd0
    void SetFocusedChild(CPanel2D* pChild);          // src: client.dll:0xb1bdc0
    // src: client.dll:0xb18a20. The size a child wants, with its margins.
    void GetChildSize(float* pflWidth, float* pflHeight, CPanel2D* pChild, float flMaxHeight);

    // Event handlers, bound in the constructor client.dll:0xb144f0
    bool OnInputFocusSet(const CPanelPtr<IUIPanel>& pPanel);               // src: client.dll:0xb177b0 "InputFocusSet"
    bool OnMouseScroll(const CPanelPtr<IUIPanel>& pPanel, int nRepeats);   // src: client.dll:0xb173f0 "MouseScroll"
    bool OnInputFocusLost();                         // src: client.dll:0xb17750 "InputFocusLost"
    bool OnAutoScroll(uint8_t unSerial);             // src: client.dll:0xb172d0 "CarouselAutoScroll"
    bool OnResetMouseWheelCounts();                  // src: client.dll:0xb1b3f0 "ResetCarouselMouseWheelCounts"
    bool OnWindowCursorHidden(IUIWindow* pWindow);   // src: client.dll:0xb17ab0
    bool OnWindowCursorShown(IUIWindow* pWindow);    // src: client.dll:0xb17b00

    bool BAutoScrolls() const { return m_flAutoScrollDelay > 0.0f || m_flAutoScrollRandomDelay > 0.0f; }
};
static_assert(offsetof(CCarousel, m_pFocusedChild) == 0x40, "CCarousel::m_pFocusedChild offset");
static_assert(offsetof(CCarousel, m_bWrap) == 0x4c, "CCarousel::m_bWrap offset");
static_assert(offsetof(CCarousel, m_bPositionDirty) == 0xf9, "CCarousel::m_bPositionDirty offset");
static_assert(offsetof(CCarousel, m_flLastMoveTime) == 0x110, "CCarousel::m_flLastMoveTime offset");
static_assert(offsetof(CCarousel, m_flAutoScrollDelay) == 0x128, "CCarousel::m_flAutoScrollDelay offset");
static_assert(sizeof(CCarousel) == 0x138, "CCarousel size"); // src: factory client.dll:0xb17240

struct CGridMouseEvent {
    int32_t m_nType;
    int32_t m_nState;
};

// src: values and strings of "movementwrap" in client.dll:0xb9bef0. guess: names.
enum EGridMove : int32_t {
    k_eGridMove_Up = 0,
    k_eGridMove_Down = 1,
    k_eGridMove_Left = 2,
    k_eGridMove_Right = 3,
    k_eGridMove_None = 4,
};

// src: RTTI (.?AVCGrid@panorama@@)
class CGrid : public CPanel2D {
public:
    bool MoveSelection(EGridMove eDirection, int nRepeats); // src: client.dll:0xb9d8a0, str "CGrid::MoveSelection"
    float GetCurrentScrollPos();                   // src: client.dll:0xb9bd30
    bool OnWindowCursorHidden(IUIWindow* pWindow); // src: client.dll:0xb9bc90 guess: names, as in CCarousel
    bool OnWindowCursorShown(IUIWindow* pWindow);  // src: client.dll:0xb9bce0
    CPanel2D* GetVisibleChild(int32_t nIndex);     // src: str "CGrid::GetVisibleChild"
    void CalculateScrollPosition(float flDistance, int32_t& nItem, float& flOffset); // src: guess - client.dll:0xb9fc50 splits the distance into an item and offset
    void RefreshGridLayout();                      // src: client.dll:0xba0830
    void ResetDragState(int nMode);                // src: client.dll:0xba0ce0
    bool BaseOnMouseEvent(CGridMouseEvent* pEv);   // src: client.dll:0x074440
    int32_t GetItemCount();                        // src: client.dll:0xb9c760
    CPanel2D* GetItem(int32_t nIndex);             // src: client.dll:0xb9c920

    virtual bool OnKeyDown(const KeyData_t& code) override;         // slot 8 (vtable client.dll:0xcd87a0): 0xb9dee0
    virtual bool OnGamePadDown(const GamePadData_t& code) override; // slot 11: 0xb9dc30
    virtual bool OnMouseWheel(const MouseData_t& code) override;   // slot 18: 0xb9e9b0
    virtual bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override; // src: client.dll:0xb9a0e0
    void SetScrollDirection(int32_t nScrollAxis);  // src: client.dll:0xba0110 guess: name
    void ResetScrollState();                       // src: client.dll:0xba0b00 guess: name
    void RebuildVisibleChildren();                 // src: client.dll:0xba1da0 (name from panorama_grid_scroll_p18.h)
    int32_t GetVisibleChildCount();                // src: str "CGrid::GetVisibleChildCount"; inline, panorama_grid_visible_children.h

    bool OnMouseEvent(CGridMouseEvent* pEv);
    bool OnMoveUp(int nCount);
    bool OnMoveDown(int nCount);
    virtual bool OnMoveLeft(int nRepeats) override;  // slot 63: 0xb9ee50
    virtual bool OnMoveRight(int nRepeats) override; // slot 64: 0xb9f060
    virtual void GetDebugPropertyInfo(CUtlVector<DebugPropertyOutput_t*>* pvecProperties) override; // slot 69: client.dll:0xb9bef0
    bool IsScrollingAnyDirection();
    bool HasScrollTargetChanged();
    void InvalidateGridLayout();
    bool OnNavigate(int32_t nRepeats, uint8_t eDir);
    bool OnMoveToEnd();

    // Disassembly-verified CGrid member layout (client.dll:0xb996f0 CGrid::CGrid)
    bool m_bHorizontalLayout;      // +0x20
    int32_t m_nScrollAxis;         // +0x24
    EGridMove m_eWrapDirection;    // +0x28 src: str "movementwrap"; the move that leaves a row at its edge (client.dll:0xb9bef0)
    EGridMove m_eLastMove;         // +0x2c guess: name (client.dll:0xb9ee50 stores the direction)
    CPanelPtr<CPanel2D> m_hFocusChild; // +0x30
    int32_t m_nActiveChildIndex;   // +0x38
    void* m_pRowLayout;            // +0x40
    void* m_pColumnLayout;         // +0x48
    int32_t m_nItemCount;          // +0x50
    float m_flHorizontalStep;      // +0x54
    float m_flVerticalStep;        // +0x58
    float m_flScrollScale;         // +0x5c
    int32_t m_nVisibleStart;       // +0x60
    int32_t m_nMaxVisibleRows;     // +0x64
    int32_t m_nMaxVisibleCols;     // +0x68
    int32_t m_nVisibleMargin;      // +0x6c
    bool m_bDirty;                 // +0x70
    bool m_bLayoutPending;         // +0x71
    void* m_pChildPool;            // +0x78
    void* m_pScrollBar;            // +0x80
    void* m_pDragController;       // +0x88
    uint16_t m_nScrollStepFlags;   // +0x90
    bool m_bVisibleChildrenDirty;  // +0x92 guess: name; GetVisibleChildCount rebuilds the list when set
    double m_flLastMoveTime;       // +0x98 guess: name (frame time, client.dll:0xb9ee50)
    int32_t m_nLayoutVersion;      // +0xa0
    bool m_bDragging;              // +0xa4
    float m_flScrollOffset;        // +0xa8
    bool m_bScrolling;             // +0xac guess: cleared by RefreshGridLayout
    bool m_bScrollPositionDirty;   // +0xad guess: set before position invalidation
    uint32_t m_nVisibleChildOffset; // +0xb0 (names from panorama_grid_scroll_p18.h)
    uint32_t m_nVisibleChildCap;   // +0xb4
    int32_t m_nVisibleChildCount;  // +0xb8
    CPanel2D** m_pVisibleChildren; // +0xc0 guess: indexed by GetVisibleChild
};
static_assert(offsetof(CGrid, m_bScrolling) == 0xac, "CGrid::m_bScrolling offset");
static_assert(offsetof(CGrid, m_bScrollPositionDirty) == 0xad, "CGrid::m_bScrollPositionDirty offset");
static_assert(offsetof(CGrid, m_pVisibleChildren) == 0xc0, "CGrid::m_pVisibleChildren offset");
static_assert(offsetof(CGrid, m_pPanel) == 0x08, "CGrid::m_pPanel offset");
static_assert(offsetof(CGrid, m_nScrollAxis) == 0x24, "CGrid::m_nScrollAxis offset");
static_assert(offsetof(CGrid, m_nItemCount) == 0x50, "CGrid::m_nItemCount offset");
static_assert(offsetof(CGrid, m_flScrollScale) == 0x5c, "CGrid::m_flScrollScale offset");
static_assert(offsetof(CGrid, m_bDirty) == 0x70, "CGrid::m_bDirty offset");
static_assert(offsetof(CGrid, m_hFocusChild) == 0x30, "CGrid::m_hFocusChild offset");
static_assert(offsetof(CGrid, m_bVisibleChildrenDirty) == 0x92, "CGrid::m_bVisibleChildrenDirty offset");
static_assert(offsetof(CGrid, m_nVisibleChildCount) == 0xb8, "CGrid::m_nVisibleChildCount offset");
static_assert(offsetof(CGrid, m_nLayoutVersion) == 0xa0, "CGrid::m_nLayoutVersion offset");
static_assert(offsetof(CGrid, m_bDragging) == 0xa4, "CGrid::m_bDragging offset");
static_assert(offsetof(CGrid, m_flScrollOffset) == 0xa8, "CGrid::m_flScrollOffset offset");

// "true"/"false" (case-insensitive) layout-property parser; writes false first, returns false for anything else.
bool FUN_b3bdc0(const char* pchValue, bool* pbValue); // src: client.dll:0xb3bdc0 (str "true", "false")

// src: RTTI .?AVCEdgeScroller@panorama@@ (only the member its recorded method uses is declared)
class CEdgeScroller : public CPanel2D {
public:
    virtual bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override; // src: client.dll:0xba3300
    virtual void GetDebugPropertyInfo(CUtlVector<DebugPropertyOutput_t*>* pvecProperties) override; // slot 69: client.dll:0xba4620

    bool m_bPageScroll; // +0x20 // src: str "pagescroll"
};
static_assert(offsetof(CEdgeScroller, m_bPageScroll) == 0x20, "CEdgeScroller::m_bPageScroll offset");

// src: RTTI .?AVCProgressBar@panorama@@; member names from the layout property strings its BSetProperty compares
class CProgressBar : public CPanel2D {
public:
    virtual bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override; // src: client.dll:0xba2040

    float m_flMin;    // +0x20 // src: str "min"
    float m_flMax;    // +0x24 // src: str "max"
    float m_flValue;  // +0x28 // src: str "value"
    bool m_bVertical; // +0x2c // src: str "vertical"
};
static_assert(offsetof(CProgressBar, m_flMin) == 0x20, "CProgressBar::m_flMin offset");
static_assert(offsetof(CProgressBar, m_bVertical) == 0x2c, "CProgressBar::m_bVertical offset");

} // namespace panorama

// src: RTTI (.?AVCDAC_UI_SettingsCheckbox@@ in global namespace, sizeof 0x20)
class CDAC_UI_SettingsCheckbox : public panorama::CPanel2D {
public:
    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0

    CDAC_UI_SettingsCheckbox(panorama::CPanel2D* pParent, const char* pszID); // src: client.dll:0xaff670

    CDAC_UI_SettingsCheckbox* Clone();
};
static_assert(sizeof(CDAC_UI_SettingsCheckbox) == 0x20, "CDAC_UI_SettingsCheckbox size");
