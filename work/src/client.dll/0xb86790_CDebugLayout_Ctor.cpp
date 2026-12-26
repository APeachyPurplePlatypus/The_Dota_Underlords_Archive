// src: RTTI (.?AVCDebugLayout@panorama@@, vtable client.dll:0xcd5658, ctor client.dll:0xb86790,
//      1238 B across 3 contiguous chunks: 0xb86790..0xb86ba4 + 0xb86ba4..0xb86c5a + 0xb86c5a..0xb86c66);
//      str "file://{resources}/layout/debuglayout.xml"
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "include/panorama_dispatch_event.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlrbtree.h"

namespace panorama {

// Event symbols used by CDebugLayout (src: client.dll:0x0650b0 / 0xb03000 / 0xb20030 / 0xb73380)
extern CPanoramaSymbol g_Event_SetDebugTarget;        // src: client.dll:0x104ba00
extern CPanoramaSymbol g_Event_LayoutChangeA;         // src: client.dll:0x104c14c
extern CPanoramaSymbol g_Event_LayoutChangeB;         // src: client.dll:0x104c148
extern CPanoramaSymbol g_Event_StyleChange;           // src: client.dll:0x104c154
extern CPanoramaSymbol g_Event_PanelCreated;          // src: client.dll:0x104c158
extern CPanoramaSymbol g_Event_PanelDestroyed;        // src: client.dll:0x104c15c
extern CPanoramaSymbol g_Event_ChildListChanged;      // src: client.dll:0x104c160
extern CPanoramaSymbol g_Event_ShowDebugDevInfo;      // src: client.dll:0x104ba08
extern CPanoramaSymbol g_Event_BrowserGoToURL;        // src: client.dll:0x104c340
extern CPanoramaSymbol g_Event_Activated;             // src: client.dll:0x104c120
extern CPanoramaSymbol g_Event_ContextMenuRequested;  // src: client.dll:0x104c128
extern CPanoramaSymbol g_Event_FlushChangedPanels;    // src: client.dll:0x104d12c

// src: event type client.dll:0x104d130 (CUIEvent0)
struct DebugLayoutRebuildEvent {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d130
    static CUIEventType s_EventType;   // src: client.dll:0x104d130
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// src: public tier1/utlhashmap.h bitvec (matching client.dll:0xb867e5..0xb867e9)
struct CDebugLayoutBitVec {
    CDebugLayoutBitVec() { memset(this, 0, sizeof(*this)); }
    int32_t m_numBits;            // +0x00
    int32_t m_numInts;            // +0x04
    uint32_t m_iBitStringStorage; // +0x08
    uint32_t* m_pInt;             // +0x10
};
static_assert(sizeof(CDebugLayoutBitVec) == 0x18, "CDebugLayoutBitVec size");

// src: public tier1/utlhashmap.h layout for CDebugLayout::m_mapEntries (client.dll:0x0b8bc0, 0xb88ff0)
struct CDebugLayoutEntryMap {
    struct HashBucket_t {
        int m_iNode;
    };
    struct EntryValue_t {
        CPanelPtr<CPanel2D> m_hInspectedPanel;
        CPanelPtr<CPanel2D> m_hFirstRow;
        CPanelPtr<CPanel2D> m_hLastRow;
        CPanelPtr<CPanel2D> m_hExpandToggle;
        CPanelPtr<CPanel2D> m_hDetailRow;
    };
    struct Node_t {
        CPanelPtr<CPanel2D> m_key;
        EntryValue_t m_elem;
        int m_iNextNode;
    };

    CDebugLayoutEntryMap()
        : m_cElements(0),
          m_nMaxElement(0),
          m_nMinRehashedBucket(-1),
          m_nMaxRehashedBucket(-1) {
        m_iNodeFreeListHead = -1;
    }

    CUtlVector<HashBucket_t> m_vecHashBuckets;  // +0x00
    CDebugLayoutBitVec m_bitsMigratedBuckets;   // +0x18
    CUtlMemory<Node_t> m_memNodes;              // +0x30
    int m_iNodeFreeListHead;                    // +0x40
    int m_cElements;                            // +0x44
    int m_nMaxElement;                          // +0x48
    int m_nMinRehashedBucket;                   // +0x4c
    int m_nMaxRehashedBucket;                   // +0x50
    uint8_t m_bEqualityFunc;                    // +0x54
    uint8_t m_bHashFunc;                        // +0x55
};
static_assert(sizeof(CDebugLayoutEntryMap) == 0x58, "CDebugLayoutEntryMap size");

// src: guess - empty functor comparator for CDebugLayout changed-panel tree (+0x98)
struct CDebugLayoutPanelLess {
    CDebugLayoutPanelLess() {}
    CDebugLayoutPanelLess(int) {}
    bool operator()(const CPanelPtr<CPanel2D>& lhs, const CPanelPtr<CPanel2D>& rhs) const {
        return lhs.m_Handle.m_nIndex < rhs.m_Handle.m_nIndex;
    }
};

// src: RTTI .?AVCDebugLayout@panorama@@ (sizeof 0xf8, vtable client.dll:0xcd5658)
class CDebugLayout : public CPanel2D {
public:
    CDebugLayout(CPanel2D* pParent, const char* pchPanelID);
    ~CDebugLayout() override;

    // src: guess - event handler slots registered by constructor (client.dll:0xb8688f..0xb86b7f)
    bool OnSetDebugTarget();       // src: client.dll:0xb89940
    bool OnLayoutChangeA();        // src: client.dll:0xb89830 (ICF pair with OnLayoutChangeB)
    bool OnLayoutChangeB();        // src: client.dll:0xb89830 (ICF pair with OnLayoutChangeA)
    bool OnStyleChange();          // src: client.dll:0xb897b0
    bool OnPanelCreated();         // src: client.dll:0xb893d0
    bool OnPanelDestroyed();       // src: client.dll:0xb89450
    bool OnChildListChanged();     // src: client.dll:0xb894d0
    bool OnShowDebugDevInfo();     // src: client.dll:0xb89a60
    bool OnBrowserGoToURL();       // src: client.dll:0xb88f90
    bool OnRowActivated();         // src: client.dll:0xb88ff0
    bool OnContextMenuRequested(); // src: client.dll:0xb89580
    bool OnFlushChangedPanels();   // src: client.dll:0xb89a80
    bool OnRebuildTree();          // src: client.dll:0xb89dd0

    CPanel2D* m_pTargetPanel;                // +0x20
    CPanelPtr<IUIPanel> m_hHoverPanel;       // +0x28
    CPanelPtr<IUIPanel> m_hSelectedPanel;    // +0x30
    CDebugLayoutEntryMap m_mapEntries;       // +0x38
    bool m_bNeedsRebuild;                    // +0x90
    bool m_bHighlightEnabled;                // +0x91
    CUtlRBTree<CPanelPtr<CPanel2D>, int, CDebugLayoutPanelLess> m_treeChangedPanels; // +0x98
    int m_iSearchResult;                     // +0xc8
    CUtlString m_strSearch;                  // +0xd0
    CUtlString m_strFilter;                  // +0xd8
    CUtlVector<CPanelPtr<CPanel2D>> m_vecSearchResults; // +0xe0
};
static_assert(offsetof(CDebugLayout, m_mapEntries) == 0x38, "m_mapEntries");
static_assert(offsetof(CDebugLayout, m_bNeedsRebuild) == 0x90, "m_bNeedsRebuild");
static_assert(offsetof(CDebugLayout, m_treeChangedPanels) == 0x98, "m_treeChangedPanels");
static_assert(offsetof(CDebugLayout, m_iSearchResult) == 0xc8, "m_iSearchResult");
static_assert(offsetof(CDebugLayout, m_strSearch) == 0xd0, "m_strSearch");
static_assert(offsetof(CDebugLayout, m_vecSearchResults) == 0xe0, "m_vecSearchResults");
static_assert(sizeof(CDebugLayout) == 0xf8, "CDebugLayout size");

// src: RTTI .?AVCDebugLayout@panorama@@ (client.dll:0xb86790)
CDebugLayout::CDebugLayout(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID) {
    m_bNeedsRebuild = false;
    m_bHighlightEnabled = false;
    m_pPanel->LoadLayout("file://{resources}/layout/debuglayout.xml", false, false);
    m_pPanel->SetAcceptsInput(true);

    if (UIEngine())
        UIEngine()->RegisterForUnhandledEvent(g_Event_SetDebugTarget, UtlMakeDelegate(this, &CDebugLayout::OnSetDebugTarget));
    if (UIEngine())
        UIEngine()->RegisterForUnhandledEvent(g_Event_LayoutChangeA, UtlMakeDelegate(this, &CDebugLayout::OnLayoutChangeA));
    if (UIEngine())
        UIEngine()->RegisterForUnhandledEvent(g_Event_LayoutChangeB, UtlMakeDelegate(this, &CDebugLayout::OnLayoutChangeB));
    if (UIEngine())
        UIEngine()->RegisterForUnhandledEvent(g_Event_StyleChange, UtlMakeDelegate(this, &CDebugLayout::OnStyleChange));
    if (UIEngine())
        UIEngine()->RegisterForUnhandledEvent(g_Event_PanelCreated, UtlMakeDelegate(this, &CDebugLayout::OnPanelCreated));
    if (UIEngine())
        UIEngine()->RegisterForUnhandledEvent(g_Event_PanelDestroyed, UtlMakeDelegate(this, &CDebugLayout::OnPanelDestroyed));
    if (UIEngine())
        UIEngine()->RegisterForUnhandledEvent(g_Event_ChildListChanged, UtlMakeDelegate(this, &CDebugLayout::OnChildListChanged));
    if (UIEngine())
        UIEngine()->RegisterForUnhandledEvent(g_Event_ShowDebugDevInfo, UtlMakeDelegate(this, &CDebugLayout::OnShowDebugDevInfo));
    if (UIEngine())
        UIEngine()->RegisterEventHandler(g_Event_BrowserGoToURL, this, UtlMakeDelegate(this, &CDebugLayout::OnBrowserGoToURL));
    if (UIEngine())
        UIEngine()->RegisterEventHandler(g_Event_Activated, this, UtlMakeDelegate(this, &CDebugLayout::OnRowActivated));
    if (UIEngine())
        UIEngine()->RegisterEventHandler(g_Event_ContextMenuRequested, this, UtlMakeDelegate(this, &CDebugLayout::OnContextMenuRequested));
    if (UIEngine())
        UIEngine()->RegisterEventHandler(g_Event_FlushChangedPanels, this, UtlMakeDelegate(this, &CDebugLayout::OnFlushChangedPanels));
    if (UIEngine())
        UIEngine()->RegisterEventHandler(DebugLayoutRebuildEvent::s_symEvent, this, UtlMakeDelegate(this, &CDebugLayout::OnRebuildTree));

    DispatchEventAsync(0.01f, DebugLayoutRebuildEvent(), this);
}

} // namespace panorama
