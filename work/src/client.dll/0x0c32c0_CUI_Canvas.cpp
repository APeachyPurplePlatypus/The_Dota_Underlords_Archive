// src: RTTI (.?AVCUI_Canvas@@, .?AVCRenderPanel@panorama@@, .?AVCPanel2D@panorama@@ in client.dll)
//      str "oncanvasfirstlayout" @ 0xebdad8, "oncanvaslayout" @ 0xebdac8
// Reconstructed Source 2 CUI_Canvas methods (client.dll, 2 RVAs / +404 B):
//   GetParentPanel (0x0c32c0, 96 B),
//   OnLayoutChanged (0x93b050, 308 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_ui_canvas.h"

// client.dll:0x0c32c0 (96 B)
panorama::IUIPanel* CUI_Canvas::GetParentPanel() {
    if (GetParentClient()) {
        return GetParentClient()->m_pPanel;
    }
    return nullptr;
}

// client.dll:0x93b050 (308 B)
void CUI_Canvas::OnLayoutChanged(float flWidth, float flHeight) {
    static_cast<ICanvasPanelOps*>(static_cast<void*>(m_pPanel))->MarkLayoutDirty();
    if (flWidth > 0.0f && flHeight > 0.0f) {
        if (!m_bFirstLayoutDone) {
            static CCanvasPanelSym s_symFirst("oncanvasfirstlayout");
            static_cast<ICanvasPanelOps*>(static_cast<void*>(m_pPanel))->FirePanelEvent(s_symFirst);
            m_bFirstLayoutDone = true;
        } else {
            static CCanvasPanelSym s_symLayout("oncanvaslayout");
            static_cast<ICanvasPanelOps*>(static_cast<void*>(m_pPanel))->FirePanelEvent(s_symLayout);
        }
    }
}
