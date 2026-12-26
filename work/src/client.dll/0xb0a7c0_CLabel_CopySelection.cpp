// src: RTTI (.?AVCLabel@panorama@@), str "#UI_Paste_Selection" (client.dll:0xcc0928);
//      uses canonical source2/panorama/iuiengine.h and panel2d.h. (client.dll:0xb0a7c0, 123 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

class CLabel : public CPanel2D {
public:
    void CopySelection();                                // src: client.dll:0xb0a7c0
    CUtlString GetTextRange(int32_t nStart, int32_t nEnd); // src: guess - client.dll:0xb0b9c0

    CUtlString GetSelectedText() {
        if (m_nSelectionEnd == -1) {
            return CUtlString("");
        }
        return GetTextRange(m_nSelectionStart, m_nSelectionEnd);
    }

    uintptr_t m_aReserved[5];   // +0x20..+0x47
    bool m_bSelectionDirty;     // +0x48
    int32_t m_nSelectionStart;  // +0x4c
    int32_t m_nSelectionEnd;    // +0x50
};
static_assert(offsetof(CLabel, m_nSelectionStart) == 0x4c, "CLabel::m_nSelectionStart");
static_assert(offsetof(CLabel, m_nSelectionEnd) == 0x50, "CLabel::m_nSelectionEnd");

// client.dll:0xb0a7c0 (123 B)
void CLabel::CopySelection() {
    CUtlString strText = GetSelectedText();
    if (!strText.IsEmpty()) {
        UIEngine()->CopyToClipboard(strText.m_pString, "#UI_Paste_Selection");
    }
}

} // namespace panorama
