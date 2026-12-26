// src: RTTI (.?AVCTextEntry@panorama@@, .?AVCPanel2D@panorama@@, .?AVITextInputControl@panorama@@ in client.dll;
//      imp:tier0.dll!V_iswcntrl)
// Reconstructed Source 2 panorama::CTextEntry straight-line methods (5 RVAs in client.dll):
//   GetCursorType (0xb6a060, 32 B), GetFontMetric (0xb6b530, 56 B),
//   OnKeyTyped (0xb6e540, 67 B), OnMouseDoubleClick (0xb6f330, 136 B),
//   OnFocusChanged (0xb6f840, 82 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_panel2d.h"

extern "C" __declspec(dllimport) int V_iswcntrl(uint32_t wc);

namespace panorama {

// client.dll:0xb6a060 (32 B)
int32_t CTextEntry::GetCursorType() {
    return m_pPanel->IsEnabled() ? 2 : 1; // IUIPanel slot 199
}

// client.dll:0xb6b530 (56 B)
bool CTextEntry::GetFontMetric() {
    IUIInputEngine* pInput = g_pUIEngine ? g_pUIEngine->UIInputEngine() : nullptr; // IUIEngine slot 19
    return pInput->Unk_40();
}

// client.dll:0xb6e540 (67 B)
bool CTextEntry::OnKeyTyped(const KeyData_t& code) {
    uint32_t unCode = code.m_unCode;
    if (unCode == 0 || unCode == '\t' || V_iswcntrl(unCode)) {
        return false;
    }
    InsertCharacter(&unCode);
    return true;
}

// client.dll:0xb6f330 (136 B)
bool CTextEntry::OnMouseDoubleClick(const MouseData_t& code) {
    if (code.m_nButton != 0) {
        return BaseOnMouseDoubleClick(code);
    }
    if (!m_bReadOnly) {
        m_nSelStart = 0;
        m_nSelEnd = m_vecText.Count() - 1;
        m_bDirtyFlag41 = true;
        m_bDirtyFlagB1 = true;
        m_pPanel->InvalidateSizeAndPosition(); // IUIPanel slot 80
    }
    m_nCursorPos = m_nSelEnd;
    if (m_pPanel->BHasKeyFocus()) { // IUIPanel slot 193
        return true;
    }
    return BaseOnMouseDoubleClick(code);
}

// client.dll:0xb6f840 (82 B)
void CTextEntry::OnFocusChanged() {
    if (m_pPanel->GetParent()) {
        m_pPanel->GetParent()->ClientPtr()->OnChildStylesChanged(); // IUIPanelClient slot 33
    }
    m_bDirtyFlag4C = true;
    m_bDirtyFlag41 = true;
    m_bDirtyFlagB1 = true;
}

} // namespace panorama
