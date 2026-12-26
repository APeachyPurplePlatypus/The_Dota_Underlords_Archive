// src: event names from the registrations in CPanel2D::InitPanel (client.dll:0xafa260): "AddStyleToEachChild",
//      "RemoveStyleFromEachChild", "PanelLoaded", "IfHasClassEvent", "IfNotHasClassEvent", "IfHoverOtherEvent",
//      "IfNotHoverOtherEvent"; str "onload". guess: the method names.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <float.h>
#include <string.h>
#include "source2/panorama_event.h"
#include "source2/panorama_panel2d.h"
#include "source2/panorama/iuiwindow.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

// src: imp:vstdlib.dll!V_SplitString
__declspec(dllimport) void V_SplitString(const char* pString, const char* pSeparator, CUtlVector<CUtlString>& outStrings, bool bIncludeEmptyStrings = false);

namespace panorama {

inline void DispatchCopy(IUIEvent* pEvent) { UIEngine()->DispatchEvent(pEvent->Clone()); }

// client.dll:0xaf6ac0
bool CPanel2D::EventAddClassToEachChild(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass) {
    CPanoramaSymbol symClass(pchClass);
    for (int i = 0; i < m_pPanel->GetChildCount(); ++i)
        ToPanel2D(m_pPanel->GetChild(i))->AddClass(symClass);
    return true;
}

// client.dll:0xaf8530
bool CPanel2D::EventRemoveClassFromEachChild(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass) {
    CPanoramaSymbol symClass(pchClass);
    for (int i = 0; i < m_pPanel->GetChildCount(); ++i)
        ToPanel2D(m_pPanel->GetChild(i))->RemoveClass(symClass);
    return true;
}

// client.dll:0xaf8190
bool CPanel2D::EventPanelLoaded(const CPanelPtr<IUIPanel>& pPanel) {
    IUIWindow* pWindow = m_pPanel->GetParentWindow();
    if (pWindow && pWindow->Unk_59()) {
        if (pWindow->Unk_59() == 2)
            m_pPanel->SetDisableFocusOnMouseDown(true);
        else if (m_pPanel->BAcceptsFocus() && !Unk_67() && m_pPanel->GetSelectionPositionXRaw() == -FLT_MAX &&
                 m_pPanel->GetSelectionPositionYRaw() == -FLT_MAX && m_pPanel->GetTabIndexRaw() == -FLT_MAX)
            m_pPanel->SetDisableFocusOnMouseDown(true);
    }

    static CPanoramaSymbol s_symOnLoad("onload");
    if (pPanel.Get() == m_pPanel)
        m_pPanel->DispatchPanelEvent(s_symOnLoad);
    return true;
}

// client.dll:0xaf70e0
bool CPanel2D::EventIfHasClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchClasses, IUIEvent* pEvent) {
    CUtlVector<CUtlString> vecClasses;
    V_SplitString(pchClasses, " ", vecClasses);
    for (int i = 0; i < vecClasses.Count(); ++i) {
        if (m_pPanel->HasClass(vecClasses[i].Get())) {
            DispatchCopy(pEvent);
            break;
        }
    }
    return true;
}

// client.dll:0xaf7370
bool CPanel2D::EventIfNotHasClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchClasses, IUIEvent* pEvent) {
    CUtlVector<CUtlString> vecClasses;
    V_SplitString(pchClasses, " ", vecClasses);
    for (int i = 0; i < vecClasses.Count(); ++i) {
        if (m_pPanel->HasClass(vecClasses[i].Get()))
            return true;
    }
    DispatchCopy(pEvent);
    return true;
}

// client.dll:0xaf7260
bool CPanel2D::DispatchIfHoverOther(const CPanelPtr<IUIPanel>& pPanel, const char* pchPanelID, IUIEvent* pEvent, bool bHovered) {
    bool bDispatch = !bHovered;
    if (pchPanelID && *pchPanelID) {
        IUIWindow* pWindow = m_pPanel->GetParentWindow();
        IUIWindowInput* pInput = pWindow ? pWindow->UIWindowInput() : nullptr;
        if (pInput) {
            for (IUIPanel* pHovered = pInput->GetHoveredPanel(); pHovered && pHovered->BHasHoverStyle(); pHovered = pHovered->GetParent()) {
                const char* pchHoveredID = pHovered->GetID();
                if (pchHoveredID && strcmp(pchPanelID, pchHoveredID) == 0) {
                    bDispatch = bHovered;
                    break;
                }
            }
        }
    }
    if (bDispatch)
        DispatchCopy(pEvent);
    return true;
}

} // namespace panorama
