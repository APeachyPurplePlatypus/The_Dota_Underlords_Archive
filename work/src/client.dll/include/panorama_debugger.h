#pragma once
// panorama::CDebugger, the panel inspector window. src: RTTI .?AVCDebugger@panorama@@; bodies client.dll:0xb03e50..0xb05ed0.
// The On... handlers carry the names of the events the constructor client.dll:0xb01890 registers them for.
// guess: names of the members, the listener interface and the other methods.
#include "../../../include/source2/panorama/iuiinputengine.h"
#include "../../../include/source2/panorama/iuilayoutmanager.h"
#include "../../../include/source2/panorama/iuiwindow.h"
#include "../../../include/source2/panorama_panel2d.h"
#include "../../../include/source2/tier1/utllinkedlist.h"
#include "panorama_debug_layout.h"
#include "panorama_dispatch_event.h"

namespace panorama {

// src: RTTI .?AVIInputCapture@panorama@@, .?AVCDefaultInputCapture@panorama@@ (class hierarchy of CDebugger, client.dll:0xcbf800).
class IInputCapture {
public:
    virtual bool OnInputPickPanel(IUIPanel* pPanel) = 0;
};
class CDefaultInputCapture : public IInputCapture {};

class CDebugger : public CPanel2D, public CDefaultInputCapture {
public:
    CDebugger(IUIWindow* pParent, const char* pchPanelID);           // src: client.dll:0xb01840
    bool OnSetDebugTarget(const CPanelPtr<CPanel2D>& hPanel);        // src: client.dll:0xb03e50
    bool OnJSConsoleOutput(const CPanelPtr<IUIPanel>& hContextPanel, const char* pchText); // src: client.dll:0xb042b0
    bool OnNextSearch();                                             // src: client.dll:0xb04bd0
    bool OnOpenFileForEdit(const char* pchFile, int nLine, int nCol, int nArg3); // src: client.dll:0xb04c10
    bool OnButtonActivated(const CPanelPtr<IUIPanel>& pPanel);       // src: client.dll:0xb04f70 (event Activated)
    bool OnPrevSearch();                                             // src: client.dll:0xb052d0
    bool OnRebuildDebugLayout();                                     // src: client.dll:0xb05310
    bool OnReloadStyleFile();                                        // src: client.dll:0xb053c0
    bool OnTextEntryChanged(const CPanelPtr<IUIPanel>& hTextEntry);  // src: client.dll:0xb05440
    bool OnTextEntrySubmit(const CPanelPtr<IUIPanel>& hTextEntry, const char* pchText); // src: client.dll:0xb05560 guess: parameter types
    bool OnUpdateJSConsoleNextHistory();                             // src: client.dll:0xb05a10
    bool OnUpdateJSConsolePriorHistory();                            // src: client.dll:0xb05ad0
    virtual ~CDebugger();                                            // src: client.dll:0xb01f70
    bool OnRefresh();                                                // src: client.dll:0xb05330
    bool OnInMemoryFileUpdate(const char* pchFile, const void* pData, uint32_t cubData); // src: client.dll:0xb04220 guess: parameter types
    bool OnInMemoryFilesSaved(const char* pchFile, const void* pData, uint32_t cubData); // src: client.dll:0xb04260 guess: parameter types
    void StartPicking();                                             // src: client.dll:0xb02730
    float GetDebugLayoutSplit();                                     // src: client.dll:0xb037d0
    void SetDebugLayoutSplit(float flSplit);                         // src: client.dll:0xb05ee0
    void SelectPanel(IUIPanel* pPanel, bool bChangeTarget);          // src: client.dll:0xb05ba0
    bool OnInputPickPanel(IUIPanel* pPanel) override;                // src: client.dll:0xb03fc0

    CPanelPtr<IUIPanel> m_hSelectedPanel; // +0x28
    CPanelPtr<IUIPanel> m_hTargetPanel;   // +0x30
    CPanelPtr<IUIPanel> m_hConsoleContext; // +0x38 the panel whose script context the console lines come from
    bool m_bPicking;                      // +0x40
    bool m_bLayoutBuilt;                  // +0x41
    int m_iConsoleHistory;                // +0x44 shown entry of the history, -1 for none
    CUtlLinkedList<CUtlString, int> m_listConsoleHistory; // +0x48
    CPanel2D* m_pPickButton;              // +0x78
    CPanel2D* m_pPaintInfoButton;         // +0x80
    CPanel2D* m_pReloadLayoutButton;      // +0x88
    CPanel2D* m_pSaveLayoutButton;        // +0x90
    CPanel2D* m_pDevInfoToggle;           // +0x98
    CDebugLayout* m_pDebugLayout;         // +0xa0
    CTextEntry* m_pSearchTextEntry;       // +0xa8
};
static_assert(offsetof(CDebugger, m_hSelectedPanel) == 0x28, "CDebugger::m_hSelectedPanel offset");
static_assert(offsetof(CDebugger, m_iConsoleHistory) == 0x44, "CDebugger::m_iConsoleHistory offset");
static_assert(offsetof(CDebugger, m_listConsoleHistory) == 0x48, "CDebugger::m_listConsoleHistory offset");
static_assert(offsetof(CDebugger, m_pPickButton) == 0x78, "CDebugger::m_pPickButton offset");
static_assert(offsetof(CDebugger, m_pSearchTextEntry) == 0xa8, "CDebugger::m_pSearchTextEntry offset");

} // namespace panorama
