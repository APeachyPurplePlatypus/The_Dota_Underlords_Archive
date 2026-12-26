// src: RTTI (.?AVCDebugAutoComplete@panorama@@; client.dll:0xb8d290, 389 B);
//      uses canonical source2/panorama/iuiengine.h, iuipanel.h, panel2d.h.
// guess: KeyData_t field layout and helper method name (ApplyAutoComplete).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

class IUIWindow {
public:
    virtual void Unk_0() = 0;
    virtual void Unk_1() = 0;
    virtual void Unk_2() = 0;
    virtual void Unk_3() = 0;
    virtual void Unk_4() = 0;
    virtual IUIPanel* GetRootPanel() = 0; // slot 5 (+0x28)
};

struct KeyData_t {
    uint32_t m_nEventType; // +0x00
    int32_t m_nKeyCode;    // +0x04
};

class CDebugAutoComplete : public CPanel2D {
public:
    virtual ~CDebugAutoComplete();
    bool OnKeyDown(const KeyData_t& code) override;       // src: client.dll:0xb8d290 (389 B)
    void ApplyAutoComplete(IUIPanelClient* pParentPanel); // src: client.dll:0xb8de90

    CPanel2D* GetTarget() {
        if (m_hTargetPanel.m_Handle == g_InvalidPanelHandle) {
            return nullptr;
        }
        if (!g_pUIEngine) {
            return nullptr;
        }
        IUIPanel* pPanel = g_pUIEngine->GetPanelPtr(m_hTargetPanel.m_Handle);
        if (pPanel) {
            return static_cast<CPanel2D*>(pPanel->ClientPtr());
        }
        m_hTargetPanel.m_Handle = g_InvalidPanelHandle;
        return nullptr;
    }

    CPanelPtr<CPanel2D> m_hTargetPanel; // +0x20
    bool m_bClosing;                    // +0x28
};
static_assert(offsetof(CDebugAutoComplete, m_hTargetPanel) == 0x20, "CDebugAutoComplete::m_hTargetPanel");
static_assert(offsetof(CDebugAutoComplete, m_bClosing) == 0x28, "CDebugAutoComplete::m_bClosing");

bool CDebugAutoComplete::OnKeyDown(const KeyData_t& code) {
    bool bHandled = CPanel2D::OnKeyDown(code);
    CPanel2D* pTarget = GetTarget();

    if (code.m_nKeyCode == 0x46) { // Escape
        m_bClosing = true;
        CPanel2D* pFocus = GetTarget();
        if (pFocus) {
            pFocus->m_pPanel->SetFocus();
        }
        delete this;
        return true;
    }
    if (code.m_nKeyCode == 0x58 || code.m_nKeyCode == 0x5a) { // Up / Down
        return bHandled;
    }
    if (code.m_nKeyCode == 0x43) { // Tab
        IUIPanel* pGrandParent = m_pPanel->GetParentWindow()->GetRootPanel()->GetParent();
        ApplyAutoComplete(pGrandParent ? pGrandParent->ClientPtr() : nullptr);
        return true;
    }
    if (code.m_nKeyCode == 0x40) { // Enter
        return false;
    }
    if (pTarget) {
        return pTarget->OnKeyDown(code);
    }
    return bHandled;
}

} // namespace panorama
