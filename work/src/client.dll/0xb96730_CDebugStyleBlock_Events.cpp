// src: RTTI panorama::CDebugStyleBlock; its constructor (client.dll:0xb91790) registers these handlers for "TextEntrySubmit" and
//      "InputFocusLost" and "Activated"; str "PropRow", "PropName", "InsertRowButton", "DeleteRowButton", "LeftMargin", "ErrorBox".
//      guess: names of the methods. Area panorama.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/p5_panorama_buttons.h"
#include "source2/panorama/debug_style_block.h"
#include "source2/panorama/text_tooltip.h"
#include "source2/panorama_panel2d.h"
#include <string.h>

extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*); // src: imp:tier0.dll!V_stricmp_fast

namespace panorama {

// guess: name (as in 0xb54640_DispatchEvent_PanelEvents.cpp)
template <typename EVENT, typename... ARGS>
inline bool DispatchEvent(EVENT, IUIPanelClient* pTarget, ARGS... args) {
    if (!UIEngine()->AnyHandlerRegisteredForEvent(EVENT::s_symEvent))
        return false;
    return UIEngine()->DispatchEvent(EVENT::MakeEvent(pTarget, args...));
}

struct UpdateStyleInMemory {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d1ac
    static CUIEventType s_EventType;   // src: client.dll:0x104d1ac
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

extern CPanoramaSymbol g_symPanelTypeTextEntry; // src: client.dll:0x104cf10

inline CPanel2D* FindChildClient(CPanel2D* pParent, const char* pchID) {
    IUIPanel* pChild = pParent->m_pPanel->FindChild(pchID);
    if (pChild)
        return static_cast<CPanel2D*>(pChild->ClientPtr());
    return nullptr;
}

// guess: name. The position of a child client in its parent, -1 for null.
inline int GetChildIndex(CPanel2D* pParent, CPanel2D* pChild) {
    if (!pChild)
        return -1;
    return pParent->m_pPanel->GetChildIndex(pChild->UIPanel());
}

// client.dll:0xb94ba0
void CDebugStyleBlock::RemovePropertyError(CPanel2D* pPropRow) {
    int idx = -1;
    for (int i = 0; i < m_vecErrorRows.m_nSize; ++i) {
        if (m_vecErrorRows.m_pMemory[i] == pPropRow) {
            idx = i;
            break;
        }
    }
    if (idx != -1) {
        if (idx != m_vecErrorRows.m_nSize - 1)
            m_vecErrorRows.m_pMemory[idx] = m_vecErrorRows.m_pMemory[m_vecErrorRows.m_nSize - 1];
        --m_vecErrorRows.m_nSize;
    }
    CPanel2D* pLeftMargin = FindChildClient(pPropRow, "LeftMargin");
    CPanel2D* pErrorBox = FindChildClient(pLeftMargin, "ErrorBox");
    if (pErrorBox) {
        pErrorBox->m_pPanel->SetParent(nullptr);
        delete pErrorBox;
    }
}

// client.dll:0xb94fc0
CPanel2D* CDebugStyleBlock::InsertPropertyRow(CPanel2D* pBefore) {
    CPanel2D* pRow = CreatePropertyRow("", nullptr);
    CPanel2D* pSection = m_pPropertySection;
    IUIPanel* pBeforePanel = pBefore ? pBefore->UIPanel() : nullptr;
    pSection->m_pPanel->MoveChildBefore(pRow->UIPanel(), pBeforePanel);
    FindChildClient(pRow, "PropName")->m_pPanel->SetFocus();
    m_bRowsChanged = true;
    return pRow;
}

// client.dll:0xb95910. The row before the deleted one, or the second row, gets the focus; the section keeps one empty row.
void CDebugStyleBlock::DeletePropertyRow(CPanel2D* pPropRow) {
    if (m_pPropertySection->GetChildCount() > 1) {
        int nIndex = GetChildIndex(m_pPropertySection, pPropRow);
        CPanel2D* pNextRow = m_pPropertySection->GetChild(nIndex == 0 ? 1 : nIndex - 1);
        FindChildClient(pNextRow, "PropName")->m_pPanel->SetFocus();
    }
    UnregisterRowInputCapture(pPropRow);
    pPropRow->DeleteAsync(0.0f);
    m_bRowsChanged = true;
    if (m_pPropertySection->GetChildCount() == 0)
        FindChildClient(CreatePropertyRow("", nullptr), "PropName")->m_pPanel->SetFocus();
    DispatchEvent(UpdateStyleInMemory(), this);
}

// client.dll:0xb96160
bool CDebugStyleBlock::OnActivated(const CPanelPtr<IUIPanel>& hPanel) {
    CPanel2D* pButton = ToPanel2D(hPanel.Get());
    if (!pButton)
        return false;
    const char* pchID = pButton->m_pPanel->GetID();
    if (V_stricmp_fast(pchID, "InsertRowButton") == 0) {
        InsertPropertyRow(ToPanel2D(pButton->m_pPanel->FindAncestor("PropRow")));
        return true;
    }
    if (V_stricmp_fast(pchID, "DeleteRowButton") == 0) {
        DeletePropertyRow(ToPanel2D(pButton->m_pPanel->FindAncestor("PropRow")));
        return true;
    }
    return false;
}

// client.dll:0xb95e00. The row is committed when the focus leaves it, unless a suggestion panel is open.
bool CDebugStyleBlock::OnInputFocusLost(const CPanelPtr<IUIPanel>& hPanel) {
    if (m_hNameSuggestions.Get() || m_hValueSuggestions.Get())
        return false;
    return CommitPropertyRow(ToPanel2D(hPanel.Get()));
}

// client.dll:0xb96730
bool CDebugStyleBlock::OnTextEntrySubmit(const CPanelPtr<IUIPanel>& hPanel, const char* pchText) {
    return CommitPropertyRow(ToPanel2D(hPanel.Get()));
}

// client.dll:0xb98860
void CDebugStyleBlock::SetPropertyHelpTooltip(CPanel2D* pPropRow, const char* pchHelp) {
    CTextTooltip* pTooltip = nullptr;
    if (pchHelp[0] != '\0') {
        pTooltip = new CTextTooltip(m_pPanel->GetParentWindow(), nullptr, true);
        // The handle is a temporary: with a named variable the call of SetTooltip at the end is not a jump.
        pTooltip->SetOwnerPanel((CPanelPtr<IUIPanel>() = (pPropRow ? pPropRow->UIPanel() : nullptr)).m_Handle);
        pTooltip->SetText(pchHelp, 3);
    }
    pPropRow->SetTooltip(pTooltip);
}

// client.dll:0xb96340. A row whose name starts with '/' is a comment and has no value.
bool CDebugStyleBlock::OnTextEntryUpdate(const CPanelPtr<IUIPanel>& hPanel) {
    CPanel2D* pPanel = ToPanel2D(hPanel.Get());
    if (!pPanel)
        return false;
    CPanoramaSymbol symTextEntry = g_symPanelTypeTextEntry;
    if (pPanel->GetPanelType() != symTextEntry)
        return false;
    CTextEntry* pEntry = static_cast<CTextEntry*>(pPanel);
    if (strcmp("PropName", pEntry->m_pPanel->GetID()) == 0) {
        const char* pchName = pEntry->GetText();
        if (static_cast<int>(strlen(pchName)) == 1) {
            CPanel2D* pPropRow = ToPanel2D(pEntry->m_pPanel->FindAncestor("PropRow"));
            bool bHasValue = pchName[0] != '/';
            CTextEntry* pValue = static_cast<CTextEntry*>(FindChildClient(pPropRow, "PropValue"));
            pValue->m_pPanel->SetVisible(bHasValue);
            pValue->SetText("");
            FindChildClient(pPropRow, "PropColon")->m_pPanel->SetVisible(bHasValue);
            FindChildClient(pPropRow, "PropSemicolon")->m_pPanel->SetVisible(bHasValue);
        }
        CDebugAutoComplete* pSuggestions = m_hNameSuggestions.Get();
        if (!pSuggestions)
            {
                pSuggestions = new CDebugAutoComplete(pEntry, "#NameSuggestions");
                m_hNameSuggestions.SetClient(pSuggestions);
            }
        pSuggestions->ShowNameSuggestions();
    }
    if (strcmp("PropValue", pEntry->m_pPanel->GetID()) == 0) {
        IUIPanel* pRowPanel = pEntry->m_pPanel->FindAncestor("PropRow");
        CPanel2D* pPropRow = pRowPanel ? static_cast<CPanel2D*>(pRowPanel->ClientPtr()) : nullptr;
        if (pPropRow) {
            IUIPanel* pNamePanel = pPropRow->m_pPanel->FindChildTraverse("PropName");
            CTextEntry* pName = pNamePanel ? static_cast<CTextEntry*>(pNamePanel->ClientPtr()) : nullptr;
            if (pName) {
                CDebugAutoComplete* pSuggestions = m_hValueSuggestions.Get();
                if (!pSuggestions)
                    {
                pSuggestions = new CDebugAutoComplete(pEntry, "#NameSuggestions");
                m_hValueSuggestions.SetClient(pSuggestions);
            }
                pSuggestions->ShowValueSuggestions(pName->GetText());
            }
        }
    }
    m_bRowsChanged = true;
    return true;
}

} // namespace panorama
