// src: RTTI (.?AVCDebugAutoComplete@panorama@@, vtable client.dll:0xcd6190);
//      EventInputFocusSet (client.dll:0xb8d010, 447 B), ShowNameSuggestions (client.dll:0xb8d560, 1023 B),
//      ShowValueSuggestions (client.dll:0xb8d960, 1323 B).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_ASSERTS
#include <float.h>
#include <string.h>

#include "source2/panorama/debug_style_block.h"
#include "source2/panorama/iuiwindow.h"
#include "source2/panorama_panel2d.h"
#include "source2/panorama_style_border.h"
#include "source2/tier1/utlsortvector.h"
#include "source2/tier1/utlstring.h"

extern "C" __declspec(dllimport) int _V_strncmp(const char* s1, const char* s2, int count); // src: imp:tier0.dll!_V_strncmp

namespace panorama {

// Comparator used by IUIStyleFactory::GetPropertyNames() sorted vector (inlined in client.dll:0xb8d670..0xb8d70b).
struct CStylePropertyNameLess {
    bool Less(const CUtlString& lhs, const CUtlString& rhs, void*) const {
        return strcmp(lhs.Get(), rhs.Get()) < 0;
    }
};

// client.dll:0xb8d010 (447 B)
bool CDebugAutoComplete::EventInputFocusSet(const CPanelPtr<IUIPanel>& hPanel) {
    if (!m_bClosing) {
        CPanel2D* pFocused = ToPanel2D(hPanel.GetUIPanel());
        if (pFocused) {
            if (pFocused == m_hTargetPanel.Get())
                return false;
            if (pFocused == this || pFocused->m_pPanel->IsDescendantOf(m_pPanel))
                return false;
        }

        m_bClosing = true;
        CPanel2D* pTarget = m_hTargetPanel.Get();
        if (pTarget) {
            if (ToPanel2D(m_pPanel->GetParentWindow()->UIWindowInput()->GetKeyFocusPanel()) != pTarget)
                pTarget->m_pPanel->RemoveStyleFlag(static_cast<EStyleFlags>(2));
        }
        delete this;
    }
    return false;
}

// client.dll:0xb8d560 (1023 B)
void CDebugAutoComplete::ShowNameSuggestions() {
    m_pPanel->RemoveAndDeleteChildren();
    const char* pchText = static_cast<CTextEntry*>(m_hTargetPanel.Get())->GetText();
    int nLen = static_cast<int>(strlen(pchText));
    if (nLen == 0) {
        m_bClosing = true;
        if (CPanel2D* pTarget = m_hTargetPanel.Get())
            pTarget->m_pPanel->SetFocus();
        delete this;
        return;
    }

    const CUtlSortVector<CUtlString, CStylePropertyNameLess>& vecNames =
        UIEngine()->UIStyleFactory()->GetPropertyNames();
    int i = vecNames.FindLessOrEqual(CUtlString(pchText));
    if (i == vecNames.InvalidIndex())
        i = 0;

    while (vecNames.IsValidIndex(i)) {
        int nCmp = _V_strncmp(vecNames[i].Get(), pchText, nLen);
        if (nCmp > 0)
            break;
        if (nCmp < 0) {
            ++i;
            continue;
        }
        CLabel* pLabel = new CLabel(this, nullptr);
        pLabel->SetText(vecNames[i].Get(), 0);
        pLabel->m_pPanel->SetSelectionPosition(-FLT_MAX, FLT_MAX);
        pLabel->m_pPanel->SetAcceptsFocus(true);
        ++i;
    }

    if (m_pPanel->GetChildCount() > 0) {
        GetChild(0)->m_pPanel->SetFocus();
        m_hTargetPanel.Get()->m_pPanel->AddStyleFlag(static_cast<EStyleFlags>(2));
    } else {
        m_bClosing = true;
        if (CPanel2D* pTarget = m_hTargetPanel.Get())
            pTarget->m_pPanel->SetFocus();
        delete this;
    }
}

// client.dll:0xb8d960 (1323 B)
void CDebugAutoComplete::ShowValueSuggestions(const char* pchPropertyName) {
    m_pPanel->RemoveAndDeleteChildren();
    const char* pchText = static_cast<CTextEntry*>(m_hTargetPanel.Get())->GetText();
    if (!pchText) {
        m_bClosing = true;
        if (CPanel2D* pTarget = m_hTargetPanel.Get())
            pTarget->m_pPanel->SetFocus();
        delete this;
        return;
    }

    CStyleSymbol symProp =
        UIEngine()->UIStyleFactory()->FindBasePropertySymbol(ParseStylePropertyName(pchPropertyName));
    if (symProp.m_nId == 0xFF) {
        m_bClosing = true;
        if (CPanel2D* pTarget = m_hTargetPanel.Get())
            pTarget->m_pPanel->SetFocus();
        delete this;
        return;
    }

    CStyleProperty* pProperty = UIEngine()->UIStyleFactory()->CreateStyleProperty(symProp);
    if (!pProperty) {
        m_bClosing = true;
        if (CPanel2D* pTarget = m_hTargetPanel.Get())
            pTarget->m_pPanel->SetFocus();
        delete this;
        return;
    }

    CUtlVector<CUtlString> vecSuggestions;
    pProperty->GetAutoCompleteValues(ParseStylePropertyName(pchPropertyName), pchText, &vecSuggestions);
    for (int i = 0; i < vecSuggestions.Count(); i++) {
        CLabel* pLabel = new CLabel(this, nullptr);
        pLabel->SetText(vecSuggestions[i].Get(), 0);
        pLabel->m_pPanel->SetSelectionPosition(-FLT_MAX, FLT_MAX);
        pLabel->m_pPanel->SetAcceptsFocus(true);
        if (i >= 100)
            break;
    }
    UIEngine()->UIStyleFactory()->FreeStyleProperty(pProperty);

    if (m_pPanel->GetChildCount() > 0) {
        GetChild(0)->m_pPanel->SetFocus();
        m_hTargetPanel.Get()->m_pPanel->AddStyleFlag(static_cast<EStyleFlags>(2));
    } else {
        m_bClosing = true;
        if (CPanel2D* pTarget = m_hTargetPanel.Get())
            pTarget->m_pPanel->SetFocus();
        delete this;
    }
}

} // namespace panorama
