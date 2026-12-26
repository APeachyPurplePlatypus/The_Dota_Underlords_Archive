// src: RTTI (.?AVCTextEntry@panorama@@, vtable client.dll:0xcd19a0: OnKeyDown is slot 8, not recorded here); event names from the registrars of the
//      event types below; log texts from the module. guess: the other method and member names.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <string.h>
#include "include/panorama_dispatch_event.h"
#include "include/panorama_style_text_layout.h"
#include "../../include/source2/panorama/iuiinputengine.h"

namespace panorama {

struct TextEntryChanged {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104ceec
    static CUIEventType s_EventType;   // src: client.dll:0x104ceec
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) { return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr); }
};

extern const char* g_pchOnInputSubmit;     // src: client.dll:0x104cec0 "oninputsubmit"
extern const char* g_pchOnTextEntrySubmit; // src: client.dll:0x104cec8 "ontextentrysubmit"
extern const char* g_pchOnTextEntryChange; // src: client.dll:0x104ced0 "ontextentrychange"

const int k_nMaxUndoTexts = 64;
const int k_eInputMode_Password = 2;

// guess: names. The forwarders of CPanel2D to its UI panel; the by-value symbol is copied once more for the inner call.
inline bool IsPanelEventSet(CPanel2D* pPanel, CPanoramaSymbol symEvent) { return pPanel->m_pPanel->IsPanelEventSet(symEvent); }
inline bool DispatchPanelEvent(CPanel2D* pPanel, CPanoramaSymbol symEvent) { return pPanel->m_pPanel->DispatchPanelEvent(symEvent); }
inline void SetHasClass(CPanel2D* pPanel, const char* pchClass, bool bHasClass) { pPanel->m_pPanel->SetHasClass(pchClass, bHasClass); }

// client.dll:0xb698b0
IUITextLayout* CTextEntry::CreateTextLayout(float flMaxWidth, float flMaxHeight) {
    const char* pchFont = nullptr;
    float flSize;
    EFontStyle eStyle;
    EFontWeight eWeight;
    EFontStretch eStretch;
    m_pPanel->AccessIUIStyle()->GetFont(&pchFont, &flSize, &eStyle, &eWeight, &eStretch);
    ETextAlign eAlign;
    m_pPanel->AccessIUIStyle()->GetTextAlign(&eAlign);
    int nLetterSpacing;
    m_pPanel->AccessIUIStyle()->GetLetterSpacing(&nLetterSpacing);
    float flLineHeight;
    m_pPanel->AccessIUIStyle()->GetLineHeight(&flLineHeight);
    bool bWrap = false;
    if (m_bMultiline)
        m_pPanel->AccessIUIStyle()->GetTextWrap(&bWrap);
    uint8_t eOverflow;
    m_pPanel->AccessIUIStyle()->GetTextOverflow(&eOverflow);

    return UIEngine()->CreateTextLayout(GetDisplayText(), pchFont, flSize, flLineHeight, eWeight, eStyle, eStretch, eAlign, bWrap,
                                        eOverflow == 1, nLetterSpacing, flMaxWidth, flMaxHeight);
}

// client.dll:0xb69b00
void CTextEntry::DeleteSelection(bool bSkipUndo) {
    if (!bSkipUndo)
        SaveUndoText();
    if (m_nSelEnd < m_nSelStart)
        m_vecText.RemoveMultiple(m_nSelEnd, m_nSelStart - m_nSelEnd);
    else
        m_vecText.RemoveMultiple(m_nSelStart, m_nSelEnd - m_nSelStart);
    m_bTextChanged = true;

    int nCursorPos = m_nSelEnd < m_nSelStart ? m_nSelEnd : m_nSelStart;
    m_nSelStart = -1;
    m_nSelEnd = -1;
    m_bDirtyFlagB1 = true;
    m_bDirtyFlag4C = true;
    m_bDirtyFlag41 = true;
    m_nCursorPos = nCursorPos > m_vecText.Count() - 1 ? m_vecText.Count() - 1 : nCursorPos;
    m_pPanel->InvalidateSizeAndPosition();
    OnTextChanged();
}

// client.dll:0xb69cf0
bool CTextEntry::OnInputFocusTopLevelChanged(const CPanelPtr<IUIPanel>& hPanel) {
    if (m_bCapsLockWarning) {
        bool bCapsLock = UIEngine()->UIInputEngine()->IsCapsLockOn();
        bool bEnabled = m_pPanel->IsEnabled();
        if (bCapsLock && bEnabled)
            m_pPanel->AddClass("CapsLock");
        else
            m_pPanel->RemoveClass("CapsLock");
    }
    return false;
}

// client.dll:0xb6a0a0
bool CTextEntry::OnTextInputFinished(const CPanelPtr<IUIPanel>& hPanel, bool bSubmitted, const char* pchText) {
    if (bSubmitted) {
        if (IsPanelEventSet(this, CPanoramaSymbol(g_pchOnInputSubmit))) {
            DispatchPanelEvent(this, CPanoramaSymbol(g_pchOnInputSubmit));
            return true;
        }
        if (IsPanelEventSet(this, CPanoramaSymbol(g_pchOnTextEntrySubmit))) {
            DispatchPanelEvent(this, CPanoramaSymbol(g_pchOnTextEntrySubmit));
            return true;
        }
    }
    return false;
}

// client.dll:0xb70d30
void CTextEntry::SaveRedoText() {
    if (!m_bUndoEnabled)
        return;
    uchar32* pchText = new uchar32[m_vecText.Count()];
    memcpy(pchText, m_vecText.Base(), m_vecText.Count() * sizeof(uchar32));
    m_vecRedo.AddToTail(pchText);
    if (m_vecRedo.Count() > k_nMaxUndoTexts) {
        delete[] m_vecRedo[0];
        m_vecRedo.Remove(0);
    }
}

// client.dll:0xb71080
void CTextEntry::OnTextChanged() {
    m_flLastChangeTime = UIEngine()->GetCurrentFrameTime();
    SetHasClass(this, "HasInput", GetCharCount() != 0);
    if (m_bRaiseChangeEvents)
        DispatchEvent(TextEntryChanged(), this);
    if (IsPanelEventSet(this, CPanoramaSymbol(g_pchOnTextEntryChange)))
        DispatchPanelEvent(this, CPanoramaSymbol(g_pchOnTextEntryChange));
}

// client.dll:0xb713b0
void CTextEntry::RemoveCharacter(int32_t nIndex) {
    SaveUndoText();
    m_bTextChanged = true;
    m_vecText.Remove(nIndex);
    m_bDirtyFlag41 = true;
    m_pPanel->InvalidateSizeAndPosition();
    OnTextChanged();
}

// client.dll:0xb71430
void CTextEntry::SelectAll() {
    if (!m_bReadOnly) {
        m_nSelStart = 0;
        m_nSelEnd = m_vecText.Count() - 1;
        m_bDirtyFlag41 = true;
        m_bDirtyFlagB1 = true;
        m_pPanel->InvalidateSizeAndPosition();
    }
}

// client.dll:0xb714a0
void CTextEntry::SetMaxChars(int32_t nMaxChars) {
    if (m_nCursorPos > nMaxChars)
        m_nCursorPos = nMaxChars;
    if (GetCharCount() > nMaxChars) {
        m_vecText.RemoveMultiple(nMaxChars, m_vecText.Count() - nMaxChars - 1);
        m_bTextChanged = true;
    }
    m_nMaxChars = nMaxChars;
}

// client.dll:0xb72210
void CTextEntry::UpdateCapsLockClass() {
    if (m_bCapsLockWarning) {
        bool bCapsLock = UIEngine()->UIInputEngine()->IsCapsLockOn();
        bool bEnabled = m_pPanel->IsEnabled();
        if (bCapsLock && bEnabled)
            m_pPanel->AddClass("CapsLock");
        else
            m_pPanel->RemoveClass("CapsLock");
    } else if (m_pPanel->HasClass("CapsLock")) {
        m_pPanel->RemoveClass("CapsLock");
    }
}

} // namespace panorama
