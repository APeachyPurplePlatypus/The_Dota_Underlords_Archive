// src: RTTI (.?AVCTextEntry@panorama@@, .?AVITextInputControl@panorama@@ in client.dll);
//      str "txting_type_fail" (client.dll:0xcd2088); imp:tier0.dll!V_iswdigit.
// Reconstructed panorama::CTextEntry::InsertCharacters (client.dll:0xb6c800, 945 B across 5 chunks).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast /Iwork/include).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"
#include "source2/panorama/iuisoundsystem.h"

extern "C" __declspec(dllimport) int V_iswdigit(int c);

namespace panorama {

// CPanel2D forwarder to its IUIPanel (same pattern as 0xb698b0_CTextEntry_Editing.cpp)
inline void InvalidateSizeAndPosition(CPanel2D* pPanel) { pPanel->m_pPanel->InvalidateSizeAndPosition(); }

// Inlined from same TU (textentry.cpp) under /Ob3; recorded out-of-line at client.dll:0xb69b00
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

// client.dll:0xb6c800 (945 B across 5 chunks)
void CTextEntry::InsertCharacters(const uint32_t* pchText, size_t nCount) {
    if ((uint32_t)(m_vecText.Count() - 1) >= (uint32_t)m_nMaxChars) {
        return;
    }

    SaveUndoText();

    if (m_nSelEnd != -1 && m_nSelStart != -1) {
        DeleteSelection(true);
    }

    m_bDirtyFlag41 = true;
    m_bDirtyFlag4C = true;
    InvalidateSizeAndPosition(this);

    for (size_t i = 0; i < nCount; ++i) {
        uint32_t ch = pchText[i];
        if (ch == 0x85 || ch == 0x2028 || ch == 0x2029) {
            ch = '\n';
        }

        if (m_eInputMode == 4 || m_eInputMode == 5) {
            if (!V_iswdigit(ch) && ch != '-' && ch != '.') {
                UIEngine()->UISoundSystem()->PlaySound("txting_type_fail", 2, 1.0f, 0.5f, 1.0f);
                continue;
            }
        } else if (m_eInputMode == 8) {
            if (!V_iswdigit(ch) && ch != '(' && ch != ')' && ch != '-') {
                UIEngine()->UISoundSystem()->PlaySound("txting_type_fail", 2, 1.0f, 0.5f, 1.0f);
                continue;
            }
        }

        if ((uint32_t)(m_vecText.Count() - 1) >= (uint32_t)m_nMaxChars) {
            UIEngine()->UISoundSystem()->PlaySound("txting_type_fail", 2, 1.0f, 0.5f, 1.0f);
            break;
        }

        if (!m_bMultiline && (ch == '\n' || ch == '\r')) {
            continue;
        }

        m_vecText.InsertBefore(m_nCursorPos, ch);
        m_nCursorPos++;
    }

    m_bTextChanged = true;
    OnTextChanged();
}

} // namespace panorama
