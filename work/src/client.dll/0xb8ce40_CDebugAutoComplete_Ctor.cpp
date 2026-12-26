// src: RTTI (.?AVCDebugAutoComplete@panorama@@ in client.dll, vtable 0xcd6190);
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// src: RTTI - CDebugAutoComplete::CDebugAutoComplete (client.dll:0xb8ce40, 326 B).

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_symActivated;     // src: client.dll:0x104c120
extern CPanoramaSymbol g_symInputFocusSet; // src: client.dll:0x104c130

class CDebugAutoComplete : public CPanel2D {
public:
    CDebugAutoComplete(CPanel2D* pTarget, const char* pchPanelID);
    ~CDebugAutoComplete() override;

    void PositionMenu();                                            // src: guess - client.dll:0xb709d0
    bool EventActivated(const CPanelPtr<IUIPanel>& hPanel);         // src: guess - client.dll:0xb8d1d0
    bool EventInputFocusSet(const CPanelPtr<IUIPanel>& hPanel);     // src: guess - client.dll:0xb8d010

    CPanelPtr<CPanel2D> m_hTargetPanel; // +0x20
    bool m_bClosing;                    // +0x28
};
static_assert(offsetof(CDebugAutoComplete, m_hTargetPanel) == 0x20, "CDebugAutoComplete::m_hTargetPanel");
static_assert(offsetof(CDebugAutoComplete, m_bClosing) == 0x28, "CDebugAutoComplete::m_bClosing");

CDebugAutoComplete::CDebugAutoComplete(CPanel2D* pTarget, const char* pchPanelID)
    : CPanel2D(pTarget->m_pPanel->GetParentWindow(), pchPanelID),
      m_hTargetPanel(),
      m_bClosing(false) {
    m_pPanel->SetAcceptsFocus(true);
    {
        CPanoramaSymbol symLayout = pTarget->m_pPanel->GetLayoutFile();
        m_pPanel->SetLayoutFile(symLayout);
    }
    m_hTargetPanel.SetClient(pTarget);
    PositionMenu();

    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symActivated, this, UtlMakeDelegate(this, &CDebugAutoComplete::EventActivated));
    }
    if (UIEngine()) {
        UIEngine()->RegisterForUnhandledEvent(
            g_symInputFocusSet, UtlMakeDelegate(this, &CDebugAutoComplete::EventInputFocusSet));
    }
}

} // namespace panorama
