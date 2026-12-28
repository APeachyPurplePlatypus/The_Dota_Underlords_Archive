// src: RTTI (.?AVCTextEntry@panorama@@, client.dll).
// panorama::CTextEntry undo/redo operations:
//   CTextEntry::Redo (client.dll:0xb71200, 428 B, 5 chunks)
//   CTextEntry::Undo (client.dll:0xb72060, 428 B, 5 chunks)
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_panel2d.h"

// Shipped keeps CUtlVector<uchar32>::GrowVector (client.dll:0x12e3e0) out of line because
// textentry.cpp instantiates multiple callers (InsertBefore in InsertCharacters, AddMultipleToTail
// in Undo/Redo/SetText); with only AddMultipleToTail in this split TU, /Ob3 folds GrowVector into
// InsertMultipleBefore instead of inlining InsertMultipleBefore into Undo/Redo.
template void CUtlVector<uchar32>::GrowVector(int);
template int CUtlVector<uchar32>::InsertBefore(int, const uchar32&);

namespace panorama {

// client.dll:0xb71200 (428 B, 5 chunks)
void CTextEntry::Redo() {
    if (m_vecRedo.Count() == 0)
        return;
    SaveUndoText();
    int nLast = m_vecRedo.Count() - 1;
    uchar32* pchText = m_vecRedo[nLast];
    m_bTextChanged = true;
    m_vecText.RemoveAll();
    int nLen = 0;
    while (pchText[nLen] != 0)
        ++nLen;
    m_vecText.AddMultipleToTail(nLen + 1, pchText);
    delete pchText;
    m_vecRedo.Remove(nLast);
    if (!m_bReadOnly) {
        m_nSelStart = -1;
        m_nSelEnd = -1;
        m_bDirtyFlagB1 = true;
    }
    if (m_nCursorPos > m_vecText.Count() - 1)
        m_nCursorPos = m_vecText.Count() - 1;
    m_bDirtyFlag41 = true;
    m_bDirtyFlag4C = true;
    m_pPanel->InvalidateSizeAndPosition();
}

// client.dll:0xb72060 (428 B, 5 chunks)
void CTextEntry::Undo() {
    if (m_vecUndo.Count() == 0)
        return;
    SaveRedoText();
    int nLast = m_vecUndo.Count() - 1;
    uchar32* pchText = m_vecUndo[nLast];
    m_bTextChanged = true;
    m_vecText.RemoveAll();
    int nLen = 0;
    while (pchText[nLen] != 0)
        ++nLen;
    m_vecText.AddMultipleToTail(nLen + 1, pchText);
    delete pchText;
    m_vecUndo.Remove(nLast);
    if (!m_bReadOnly) {
        m_nSelStart = -1;
        m_nSelEnd = -1;
        m_bDirtyFlagB1 = true;
    }
    if (m_nCursorPos > m_vecText.Count() - 1)
        m_nCursorPos = m_vecText.Count() - 1;
    m_bDirtyFlag41 = true;
    m_bDirtyFlag4C = true;
    m_pPanel->InvalidateSizeAndPosition();
}

} // namespace panorama
