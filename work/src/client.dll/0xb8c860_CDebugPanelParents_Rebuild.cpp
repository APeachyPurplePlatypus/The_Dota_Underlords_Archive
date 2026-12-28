// src: RTTI (.?AVCDebugPanelParents@panorama@@, vtable client.dll:0xcd5ee0; dtor 0xb8c760);
//      strings "SelectedPanelName" (0xcd6158), "<" (0xe39be0); event "SetDebugTarget" (0x104ba00).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <float.h>
#include "include/p5_panorama_buttons.h"
#include "source2/panorama_panel2d.h"

namespace panorama {

bool GetPanelSelector(char* pchOut, uint32_t nOutSize, IUIPanel* pPanel); // src: client.dll:0xb03650

// guess: name. The handle of a panel, invalid for null.
inline CPanelPtr<CPanel2D> PanelPtrFromClient(CPanel2D* pPanel) {
    CPanelPtr<CPanel2D> ptr;
    IUIPanel* pUIPanel = pPanel ? pPanel->UIPanel() : nullptr;
    if (pUIPanel)
        ptr.m_Handle = UIEngine()->GetPanelHandle(pUIPanel);
    else
        ptr.m_Handle = g_InvalidPanelHandle;
    return ptr;
}

struct SetDebugTarget {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104ba00
    static CUIEventType s_EventType;   // src: client.dll:0x104ba00
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, CPanelPtr<CPanel2D> hDebugTarget) {
        return new CUIEvent1<CPanelPtr<CPanel2D>>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, hDebugTarget);
    }
};

// src: RTTI .?AVCDebugPanelParents@panorama@@ (sizeof 0x30; dtor client.dll:0xb8c760, Rebuild client.dll:0xb8c860)
class CDebugPanelParents : public CPanel2D {
public:
    void Rebuild(); // src: client.dll:0xb8c860 (838 B) // guess: name

    CPanelPtr<CPanel2D> m_hSelectedPanel; // +0x20 // guess: name
    bool m_bRebuilding;                   // +0x28 // guess: name
};
static_assert(sizeof(CDebugPanelParents) == 0x30, "CDebugPanelParents size");

// client.dll:0xb8c860 (838 B, 3 chunks)
void CDebugPanelParents::Rebuild() {
    if (m_bRebuilding)
        return;

    m_bRebuilding = true;
    m_pPanel->RemoveAndDeleteChildren();

    CPanel2D* pSelected = m_hSelectedPanel.Get();
    m_pPanel->SetVisible(pSelected != nullptr);
    if (pSelected) {
        char szSelector[1024];
        GetPanelSelector(szSelector, sizeof(szSelector), pSelected->UIPanel());
        CLabel* pSelectedLabel = new CLabel(this, "SelectedPanelName");
        pSelectedLabel->SetText(szSelector, 0);

        for (CPanel2D* pParent = pSelected->GetParentClient(); pParent; pParent = pParent->GetParentClient()) {
            CLabel* pSep = new CLabel(this, nullptr);
            pSep->SetText("<", 0);

            CButton* pBtn = new CButton(this, nullptr);
            CPanelPtr<CPanel2D> hParent = PanelPtrFromClient(pParent);
            pBtn->m_pPanel->SetTabIndex(FLT_MAX);
            pBtn->SetOnActivate(SetDebugTarget::MakeEvent(this, hParent));

            CLabel* pLabel = new CLabel(pBtn, nullptr);
            GetPanelSelector(szSelector, sizeof(szSelector), pParent->UIPanel());
            pLabel->SetText(szSelector, 0);
        }
    }

    m_bRebuilding = false;
}

} // namespace panorama
