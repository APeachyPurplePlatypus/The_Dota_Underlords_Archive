// src: RTTI (.?AVCDebugger@panorama@@ in client.dll, primary vtable 0xcbf580, secondary vtable 0xcbf800);
//      strings "file://{resources}/layout/debugger.xml", "InspectButton", "PaintInfo", "SaveButton",
//      "RevertButton", "DevInfo", "DebugLayout", "DebugSearchTextEntry";
//      event names from client.dll registrars (0x065040..0x06fd90).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_debugger.h"
#include "source2/panorama/multiple_base_delegate.h"

namespace panorama {

extern CPanoramaSymbol g_Event_Refresh;                     // src: client.dll:0x104c254
extern CPanoramaSymbol g_Event_InMemoryFileUpdate;          // src: client.dll:0x104c354
extern CPanoramaSymbol g_Event_InMemoryFilesSaved;          // src: client.dll:0x104c358
extern CPanoramaSymbol g_Event_ReloadStyleFile;             // src: client.dll:0x104c298
extern CPanoramaSymbol g_Event_JSConsoleOutput;             // src: client.dll:0x104c32c
extern CPanoramaSymbol g_Event_SetDebugTarget;              // src: client.dll:0x104ba00
extern CPanoramaSymbol g_Event_Activated;                   // src: client.dll:0x104c120
extern CPanoramaSymbol g_Event_OpenFileForEdit;             // src: client.dll:0x104ba04
extern CPanoramaSymbol g_Event_TextEntrySubmit;             // src: client.dll:0x104cee8
extern CPanoramaSymbol g_Event_TextEntryChanged;            // src: client.dll:0x104ceec
extern CPanoramaSymbol g_Event_PrevSearch;                  // src: client.dll:0x104ba20
extern CPanoramaSymbol g_Event_NextSearch;                  // src: client.dll:0x104ba1c
extern CPanoramaSymbol g_Event_UpdateJSConsolePriorHistory; // src: client.dll:0x104ba0c
extern CPanoramaSymbol g_Event_UpdateJSConsoleNextHistory;  // src: client.dll:0x104ba10
extern CPanoramaSymbol g_Event_RebuildDebugLayout;          // src: client.dll:0x104ba30

struct PanoramaDebuggerOpened {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104ba14
    static CUIEventType s_EventType;   // src: client.dll:0x104ba14
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// guess: name. Companion to UnregisterForUnhandledEvent in 0xb04f70_CDebugger_Selection.cpp.
template <class T, typename R, typename... Args>
inline void RegisterForUnhandledEvent(const CPanoramaSymbol& symEvent, T* pObject, R (T::*pfnMethod)(Args...)) {
    if (UIEngine())
        UIEngine()->RegisterForUnhandledEvent(symEvent, MakeMultipleBaseDelegate(pObject, pfnMethod));
}

// guess: name. Registers a panel event handler for a multiple-base panel class.
template <class T, typename R, typename... Args>
inline void RegisterEventHandler(const CPanoramaSymbol& symEvent, IUIPanelClient* pPanel, T* pObject, R (T::*pfnMethod)(Args...)) {
    if (UIEngine())
        UIEngine()->RegisterEventHandler(symEvent, pPanel, MakeMultipleBaseDelegate(pObject, pfnMethod));
}

// client.dll:0xb01840 (1837 B)
CDebugger::CDebugger(IUIWindow* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID) {
    m_pPanel->BLoadLayout("file://{resources}/layout/debugger.xml", false, false);

    m_pPickButton = FindChildInLayoutFile("InspectButton");
    m_pPaintInfoButton = FindChildInLayoutFile("PaintInfo");
    m_pReloadLayoutButton = FindChildInLayoutFile("SaveButton");
    bool bHasChangedSave = UIEngine()->UILayoutManager()->BHasChangedLayoutFiles();
    m_pReloadLayoutButton->m_pPanel->SetEnabled(bHasChangedSave);
    m_pSaveLayoutButton = FindChildInLayoutFile("RevertButton");
    bool bHasChangedRevert = UIEngine()->UILayoutManager()->BHasChangedLayoutFiles();
    m_pSaveLayoutButton->m_pPanel->SetEnabled(bHasChangedRevert);
    m_pDevInfoToggle = FindChildInLayoutFile("DevInfo");

    IUIPanel* pDebugLayoutPanel = m_pPanel->FindPanelInLayoutFile("DebugLayout");
    m_pDebugLayout = pDebugLayoutPanel ? static_cast<CDebugLayout*>(pDebugLayoutPanel->ClientPtr()) : nullptr;
    IUIPanel* pSearchEntryPanel = m_pPanel->FindPanelInLayoutFile("DebugSearchTextEntry");
    m_pSearchTextEntry = pSearchEntryPanel ? static_cast<CTextEntry*>(pSearchEntryPanel->ClientPtr()) : nullptr;

    m_pDebugLayout->m_pDebugPanel = this;
    m_pSearchTextEntry->m_bRaiseChangeEvents = true;

    m_bPicking = false;
    m_bLayoutBuilt = false;
    m_pPanel->SetAcceptsFocus(true);
    m_pPanel->SetFocus();
    m_iConsoleHistory = m_listConsoleHistory.InvalidIndex();

    RegisterForUnhandledEvent(g_Event_Refresh, this, &CDebugger::OnRefresh);
    RegisterForUnhandledEvent(g_Event_InMemoryFileUpdate, this, &CDebugger::OnInMemoryFileUpdate);
    RegisterForUnhandledEvent(g_Event_InMemoryFilesSaved, this, &CDebugger::OnInMemoryFilesSaved);
    RegisterForUnhandledEvent(g_Event_ReloadStyleFile, this, &CDebugger::OnReloadStyleFile);
    RegisterForUnhandledEvent(g_Event_JSConsoleOutput, this, &CDebugger::OnJSConsoleOutput);

    RegisterEventHandler(g_Event_SetDebugTarget, this, this, &CDebugger::OnSetDebugTarget);
    RegisterEventHandler(g_Event_Activated, this, this, &CDebugger::OnButtonActivated);
    RegisterEventHandler(g_Event_OpenFileForEdit, this, this, &CDebugger::OnOpenFileForEdit);
    RegisterEventHandler(g_Event_TextEntrySubmit, this, this, &CDebugger::OnTextEntrySubmit);
    RegisterEventHandler(g_Event_TextEntryChanged, this, this, &CDebugger::OnTextEntryChanged);
    RegisterEventHandler(g_Event_PrevSearch, this, this, &CDebugger::OnPrevSearch);
    RegisterEventHandler(g_Event_NextSearch, this, this, &CDebugger::OnNextSearch);
    RegisterEventHandler(g_Event_UpdateJSConsolePriorHistory, this, this, &CDebugger::OnUpdateJSConsolePriorHistory);
    RegisterEventHandler(g_Event_UpdateJSConsoleNextHistory, this, this, &CDebugger::OnUpdateJSConsoleNextHistory);
    RegisterEventHandler(g_Event_RebuildDebugLayout, this, this, &CDebugger::OnRebuildDebugLayout);

    DispatchEvent(PanoramaDebuggerOpened(), nullptr);
}

} // namespace panorama
