// src: class CGrid from RTTI (.?AVCGrid@panorama@@); str "CursorVisible" (through client.dll:0x104d230); the same code as the
//      handlers of CCarousel (client.dll:0xb17ab0, 0xb17b00). guess: names of the methods.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"

namespace panorama {

extern const char* g_pszGridCursorVisibleClass; // src: client.dll:0x104d230, "CursorVisible"

// client.dll:0xb9bc90
bool CGrid::OnWindowCursorHidden(IUIWindow* pWindow) {
    if (pWindow == m_pPanel->GetParentWindow())
        m_pPanel->RemoveClass(g_pszGridCursorVisibleClass);
    return false;
}

// client.dll:0xb9bce0
bool CGrid::OnWindowCursorShown(IUIWindow* pWindow) {
    if (pWindow == m_pPanel->GetParentWindow())
        m_pPanel->AddClass(g_pszGridCursorVisibleClass);
    return false;
}

} // namespace panorama
