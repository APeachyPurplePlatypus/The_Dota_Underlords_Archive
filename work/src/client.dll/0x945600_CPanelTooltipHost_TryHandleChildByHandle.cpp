// src: RTTI (.?AVCUI_Tooltip_Base@@ neighbor client.dll:0x9457e0, 0x945920);
//      disasm client.dll:0x945600 (159 B), helper client.dll:0x945500, g_InvalidPanelHandle client.dll:0x1052a50, g_pUIEngine client.dll:0x1121670.
// src: guess - TryHandlePanelByHandle (resolves CPanelHandle, verifies parent == this, forwards to client.dll:0x945500).
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include "source2/panorama_panel2d.h"

namespace panorama {
extern IUIEngine* g_pUIEngine; // src: client.dll:0x1121670
}

class CPanelTooltipHost : public panorama::CPanel2D {
public:
    void HandleChildPanel(panorama::CPanel2D* pChild); // src: guess - client.dll:0x945500
    bool TryHandleChildByHandle(CPanelHandle& hPanel); // src: guess - client.dll:0x945600
};

// client.dll:0x945600 (159 B)
bool CPanelTooltipHost::TryHandleChildByHandle(CPanelHandle& hPanel) {
    if (hPanel == g_InvalidPanelHandle) {
        return false;
    }
    if (!panorama::g_pUIEngine) {
        return false;
    }
    panorama::IUIPanel* pPanel = panorama::g_pUIEngine->GetPanelPtr(hPanel);
    if (!pPanel) {
        hPanel = g_InvalidPanelHandle;
        return false;
    }
    panorama::CPanel2D* pChild = static_cast<panorama::CPanel2D*>(pPanel->ClientPtr());
    if (!pChild) {
        return false;
    }
    panorama::IUIPanel* pParentPanel = pChild->m_pPanel->GetParent();
    panorama::CPanel2D* pParent = pParentPanel ? static_cast<panorama::CPanel2D*>(pParentPanel->ClientPtr()) : nullptr;
    if (pParent != this) {
        return false;
    }
    HandleChildPanel(pChild);
    return true;
}
