// src: RTTI (.?AVCTextEntry@panorama@@ in client.dll); FUN_00b722c0, FUN_00b6d570, FUN_00b6f8a0, FUN_00b6d860,
//      FUN_00b6da50 (panorama.lib text entry: methods between the recorded CTextEntry functions 0xb66f80..0xb72xxx)
// panorama::CTextEntry cursor/selection helpers and three panel-event handlers of the shape
// `if (ToPanel2D(panel.Get()) == this) { ...; return true; } return false;` (w252: the handle is resolved through
// IUIEngine slot 35 and IUIPanel::ClientPtr() is taken last).
// Recipe: panorama area, 14.29 --profile valve -- /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <stdlib.h>
#include "source2/panorama_panel2d.h"

namespace panorama {

// client.dll:0xb722c0
void CTextEntry::UpdateSelection(int32_t nOldCursor, int32_t nNewCursor) {
    if (m_bReadOnly)
        return;
    if (abs(m_nSelEnd - nOldCursor) < abs(m_nSelStart - nOldCursor)) {
        m_nSelEnd = nNewCursor;
        if (m_nSelStart == -1)
            m_nSelStart = nOldCursor;
    } else {
        m_nSelStart = nNewCursor;
        if (m_nSelEnd == -1)
            m_nSelEnd = nOldCursor;
    }
    if (m_nSelStart == m_nSelEnd) {
        m_nSelStart = -1;
        m_nSelEnd = -1;
    }
    m_bDirtyFlagB1 = true;
}

// client.dll:0xb6d570
void CTextEntry::MoveCursorToEnd(bool bSelect) {
    int32_t nOldCursor = m_nCursorPos;
    m_nCursorPos = m_vecText.Count() - 1;
    m_bDirtyFlag4C = true;
    m_pPanel->InvalidatePosition(); // IUIPanel slot 81
    if (bSelect && nOldCursor != m_nCursorPos) {
        UpdateSelection(nOldCursor, m_nCursorPos);
    } else if (!m_bReadOnly) {
        m_nSelStart = -1;
        m_nSelEnd = -1;
        m_bDirtyFlagB1 = true;
    }
}

// client.dll:0xb6f8a0 (169 B)
bool CTextEntry::OnMoveCursorToEnd(const CPanelPtr<IUIPanel>& panel) {
    if (ToPanel2D(panel.Get()) == this) {
        MoveCursorToEnd(false);
        return true;
    }
    return false;
}

// client.dll:0xb6d860 (125 B)
bool CTextEntry::FUN_00b6d860(const CPanelPtr<IUIPanel>& panel) {
    if (ToPanel2D(panel.Get()) == this) {
        FUN_00b68590();
        return true;
    }
    return false;
}

// client.dll:0xb6da50 (125 B)
bool CTextEntry::FUN_00b6da50(const CPanelPtr<IUIPanel>& panel) {
    if (ToPanel2D(panel.Get()) == this) {
        FUN_00b6cbc0();
        return true;
    }
    return false;
}

} // namespace panorama
