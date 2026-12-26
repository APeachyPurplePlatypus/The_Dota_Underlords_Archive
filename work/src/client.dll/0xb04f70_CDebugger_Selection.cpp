// src: event names from the registrars of the event types below; class from RTTI (.?AVCDebugger@panorama@@).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <float.h>
#include "include/panorama_debugger.h"
#include "include/panorama_style_text_layout.h"
#include "source2/tier0/basetypes.h"
#include "source2/tier1/utldelegate.h"

namespace panorama {

struct ActivateMainWindow {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c2ac
    static CUIEventType s_EventType;   // src: client.dll:0x104c2ac
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool arg0) {
        return new CUIEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0);
    }
};

struct ShowDebugDevInfo {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104ba08
    static CUIEventType s_EventType;   // src: client.dll:0x104ba08
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool bShow) {
        return new CUIEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, bShow);
    }
};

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
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, CPanel2D* pDebugTarget) {
        CPanelPtr<CPanel2D> hDebugTarget = PanelPtrFromClient(pDebugTarget);
        return new CUIEvent1<CPanelPtr<CPanel2D>>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, hDebugTarget);
    }
};

struct PanoramaDebuggerClosed {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104ba18
    static CUIEventType s_EventType;   // src: client.dll:0x104ba18
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

extern CPanoramaSymbol g_Event_Refresh;             // src: client.dll:0x104c254
extern CPanoramaSymbol g_Event_InMemoryFileUpdate;  // src: client.dll:0x104c354
extern CPanoramaSymbol g_Event_InMemoryFilesSaved;  // src: client.dll:0x104c358
extern CPanoramaSymbol g_Event_ReloadStyleFile;     // src: client.dll:0x104c298
extern CPanoramaSymbol g_Event_JSConsoleOutput;     // src: client.dll:0x104c32c

const EStyleFlags k_EStyleFlagInspected = static_cast<EStyleFlags>(0x20); // guess: name

// The delegate maker of tier1/utldelegate.h for a class with two bases, in the form the panorama headers pass on.
template <class T, typename R, typename... Args>
inline CUtlAbstractDelegate MakeMultipleBaseDelegate(T* pObject, R (T::*pfnMethod)(Args...)) {
    union {
        void (utldelegate::GenericClass::*m_pfnBound)();
        void* m_pfnCode;
    } cast;
    void* pThis = utldelegate::SimplifyMemFunc<sizeof(pfnMethod)>::Convert(pObject, pfnMethod, cast.m_pfnBound);
    return CUtlAbstractDelegate(pThis, cast.m_pfnCode);
}

// guess: name (public SDK: UnregisterForUnhandledEvent(event, pObject, pfnMethod)).
template <class T, typename R, typename... Args>
inline void StopListening(const CPanoramaSymbol& symEvent, T* pObject, R (T::*pfnMethod)(Args...)) {
    if (UIEngine())
        UIEngine()->UnregisterForUnhandledEvent(symEvent, MakeMultipleBaseDelegate(pObject, pfnMethod));
}

// client.dll:0xb01f70
CDebugger::~CDebugger() {
    if (m_hSelectedPanel.GetUIPanel())
        m_hSelectedPanel.Get()->RemoveStyleFlag(k_EStyleFlagInspected);
    if (m_bPicking) {
        UIEngine()->UIInputEngine()->RemoveInputListener(this);
        UIEngine()->UIInputEngine()->SetPanelPicking(false);
        m_bPicking = false;
    }
    StopListening(g_Event_Refresh, this, &CDebugger::OnRefresh);
    StopListening(g_Event_InMemoryFileUpdate, this, &CDebugger::OnInMemoryFileUpdate);
    StopListening(g_Event_InMemoryFilesSaved, this, &CDebugger::OnInMemoryFilesSaved);
    StopListening(g_Event_ReloadStyleFile, this, &CDebugger::OnReloadStyleFile);
    StopListening(g_Event_JSConsoleOutput, this, &CDebugger::OnJSConsoleOutput);
    DispatchEvent(PanoramaDebuggerClosed(), nullptr);
}

// client.dll:0xb02730
void CDebugger::StartPicking() {
    if (m_bPicking)
        return;

    SelectPanel(nullptr, true);
    UIEngine()->UIInputEngine()->AddInputListener(this);
    UIEngine()->UIInputEngine()->SetPanelPicking(true);
    m_bPicking = true;
    DispatchEvent(ActivateMainWindow(), nullptr, false);

    IUIWindow* pWindow = UIEngine()->GetFocusedWindow(nullptr);
    if (pWindow) {
        IUIPanel* pHovered = pWindow->UIWindowInput()->GetHoveredPanel();
        if (pHovered) {
            SelectPanel(pHovered, true);
        } else {
            const CUtlLinkedList<IUIPanel*, unsigned short>& listPanels = pWindow->GetPanels();
            if (listPanels.Count() > 0)
                SelectPanel(listPanels.Element(listPanels.Head()), true);
        }
    }
}

// client.dll:0xb037d0
float CDebugger::GetDebugLayoutSplit() {
    CUILength width;
    width.m_flValue = FLT_MIN;
    width.m_eType = 0;
    m_pDebugLayout->m_pPanel->AccessIUIStyle()->GetWidth(&width);
    return width.m_eType == k_EUILengthFillParentFlow ? width.m_flValue : 0.0f;
}

// client.dll:0xb05ee0
void CDebugger::SetDebugLayoutSplit(float flSplit) {
    IUIPanel* pDebugPanel = m_pPanel->FindPanelInLayoutFile("DebugPanel");
    if (!pDebugPanel)
        return;
    CPanel2D* pDebugClient = static_cast<CPanel2D*>(pDebugPanel->ClientPtr());
    if (!pDebugClient || flSplit < 0.1f)
        return;

    flSplit = Min(Max(flSplit, 0.1f), 0.9f);
    IUIPanelStyle* pLayoutStyle = m_pDebugLayout->m_pPanel->AccessIUIStyle();
    pLayoutStyle->SetWidth(MakeFillParentFlow(flSplit));
    IUIPanelStyle* pDebugStyle = pDebugClient->m_pPanel->AccessIUIStyle();
    pDebugStyle->SetWidth(MakeFillParentFlow(1.0f - flSplit));
}

// client.dll:0xb04f70
bool CDebugger::OnButtonActivated(const CPanelPtr<IUIPanel>& pPanel) {
    IUIPanel* pButtonPanel = pPanel.Get();
    CPanel2D* pButton = pButtonPanel ? static_cast<CPanel2D*>(pButtonPanel->ClientPtr()) : nullptr;
    if (pButton == m_pPickButton) {
        StartPicking();
        return true;
    }
    if (pButton == m_pPaintInfoButton) {
        UIEngine()->SetPaintCountTrackingEnabled(!UIEngine()->GetPaintCountTrackingEnabled());
        bool bShowInfo = UIEngine()->GetPaintCountTrackingEnabled();
        m_pPanel->SetHasClass("ShowPaintInfo", bShowInfo);
    }
    if (pButton == m_pReloadLayoutButton)
        UIEngine()->UILayoutManager()->Unk_02();
    if (pButton == m_pSaveLayoutButton)
        UIEngine()->UILayoutManager()->Unk_03();
    if (pButton == m_pDevInfoToggle) {
        bool bShow = m_pDevInfoToggle->m_pPanel->IsSelected();
        DispatchEvent(ShowDebugDevInfo(), this, bShow);
    }
    return false;
}

// guess: name. True when the handle refers to the panel; a handle that is set never matches null.
inline bool RefersToPanel(const CPanelPtr<IUIPanel>& hPanel, IUIPanel* pPanel) {
    if (!(hPanel.m_Handle == g_InvalidPanelHandle) && !pPanel)
        return false;
    return hPanel.GetUIPanel() == pPanel;
}

// client.dll:0xb05ba0
void CDebugger::SelectPanel(IUIPanel* pPanel, bool bChangeTarget) {
    if (pPanel && pPanel->GetParentWindow() == m_pPanel->GetParentWindow())
        pPanel = nullptr;

    if (!RefersToPanel(m_hSelectedPanel, pPanel)) {
        if (m_hSelectedPanel.Get())
            m_hSelectedPanel.Get()->RemoveStyleFlag(k_EStyleFlagInspected);
        m_hSelectedPanel = pPanel;
        if (pPanel)
            pPanel->AddStyleFlag(k_EStyleFlagInspected);
    }

    if (!pPanel || m_hTargetPanel.m_Handle == g_InvalidPanelHandle || (m_hTargetPanel.GetUIPanel() != pPanel && bChangeTarget)) {
        m_hTargetPanel = pPanel;
        IUIPanel* pSelected = m_hSelectedPanel.Get();
        CPanel2D* pDebugTarget = pSelected ? static_cast<CPanel2D*>(pSelected->ClientPtr()) : nullptr;
        DispatchEvent(SetDebugTarget(), nullptr, pDebugTarget);
    }
}

} // namespace panorama
