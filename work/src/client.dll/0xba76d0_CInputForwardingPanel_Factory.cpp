// src: RTTI (.?AVCInputForwardingPanel@panorama@@, vtable client.dll:0xcda4f8);
//      str "InputForwardingPanel" (panel factory registrar client.dll:0x071f80 -> 0xba76d0),
//      str "PanelLoaded" (event 0x104c0fc), str "targetid" (BSetProperty 0xba7600).
// guess: free-function name CreatePanel_CInputForwardingPanel, handler name EventPanelLoaded.
// Canonical panorama recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include "source2/panorama/panel2d.h"
#include "source2/tier1/utlstring.h"

namespace panorama {

extern CPanoramaSymbol g_symPanelType_CInputForwardingPanel; // src: client.dll:0x104d2b8 (str "InputForwardingPanel")
extern CPanoramaSymbol g_Event_PanelLoaded;                  // src: client.dll:0x104c0fc (str "PanelLoaded")

// src: RTTI (.?AVCInputForwardingPanel@panorama@@, sizeof 0x30, vtable client.dll:0xcda4f8)
class CInputForwardingPanel : public CPanel2D {
public:
    CInputForwardingPanel(CPanel2D* pParent, const char* pchPanelID)
        : CPanel2D(pParent, pchPanelID) {
        m_pPanel->SetAcceptsInput(true);
        if (!g_pUIEngine->HaveEventHandlersRegisteredForType(g_symPanelType_CInputForwardingPanel)) {
            if (g_pUIEngine)
                g_pUIEngine->RegisterPanelTypeEventHandler(
                    g_Event_PanelLoaded, g_symPanelType_CInputForwardingPanel,
                    UtlMakeDelegate(static_cast<CInputForwardingPanel*>(nullptr), &CInputForwardingPanel::EventPanelLoaded), false);
        }
    }
    virtual ~CInputForwardingPanel();

    bool EventPanelLoaded(); // src: client.dll:0xba77f0

    CUtlString m_strTargetID;             // +0x20
    CPanelPtr<CPanel2D> m_pForwardTarget; // +0x28
};
static_assert(offsetof(CInputForwardingPanel, m_strTargetID) == 0x20, "CInputForwardingPanel::m_strTargetID");
static_assert(offsetof(CInputForwardingPanel, m_pForwardTarget) == 0x28, "CInputForwardingPanel::m_pForwardTarget");
static_assert(sizeof(CInputForwardingPanel) == 0x30, "CInputForwardingPanel size");

// src: guess - panel factory registered for "InputForwardingPanel" (client.dll:0xba76d0, 278 B)
CPanel2D* CreatePanel_CInputForwardingPanel(const char* pchPanelID, IUIPanel* pParent) {
    return new CInputForwardingPanel(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

} // namespace panorama
