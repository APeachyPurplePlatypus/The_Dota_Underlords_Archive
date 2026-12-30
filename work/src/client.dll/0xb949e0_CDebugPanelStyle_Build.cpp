#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/debug_panel_style.h"
#include "source2/panorama/dispatch_event.h"
#include "source2/tier0/vprof.h"

namespace panorama {

// src: str "DebugStyleStatus" registered at 0x71410, RTTI CUIEvent1<bool> at vtable 0xcbf500
struct DebugStyleStatus {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d190
    static CUIEventType s_EventType; // src: client.dll:0x104d190

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool bActive) {
        return new CUIEvent1<bool>(s_EventType, pTarget->UIPanel(), bActive);
    }
};

void CDebugPanelStyle::Build() {
    VPROF_BUDGET("CDebugPanelStyle::Build", "PanoramaUI");
    m_pPanel->RemoveAndDeleteChildren();
    DispatchEvent(DebugStyleStatus(), this, true);

    if (!m_SelectedPanel.Get())
        return;

    AppendElementStyles();
    AppendCascadeStyles();
    AppendInheritedStyles();
    AppendAnimations();
}

} // namespace panorama
