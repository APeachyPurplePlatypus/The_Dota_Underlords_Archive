// src: RTTI (.?AVCTextEntry@panorama@@, client.dll); mirrors CTextEntry::SaveRedoText (0xb70d30).
// panorama::CTextEntry::SaveUndoText (client.dll:0xb70ed0, 421 B, 6 chunks)
// Kept in a separate TU from CTextEntry::Redo so /Ob3 preserves the out-of-line call.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include <string.h>

#include "source2/panorama_panel2d.h"

namespace panorama {

static const int k_nMaxUndoTexts = 64;

// client.dll:0xb70ed0 (421 B, 6 chunks)
void CTextEntry::SaveUndoText() {
    if (!m_bUndoEnabled)
        return;
    uchar32* pchText = new uchar32[m_vecText.Count() + 1];
    memcpy(pchText, m_vecText.Base(), m_vecText.Count() * sizeof(uchar32));
    pchText[m_vecText.Count()] = 0;
    m_vecUndo.AddToTail(pchText);
    if (m_vecUndo.Count() > k_nMaxUndoTexts) {
        delete[] m_vecUndo[0];
        m_vecUndo.Remove(0);
    }
}

} // namespace panorama
