// src: guess - CCarousel event handler registered by CCarousel::CCarousel (client.dll:0xb144f0);
//      uses canonical source2/panorama/iuipanel.h and panel2d.h. (client.dll:0xb17750, 87 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

class CCarousel : public CPanel2D {
public:
    bool OnFocusLost();         // src: guess - client.dll:0xb17750
    void ResetFocusState();     // src: guess - client.dll:0xb1bec0

    uintptr_t m_aReserved[27];  // +0x20..+0xf7
    bool m_bHasFocusOverride;   // +0xf8
    bool m_bFocusedFlag;        // +0xf9
};
static_assert(offsetof(CCarousel, m_bFocusedFlag) == 0xf9, "CCarousel::m_bFocusedFlag");

// client.dll:0xb17750 (87 B)
bool CCarousel::OnFocusLost() {
    if (!m_pPanel->BHasKeyFocus() && !m_pPanel->BHasDescendantKeyFocus() && m_bFocusedFlag) {
        m_pPanel->InvalidatePosition();
        ResetFocusState();
        m_bFocusedFlag = false;
    }
    return false;
}

} // namespace panorama
