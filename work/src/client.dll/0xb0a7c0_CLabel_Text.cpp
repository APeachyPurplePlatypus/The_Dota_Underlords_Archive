// src: RTTI .?AVCLabel@panorama@@ (vtable client.dll:0xcc0520); str "-find_unlocalized", "#UI_Paste_Selection". guess: the names.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"
#include "source2/panorama/iuilocalization.h"
#include "source2/tier0_commandline.h"
#include "include/panorama_style_text_layout.h"

namespace panorama {

// client.dll:0xb0a7c0
void CLabel::CopySelectionToClipboard() {
    CUtlString strText = GetSelectedText();
    if (!strText.IsEmpty())
        UIEngine()->CopyToClipboard(strText.Access(), "#UI_Paste_Selection");
}

// client.dll:0xb0a840
IUITextLayout* CLabel::GetTextLayout() {
    float flWidth = m_pPanel->GetActualLayoutWidth();
    float flHeight = m_pPanel->GetActualRenderHeight();
    float flLeft, flTop, flRight, flBottom;
    m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(flWidth, flHeight, false, &flLeft, &flTop, &flRight, &flBottom);
    flWidth = flWidth - flLeft - flRight;
    flHeight = flHeight - flTop - flBottom;

    if (m_pTextLayout) {
        if (flWidth == m_flLayoutWidth && flHeight == m_flLayoutHeight)
            return m_pTextLayout;
        UIEngine()->FreeTextLayout(m_pTextLayout);
    }

    m_flLayoutWidth = flWidth;
    m_flLayoutHeight = flHeight;
    float flShrinkLimit = 0.0f;
    uint8_t eOverflow;
    m_pPanel->AccessIUIStyle()->GetTextOverflow(&eOverflow);
    if (eOverflow == 2)
        flShrinkLimit = m_flShrinkLimit;
    m_pTextLayout = CreateTextLayout(flWidth, flHeight, 0, nullptr, flShrinkLimit);
    return m_pTextLayout;
}

// client.dll:0xb0b360
bool CLabel::OnMouseLeft() {
    if (!m_pPanel->BHasHoverStyle() && m_pHoverRange) {
        FireRangeEvent(m_pvecMouseOutEvents, m_pHoverRange->m_nMouseOutEvent);
        m_pHoverRange->m_unFlags &= ~1u;
        m_pHoverRange = nullptr;
        OnRangeStyleChanged();
    }
    return false;
}

static bool s_bCheckCommandLine = true;  // client.dll:0x104ba96
static bool s_bFindUnlocalized = false;  // client.dll:0x11219d2

// guess: name; inline in client.dll:0xb0b840, 0xb13030.
static bool BFindUnlocalized() {
    if (s_bCheckCommandLine) {
        s_bCheckCommandLine = false;
        if (CommandLine()->HasParm("-find_unlocalized"))
            s_bFindUnlocalized = true;
    }
    return s_bFindUnlocalized;
}

// client.dll:0xb0b840
ILabelTextBuffer* CLabel::FindString(const char* pchText, int nMaxLength, int eLimitMode, int eTextType, bool bUnk5) {
    ILabelTextBuffer* pString;
    if (BFindUnlocalized()) {
        pString =
            UIEngine()->UILocalize()->FindString(UIPanel(), pchText, nMaxLength, eLimitMode, eTextType, bUnk5, false);
        if (!pString)
            pString = UIEngine()->UILocalize()->FindString(UIPanel(), pchText, nMaxLength, eLimitMode, eTextType, bUnk5, true);
    } else {
        pString = UIEngine()->UILocalize()->FindString(UIPanel(), pchText, nMaxLength, eLimitMode, eTextType, bUnk5, true);
    }
    return pString;
}

struct FindLongestStringForLocVariable {}; // event descriptor; its parts are in 0xb09270_QueuePanelEvents.cpp
template <typename EVENT>
void DispatchEventAsync(EVENT, IUIPanelClient* pTarget); // src: client.dll:0xb09270

// guess: name; inline three times in client.dll:0xb13030. The style value as the localization system takes it.
static int GetStringTransform(char eTextTransform) {
    switch (eTextTransform) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    }
    return 0;
}

// client.dll:0xb13030
void CLabel::SetTextInternal(const char* pchText, int32_t eTextType, bool bUnk3) {
    if (BFindUnlocalized())
        m_pPanel->RemoveClass("ProbablyUnlocalizedText");

    m_nSelectionStart = -1;
    m_nSelectionEnd = -1;
    m_bSelectionDirty = true;
    if (eTextType != 0)
        m_eTextType = eTextType;

    ClearRanges();
    m_Text.Clear();
    m_HTML.Clear();

    char eTextTransform = 0;
    if (!m_pPanel->StylesDirty())
        m_pPanel->AccessIUIStyle()->GetTextTransform(&eTextTransform);
    else
        m_pPanel->SetOnStylesChangedNeeded();

    if (m_eTextType == 3) {
        ILabelTextBuffer* pString =
            FindString(pchText, m_nMaxTextLength, m_eTextLimitMode, GetStringTransform(eTextTransform), bUnk3);
        m_HTML.SetShared(pString);
        ParseMarkup(m_HTML->GetText(), false, bUnk3);
    } else if (m_eTextType == 2) {
        ILabelTextBuffer* pString = UIEngine()->UILocalize()->MakeString(UIPanel(), pchText, m_nMaxTextLength, m_eTextLimitMode,
                                                                        GetStringTransform(eTextTransform), bUnk3, true);
        m_Text.SetShared(pString);
    } else {
        ILabelTextBuffer* pString =
            FindString(pchText, m_nMaxTextLength, m_eTextLimitMode, GetStringTransform(eTextTransform), bUnk3);
        m_Text.SetShared(pString);
        if (CommandLine()->HasParm("-all_languages"))
            DispatchEventAsync(FindLongestStringForLocVariable(), this);
    }

    m_bTextChanged = true;
    m_pPanel->InvalidateSizeAndPosition();
}

} // namespace panorama
