// src: RTTI (.?AVCUI_ContextMenu_Script@@ inherits panorama::CContextMenu; client.dll:0xb64d40, 131 B);
//      uses canonical source2/panorama/panel2d.h, iuiengine.h, iuipanel.h.
// guess: function and member names (DeleteContextMenu / m_pDismissEvent).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

extern "C" __declspec(dllimport) double V_atof(const char* pString);

namespace panorama {

class CContextMenu : public CPanel2D {
public:
    void DeleteAsync(float flDelay); // src: client.dll:0xaf6830
    void DeleteContextMenu();        // src: client.dll:0xb64d40

    CPanelPtr<CPanel2D> m_pTargetPanel;  // +0x20
    CPanelPtr<CPanel2D> m_pContentPanel; // +0x28
    IUIEvent* m_pDismissEvent;           // +0x30
};
static_assert(offsetof(CContextMenu, m_pDismissEvent) == 0x30, "CContextMenu::m_pDismissEvent");

void CContextMenu::DeleteContextMenu() {
    AddClass("Destructing");
    float flFadeoutTime = static_cast<float>(V_atof(GetLayoutDefine("ContextMenuFadoutTime")) + 0.05f);
    DeleteAsync(flFadeoutTime);
    if (m_pDismissEvent) {
        g_pUIEngine->DispatchEventAsync(flFadeoutTime, m_pDismissEvent);
        m_pDismissEvent = nullptr;
    }
}

} // namespace panorama
