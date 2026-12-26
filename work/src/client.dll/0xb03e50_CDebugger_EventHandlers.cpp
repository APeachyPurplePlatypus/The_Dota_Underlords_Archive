// src: event names from the registrars of the events the constructor client.dll:0xb01890 registers; class from RTTI
// (.?AVCDebugger@panorama@@); strings "DebugSearchTextEntry", "JSConsoleInput", "search_index".
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_debugger.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pStr1, const char* pStr2); // src: imp:tier0.dll!V_stricmp_fast

namespace panorama {

// client.dll:0xb03e50
bool CDebugger::OnSetDebugTarget(const CPanelPtr<CPanel2D>& hPanel) {
    SelectPanel(hPanel.Get() ? hPanel.Get()->UIPanel() : nullptr, true);
    return true;
}

// client.dll:0xb04bd0
bool CDebugger::OnNextSearch() {
    m_pDebugLayout->FindNext();
    SetDialogVariable("search_index", m_pDebugLayout->m_iSearchResult + 1);
    return true;
}

// client.dll:0xb052d0
bool CDebugger::OnPrevSearch() {
    m_pDebugLayout->FindPrevious();
    SetDialogVariable("search_index", m_pDebugLayout->m_iSearchResult + 1);
    return true;
}

// client.dll:0xb05310
bool CDebugger::OnRebuildDebugLayout() {
    m_bLayoutBuilt = false;
    m_pDebugLayout->Rebuild(true);
    return true;
}

// client.dll:0xb053c0
bool CDebugger::OnReloadStyleFile() {
    bool bCanReload = UIEngine()->UILayoutManager()->BHasChangedLayoutFiles();
    m_pReloadLayoutButton->m_pPanel->SetEnabled(bCanReload);
    bool bCanSave = UIEngine()->UILayoutManager()->BHasChangedLayoutFiles();
    m_pSaveLayoutButton->m_pPanel->SetEnabled(bCanSave);
    return false;
}

// client.dll:0xb05440
bool CDebugger::OnTextEntryChanged(const CPanelPtr<IUIPanel>& hTextEntry) {
    if (!hTextEntry.Get()->GetID())
        return false;

    if (V_stricmp_fast(hTextEntry.Get()->GetID(), "DebugSearchTextEntry") == 0) {
        const char* pchText = m_pSearchTextEntry->GetText();
        if (!pchText || !pchText[0])
            m_pDebugLayout->SetSearchText(CUtlString(pchText));
    }
    return true;
}

// client.dll:0xb05a10
bool CDebugger::OnUpdateJSConsoleNextHistory() {
    m_iConsoleHistory = m_iConsoleHistory == m_listConsoleHistory.InvalidIndex() ? m_listConsoleHistory.InvalidIndex()
                                                                                 : m_listConsoleHistory.Next(m_iConsoleHistory);

    IUIPanel* pInputPanel = m_pPanel->FindChildTraverse("JSConsoleInput");
    CTextEntry* pInput = pInputPanel ? static_cast<CTextEntry*>(pInputPanel->ClientPtr()) : nullptr;
    if (m_iConsoleHistory == m_listConsoleHistory.InvalidIndex()) {
        pInput->SetText("");
    } else {
        pInput->SetText(m_listConsoleHistory.Element(m_iConsoleHistory).Get());
        pInput->SetCursorOffset(pInput->GetCharCount());
    }
    return true;
}

// client.dll:0xb05ad0
bool CDebugger::OnUpdateJSConsolePriorHistory() {
    int iPrior = m_iConsoleHistory == m_listConsoleHistory.InvalidIndex() ? m_listConsoleHistory.Tail()
                                                                          : m_listConsoleHistory.Previous(m_iConsoleHistory);
    if (iPrior != m_listConsoleHistory.InvalidIndex())
        m_iConsoleHistory = iPrior;

    IUIPanel* pInputPanel = m_pPanel->FindChildTraverse("JSConsoleInput");
    CTextEntry* pInput = pInputPanel ? static_cast<CTextEntry*>(pInputPanel->ClientPtr()) : nullptr;
    if (m_iConsoleHistory == m_listConsoleHistory.InvalidIndex()) {
        pInput->SetText("");
    } else {
        pInput->SetText(m_listConsoleHistory.Element(m_iConsoleHistory).Get());
        pInput->SetCursorOffset(pInput->GetCharCount());
    }
    return true;
}

} // namespace panorama
