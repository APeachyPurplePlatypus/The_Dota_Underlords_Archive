// src: RTTI (.?AVCUI_ContextMenu_Script@@ inherits panorama::CContextMenu; client.dll:0xb65500, 256 B);
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// guess: method and member names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

extern "C" __declspec(dllimport) double V_atof(const char* pString);

namespace panorama {

class CContextMenu : public CPanel2D {
public:
    virtual void OnDismissMenu(); // slot 79 (+0x278)

    bool OnDismissEvent(IUIPanel* pPanel, const char* pchEvent); // src: client.dll:0xb65500
    bool OnBaseDismissEvent(IUIPanel* pPanel, const char* pchEvent); // src: client.dll:0x074440

    bool BCanDismiss() {
        double flElapsed = g_pUIEngine->GetCurrentFrameTime() - m_flLastDismissTime;
        return flElapsed >= V_atof(GetLayoutDefine("ContextMenuFadoutTime"));
    }

    void CheckDismiss(const CPanelPtr<IUIPanel>& pPanel) {
        (void)pPanel;
        if (BCanDismiss()) {
            m_flLastDismissTime = g_pUIEngine->GetCurrentFrameTime();
            OnDismissMenu();
        }
    }

    CPanelPtr<CPanel2D> m_pTargetPanel;  // +0x20
    CPanelPtr<CPanel2D> m_pContentPanel; // +0x28
    IUIEvent* m_pDismissEvent;           // +0x30
    double m_flLastDismissTime;          // +0x38
};
static_assert(offsetof(CContextMenu, m_flLastDismissTime) == 0x38, "CContextMenu::m_flLastDismissTime");

bool CContextMenu::OnDismissEvent(IUIPanel* pPanel, const char* pchEvent) {
    if (BCanDismiss() && pPanel->ClientPtr() == this) {
        CPanelPtr<IUIPanel> selfPtr;
        selfPtr.Set(UIPanel());
        CheckDismiss(selfPtr);
        return true;
    }
    return OnBaseDismissEvent(pPanel, pchEvent);
}

} // namespace panorama
