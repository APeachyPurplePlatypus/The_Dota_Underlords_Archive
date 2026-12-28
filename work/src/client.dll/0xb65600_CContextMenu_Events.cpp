// src: RTTI (.?AVCContextMenu@panorama@@, .?AV?$CUIPanelEvent1@PEAVIUIEvent@panorama@@@panorama@@),
//      str "ContextMenuFadoutTime" @ client.dll:0xcd1460, "ContextMenuBody" @ 0xcd1488, "Button%d" @ 0xebdd38.
// panorama::CContextMenu methods (client.dll:0xb64b30 525 B, 0xb65600 271 B, 0xb65710 362 B).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_ui_context_menu.h"
#include "source2/panorama/button.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama_event.h"
#include "source2/panorama_panel2d.h"
#include "source2/tier1/fmtstr.h"

extern "C" __declspec(dllimport) double V_atof(const char* pString);

namespace panorama {

struct ContextMenuEventDirect {
    static CUIEventType s_EventType; // src: client.dll:0x104ce64

    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, IUIEvent* pEvent) {
        return new CUIPanelEvent1<IUIEvent*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, pEvent);
    }
};

// client.dll:0xb64b30 (525 B, 6 chunks)
CButton* CContextMenu::AddSimpleButton(const char* pchText, IUIEvent* pEvent) {
    IUIPanel* pBodyPanel = m_pPanel->FindChildInLayoutFile("ContextMenuBody");
    if (!pBodyPanel)
        return nullptr;
    CPanel2D* pBody = static_cast<CPanel2D*>(pBodyPanel->ClientPtr());
    if (!pBody)
        return nullptr;
    int nChildren = pBody->m_pPanel->GetChildCount();
    CFmtStr fmt("Button%d", nChildren);
    CButton* pButton = new CButton(pBody, fmt.Access());
    pButton->m_pPanel->SetAcceptsFocus(true);
    if (pEvent) {
        pButton->SetOnActivate(ContextMenuEventDirect::MakeEvent(pBody, pEvent));
    } else {
        pButton->m_pPanel->SetEnabled(false);
    }
    CLabel* pLabel = new CLabel(pButton, nullptr);
    pLabel->SetText(pchText, 3);
    if (nChildren == 0) {
        pBody->m_pPanel->SetDefaultFocus(fmt.Access());
    }
    return pButton;
}

// client.dll:0xb65600 (271 B, 5 chunks)
bool CContextMenu::OnContextMenuEvent(const CPanelPtr<IUIPanel>& pPanel, IUIEvent* pEvent) {
    (void)pPanel;
    if (UIEngine()->GetCurrentFrameTime() - m_flLastDismissTime >= m_flDismissDelay) {
        CPanelPtr<IUIPanel> selfPtr;
        selfPtr.Set(UIPanel());
        (void)selfPtr;
        if (UIEngine()->GetCurrentFrameTime() - m_flLastDismissTime >= V_atof(GetLayoutDefine("ContextMenuFadoutTime"))) {
            m_flLastDismissTime = UIEngine()->GetCurrentFrameTime();
            OnDismissMenu();
        }
        if (!pEvent)
            return false;
        UIEngine()->DispatchEventAsync(m_flDismissDelay, pEvent->Clone());
    }
    return true;
}

// client.dll:0xb65710 (362 B, 5 chunks)
bool CContextMenu::OnContextMenuEventFromString(const CPanelPtr<IUIPanel>& pPanel, const char* pchEvent) {
    (void)pPanel;
    if (UIEngine()->GetCurrentFrameTime() - m_flLastDismissTime >= m_flDismissDelay) {
        CPanelPtr<IUIPanel> selfPtr;
        selfPtr.Set(UIPanel());
        (void)selfPtr;
        if (UIEngine()->GetCurrentFrameTime() - m_flLastDismissTime >= V_atof(GetLayoutDefine("ContextMenuFadoutTime"))) {
            m_flLastDismissTime = UIEngine()->GetCurrentFrameTime();
            OnDismissMenu();
        }
        IUIEvent* pEvent = UIEngine()->CreateEventFromString(m_pTargetPanel.Get()->UIPanel(), pchEvent, &pchEvent);
        if (!pEvent)
            return false;
        UIEngine()->DispatchEventAsync(m_flDismissDelay, pEvent);
    }
    return true;
}

} // namespace panorama
