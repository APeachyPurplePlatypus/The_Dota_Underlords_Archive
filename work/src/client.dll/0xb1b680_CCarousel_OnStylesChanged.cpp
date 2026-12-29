// src: RTTI (.?AVCCarousel@panorama@@ client.dll vtable 0xcc0dd0 slot 32 = OnStylesChanged);
//      panorama::IUIPanelStyle::GetFlowChildren (slot 86, +0x2b0), CPanel2D::ClearStyleProperty (0xaf63a0).
// Reconstructed Source 2 panorama::CCarousel::OnStylesChanged (client.dll:0xb1b680, 241 B, 3 chunks).
// Compiler: MSVC 14.29.30148 (`--profile valve --toolset 14.29.30148`, panorama flags).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"
#include "source2/panorama/iuipanelstyle.h"

namespace panorama {

extern CStyleSymbol g_SymPosition; // src: client.dll:0x1123146 (CStylePropertyPosition symbol); guess: name

static inline CStyleSymbol GetStyleSymbolPosition() {
    return g_SymPosition;
}

// client.dll:0xb1b680 (241 B, 3 chunks)
void CCarousel::OnStylesChanged() {
    if (m_pPanel->GetParent()) {
        m_pPanel->GetParent()->ClientPtr()->OnChildStylesChanged();
    }

    uint8_t eFlow;
    m_pPanel->AccessIUIStyle()->GetFlowChildren(&eFlow);
    if (m_bFlowChildrenNone && eFlow != 3) {
        for (int i = 0; i < GetChildCount(); ++i) {
            GetChild(i)->ClearStyleProperty(GetStyleSymbolPosition());
        }
    }
    m_bFlowChildrenNone = (eFlow == 3);
}

} // namespace panorama
