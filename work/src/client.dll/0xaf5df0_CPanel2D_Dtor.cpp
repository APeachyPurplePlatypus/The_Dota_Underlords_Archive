// src: RTTI (.?AVCPanel2D@panorama@@); str "CPanel2D::~CPanel2D", "~CPanel2D - destroy members", "PanoramaUI".
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"
#include "source2/tier0/vprof.h"

namespace panorama {

// guess: the object at +0x18 is deleted with a size of one byte, so its class has no members.
struct PanelStyleContext_t {};

// client.dll:0xaf5df0
CPanel2D::~CPanel2D() {
    VPROF_BUDGET("CPanel2D::~CPanel2D", "PanoramaUI");

    if (UIEngine())
        UIEngine()->UnregisterForUnhandledEvents(this);

    if (m_pStyleContext) {
        delete static_cast<PanelStyleContext_t*>(m_pStyleContext);
        m_pStyleContext = nullptr;
    }

    IUIPanel* pParent = GetParentClient() ? GetParentClient()->UIPanel() : nullptr;

    if (m_pTooltip.Get()) {
        delete m_pTooltip.Get();
        m_pTooltip = CPanelPtr<CPanel2D>();
    }

    m_pPanel->Shutdown();
    UIEngine()->PanelDestroyed(m_pPanel, pParent);
    m_pPanel = nullptr;

    {
        VPROF_BUDGET("~CPanel2D - destroy members", "PanoramaUI");
    }
}

} // namespace panorama
