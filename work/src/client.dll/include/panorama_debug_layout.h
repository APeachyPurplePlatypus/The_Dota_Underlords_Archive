#pragma once
// panorama::CDebugLayout, the panel tree of the debugger. src: RTTI .?AVCDebugLayout@panorama@@; bodies client.dll:0xb88ff0,
// 0xb8a2c0, 0xb8a910, 0xb8aaa0. guess: all member, struct and method names.
#include "panorama_dispatch_event.h"
#include "../../../include/source2/tier1/utlhashmap.h"
#include "../../../include/source2/tier1/utlmap.h"
#include "../../../include/source2/tier1/utlrbtree.h"

namespace panorama {

// One panel of the inspected tree and the rows that show it. src: value part of the map nodes (0x34 bytes, key 8, next index
// at +0x30) read by client.dll:0xb88ff0.
struct DebugTreeEntry_t {
    CPanelPtr<CPanel2D> m_hInspectedPanel; // +0x00
    CPanelPtr<CPanel2D> m_hFirstRow;       // +0x08
    CPanelPtr<CPanel2D> m_hLastRow;        // +0x10 the closing row; invalid until the children have rows
    CPanelPtr<CPanel2D> m_hExpandToggle;   // +0x18
    CPanelPtr<CPanel2D> m_hUnk20;          // +0x20 not read by the bodies above
};
static_assert(sizeof(DebugTreeEntry_t) == 0x28, "DebugTreeEntry_t size");

// guess: names. Whether a panel answers the search text; the row of the panel gets a class for it.
enum SearchMatch_t { k_SearchMatch_NoSearch = -1, k_SearchMatch_No = 0, k_SearchMatch_Yes = 1 };

struct PanelPtrEquals_t {
    bool operator()(const CPanelPtr<CPanel2D>& lhs, const CPanelPtr<CPanel2D>& rhs) const { return lhs.m_Handle == rhs.m_Handle; }
};

// guess: name. The width of a "W" in the font of a panel.
float MeasureCharacterWidth(CPanel2D* pPanel); // src: client.dll:0xb8ac10

class CDebugLayout : public CPanel2D {
public:
    void OnLayoutTraverse(float flFinalWidth, float flFinalHeight) override; // src: client.dll:0xb8bea0 (vtable slot 7)

    bool OnPanelStyleChanged(const CPanelPtr<IUIPanel>& hPanel);      // src: client.dll:0xb89830 (events StyleClassesChanged, StyleFlagsChanged; ICF pair)
    bool OnPanelStyleFlagsChanged(const CPanelPtr<IUIPanel>& hPanel); // src: client.dll:0xb89830 (ICF pair with OnPanelStyleChanged; registered in ctor 0xb86790)
    bool OnSetDebugTarget(const CPanelPtr<CPanel2D>& hPanel);       // src: client.dll:0xb89940 (event SetDebugTarget)
    bool OnRowActivated(const CPanelPtr<IUIPanel>& hPanel);         // src: client.dll:0xb88ff0
    bool OnContextMenuRequested(const CPanelPtr<IUIPanel>& hPanel); // src: client.dll:0xb89580 (event ContextMenuRequested)
    bool OnShowDebugDevInfo(bool bShow);                            // src: client.dll:0xb89a60 (event ShowDebugDevInfo)
    bool OnUpdateDirtyPanelInfo();                                  // src: client.dll:0xb89a80 (event UpdateDirtyPanelInfo)
    void SetExpanded(CPanel2D* pInspectedPanel, bool bExpand);      // src: client.dll:0xb8a2c0
    void ExpandToPanel(CPanel2D* pInspectedPanel);                  // src: client.dll:0xb87370
    int ExpandSelected(CPanel2D* pInspectedPanel, int nExpanded);   // src: client.dll:0xb8a800
    void Rebuild(bool bForce);                                      // src: client.dll:0xb88430
    int MatchSearchText(CPanel2D* pInspectedPanel);                 // src: client.dll:0xb8b6f0; a SearchMatch_t value
    void SetRowSearchClass(int eMatch, CPanel2D* pRow);             // src: client.dll:0xb88270
    void SetSearchText(const CUtlString& sText);                    // src: client.dll:0xb8c110
    void FindNext();                                                // src: client.dll:0xb8baa0
    void FindPrevious();                                            // src: client.dll:0xb8bfb0
    // Adds the row of a panel after the given row; returns the entry of the panel, null when it has one already.
    DebugTreeEntry_t* AddRow(CPanel2D* pInspectedPanel, CPanel2D* pAfterRow, int nDepth); // src: client.dll:0xb86d70
    CPanel2D* AddClosingRow(CPanel2D* pInspectedPanel, int nDepth);                       // src: client.dll:0xb87870
    void AddChildRows(CPanel2D* pInspectedPanel);                   // src: client.dll:0xb87510
    void UpdatePanelRow(CPanel2D* pRow, CPanel2D* pInspectedPanel, bool bHasChildren); // src: client.dll:0xb87a70
    DebugTreeEntry_t* FindEntry(CPanel2D* pInspectedPanel);         // src: client.dll:0xb8a910
    DebugTreeEntry_t* FindEntryOfRow(CPanel2D* pRow);               // src: client.dll:0xb8aaa0

    CPanel2D* m_pDebugPanel;              // +0x20 guess: name (parent panel hosting search dialog variables)
    CPanelPtr<CPanel2D> m_hSelectedPanel; // +0x28 guess: name (currently selected panel in the debugger)
    CPanelPtr<CPanel2D> m_hRootPanel;     // +0x30 guess: name (root panel of the inspected tree)
    CUtlHashMap<CPanelPtr<CPanel2D>, DebugTreeEntry_t, PanelPtrEquals_t> m_mapEntries; // +0x38
    bool m_bScrollToSelected;             // +0x90 guess: name (set by OnSetDebugTarget, consumed in OnLayoutTraverse)
    bool m_bShowDevInfo;                  // +0x91 guess: name (set by the event "ShowDebugDevInfo")
    CUtlRBTree<CPanelPtr<IUIPanel>, int, CDefLess<CPanelPtr<IUIPanel>>> m_treeDirtyPanels; // +0x98 panels whose rows need an update
    int m_iSearchResult;                  // +0xc8
    CUtlString m_sSearchText;             // +0xd0
    CUtlString m_sLastSearchText;         // +0xd8 guess: name (previous search text compared in SetSearchText)
    CUtlVector<CPanel2D*> m_vecSearchResults; // +0xe0 guess: name (matching panels collected in SetSearchText)
};
static_assert(offsetof(CDebugLayout, m_hSelectedPanel) == 0x28, "CDebugLayout::m_hSelectedPanel offset");
static_assert(offsetof(CDebugLayout, m_bShowDevInfo) == 0x91, "CDebugLayout::m_bShowDevInfo offset");
static_assert(offsetof(CDebugLayout, m_treeDirtyPanels) == 0x98, "CDebugLayout::m_treeDirtyPanels offset");
static_assert(offsetof(CDebugLayout, m_iSearchResult) == 0xc8, "CDebugLayout::m_iSearchResult offset");
static_assert(offsetof(CDebugLayout, m_sSearchText) == 0xd0, "CDebugLayout::m_sSearchText offset");
static_assert(offsetof(CDebugLayout, m_vecSearchResults) == 0xe0, "CDebugLayout::m_vecSearchResults offset");
static_assert(sizeof(CDebugLayout) == 0xf8, "CDebugLayout size");

} // namespace panorama
