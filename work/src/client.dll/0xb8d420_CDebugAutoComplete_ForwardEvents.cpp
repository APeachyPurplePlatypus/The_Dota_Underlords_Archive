// src: RTTI (.?AVCDebugAutoComplete@panorama@@, client.dll:0xb8d420 154 B, 0xb8d4c0 154 B);
//      uses canonical source2/panorama/panel2d.h, iuiengine.h, iuipanel.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

class CDebugAutoComplete : public CPanel2D {
public:
    bool OnKeyUp(const KeyData_t& code) override;    // src: RTTI (.?AVCDebugAutoComplete@panorama@@, client.dll:0xb8d4c0, 154 B)
    bool OnKeyTyped(const KeyData_t& code) override; // src: RTTI (.?AVCDebugAutoComplete@panorama@@, client.dll:0xb8d420, 154 B)

    CPanelHandle m_hTargetPanel; // +0x20
};
static_assert(offsetof(CDebugAutoComplete, m_hTargetPanel) == 0x20, "CDebugAutoComplete::m_hTargetPanel");

// client.dll:0xb8d420 (154 B)
bool CDebugAutoComplete::OnKeyTyped(const KeyData_t& code) {
    bool bHandled = CPanel2D::OnKeyTyped(code);
    if (!(m_hTargetPanel == g_InvalidPanelHandle) && g_pUIEngine) {
        IUIPanel* pPanel = g_pUIEngine->GetPanelPtr(m_hTargetPanel);
        if (pPanel) {
            IUIPanelClient* pClient = pPanel->ClientPtr();
            if (pClient) {
                return pClient->OnKeyTyped(code);
            }
        } else {
            m_hTargetPanel = g_InvalidPanelHandle;
        }
    }
    return bHandled;
}

// client.dll:0xb8d4c0 (154 B)
bool CDebugAutoComplete::OnKeyUp(const KeyData_t& code) {
    bool bHandled = CPanel2D::OnKeyUp(code);
    if (!(m_hTargetPanel == g_InvalidPanelHandle) && g_pUIEngine) {
        IUIPanel* pPanel = g_pUIEngine->GetPanelPtr(m_hTargetPanel);
        if (pPanel) {
            IUIPanelClient* pClient = pPanel->ClientPtr();
            if (pClient) {
                return pClient->OnKeyUp(code);
            }
        } else {
            m_hTargetPanel = g_InvalidPanelHandle;
        }
    }
    return bHandled;
}

} // namespace panorama
