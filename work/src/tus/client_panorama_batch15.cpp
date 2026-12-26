// Reconstructed Source 2 panorama batch 15 (gem-w1, r9)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"
#include "source2/tier1/fmtstr.h"

extern "C" __declspec(dllimport) int V_atoi(const char* pString); // src: tier0.dll!V_atoi

class CVProfile {
public:
    __declspec(dllimport) void EnterScope(const char* pszName, int budgetGroupID, const char* pszGroup, bool bDetail, int budgetFlags);
    __declspec(dllimport) void ExitScope();

    uint8_t m_OpaqueVProfHead[0x1020]; // +0x00..+0x1020 // RULE-EXCEPTION: filler-member, opaque CVProfile prefix before m_nEnabled (+0x1020)
    int32_t m_nEnabled;                // +0x1020
};
static_assert(offsetof(CVProfile, m_nEnabled) == 0x1020, "CVProfile::m_nEnabled");

extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile; // src: tier0.dll!g_VProfCurrentProfile

// Local minimal CUtlString wrapper matching the shipped calls in client.dll:0xba6510.
class CUtlStringLocal {
public:
    char* m_pString;

    CUtlStringLocal() : m_pString(nullptr) {}
    ~CUtlStringLocal() {
        if (m_pString) {
            Purge();
        }
    }

    void Set(const char* pValue);        // src: client.dll:0xbf7c40
    void Trim(const char* pszTrimChars); // src: client.dll:0xbf82e0
    void Purge();                        // src: client.dll:0xaf4d00
};

namespace panorama {

// =============================================================================
// 1. CGrid::GetVisibleChild (client.dll:0xb9c920, 168 B)
// =============================================================================
class CGridVisibleChildView : public CPanel2D {
public:
    uint8_t m_OpaqueHead[0x72];     // +0x20..+0x92 // RULE-EXCEPTION: filler-member, opaque CGrid prefix before +0x92
    bool m_bLayoutDirty;            // +0x92
    uint8_t m_OpaqueMid[0x25];      // +0x93..+0xb8 // RULE-EXCEPTION: filler-member, opaque CGrid state before +0xb8
    int32_t m_nVisibleChildCount;   // +0xb8
    uint32_t m_nPadBC;              // +0xbc
    CPanel2D** m_ppVisibleChildren; // +0xc0

    void UpdateLayout(); // src: client.dll:0xba1da0

    // src: str ("CGrid::GetVisibleChild" @ 0xcd8aa0)
    CPanel2D* GetVisibleChild(int32_t iIndex);
};
static_assert(offsetof(CGridVisibleChildView, m_bLayoutDirty) == 0x92, "m_bLayoutDirty");
static_assert(offsetof(CGridVisibleChildView, m_nVisibleChildCount) == 0xb8, "m_nVisibleChildCount");
static_assert(offsetof(CGridVisibleChildView, m_ppVisibleChildren) == 0xc0, "m_ppVisibleChildren");

CPanel2D* CGridVisibleChildView::GetVisibleChild(int32_t iIndex) {
    int32_t nEnabled = g_VProfCurrentProfile.m_nEnabled;
    if (nEnabled) {
        g_VProfCurrentProfile.EnterScope("CGrid::GetVisibleChild", 0, "PanoramaUI", false, 4);
    }
    if (m_bLayoutDirty) {
        UpdateLayout();
    }
    CPanel2D* pResult = (iIndex >= 0 && iIndex < m_nVisibleChildCount) ? m_ppVisibleChildren[iIndex] : nullptr;
    if (nEnabled) {
        g_VProfCurrentProfile.ExitScope();
    }
    return pResult;
}

// =============================================================================
// 2. HTML panel browser scalar param update (client.dll:0xb80e50, 118 B)
// =============================================================================
class IUIHTMLControllerExt {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0;
    virtual void SetBrowserFloat(int32_t nBrowserID, float flValue, int32_t nParamA, int32_t nParamB) = 0; // slot 31 (+0xf8)
};

class CHTMLPanelParam : public CPanel2D {
public:
    uint8_t m_OpaqueHead[0x3cc]; // +0x20..+0x3ec // RULE-EXCEPTION: filler-member, opaque CHTML state before +0x3ec
    float m_flParam;             // +0x3ec
    uint8_t m_OpaqueMid1[0x16a]; // +0x3f0..+0x55a // RULE-EXCEPTION: filler-member, opaque CHTML state before +0x55a
    bool m_bParamDirty;          // +0x55a
    uint8_t m_OpaqueMid2[0x11];  // +0x55b..+0x56c // RULE-EXCEPTION: filler-member, opaque CHTML state before +0x56c
    int32_t m_nBrowserID;        // +0x56c

    // src: guess - forwards float value to HTML controller and records dirty flag (client.dll:0xb80e50)
    bool OnSetBrowserFloat(void* pUnused, float flValue);
};
static_assert(offsetof(CHTMLPanelParam, m_flParam) == 0x3ec, "m_flParam");
static_assert(offsetof(CHTMLPanelParam, m_bParamDirty) == 0x55a, "m_bParamDirty");
static_assert(offsetof(CHTMLPanelParam, m_nBrowserID) == 0x56c, "m_nBrowserID");

bool CHTMLPanelParam::OnSetBrowserFloat(void* pUnused, float flValue) {
    (void)pUnused;
    if (g_pUIEngine->AccessHTMLController()) {
        IUIHTMLControllerExt* pCtrl = reinterpret_cast<IUIHTMLControllerExt*>(g_pUIEngine->AccessHTMLController());
        pCtrl->SetBrowserFloat(m_nBrowserID, flValue, -1, -1);
    }
    m_flParam = flValue;
    m_bParamDirty = true;
    return true;
}

// =============================================================================
// 3. HTML panel secondary rect/visibility update (client.dll:0xb81380, 161 B)
// =============================================================================
struct SBrowserRectState15 {
    bool m_bVisible;     // +0x00
    int32_t m_nWidth;    // +0x04
    int32_t m_nHeight;   // +0x08
    int32_t m_nDepth;    // +0x0c
    int32_t m_nReserved; // +0x10
};
static_assert(sizeof(SBrowserRectState15) == 0x14, "SBrowserRectState15 size");

struct SBrowserResizeMsg15 {
    int32_t m_nBrowserID; // +0x00
    int32_t m_nWidth;     // +0x04
    int32_t m_nDepth;     // +0x08
    uint32_t m_nUnused0C; // +0x0c
    bool m_bVisible;      // +0x10
    int32_t m_nHeight;    // +0x14
};

class CHTMLPanelOverlay : public CPanel2D {
public:
    uint8_t m_OpaqueHead[0x408]; // +0x20..+0x428 // RULE-EXCEPTION: filler-member, opaque CHTML state before +0x428
    SBrowserRectState15 m_Rect;  // +0x428
    uint8_t m_OpaqueMid[0x130];  // +0x43c..+0x56c // RULE-EXCEPTION: filler-member, opaque CHTML state before +0x56c
    int32_t m_nBrowserID;        // +0x56c

    void ApplyBrowserRect(); // src: client.dll:0xb85480

    // src: guess - updates secondary browser rect state if changed and invalidates panel (client.dll:0xb81380)
    void OnBrowserOverlayMsg(const SBrowserResizeMsg15& msg);
};
static_assert(offsetof(CHTMLPanelOverlay, m_Rect) == 0x428, "m_Rect");
static_assert(offsetof(CHTMLPanelOverlay, m_nBrowserID) == 0x56c, "m_nBrowserID");

void CHTMLPanelOverlay::OnBrowserOverlayMsg(const SBrowserResizeMsg15& msg) {
    if (msg.m_nBrowserID != m_nBrowserID) {
        return;
    }
    SBrowserRectState15 next = m_Rect;
    next.m_nHeight = msg.m_nHeight;
    next.m_nWidth = msg.m_nWidth;
    next.m_bVisible = msg.m_bVisible;
    next.m_nDepth = msg.m_nDepth;
    if (m_Rect.m_bVisible != next.m_bVisible ||
        m_Rect.m_nDepth != next.m_nDepth ||
        m_Rect.m_nHeight != next.m_nHeight ||
        m_Rect.m_nWidth != next.m_nWidth) {
        m_Rect = next;
        ApplyBrowserRect();
        m_pPanel->InvalidateSizeAndPosition();
    }
}

// =============================================================================
// 4. Carousel/scroll flick handler (client.dll:0xb9b880, 161 B)
// =============================================================================
struct SFlickTag {};
void ScheduleFlickEnd(float flDelay, SFlickTag tag, CPanel2D* pPanel); // src: client.dll:0xb994d0

class CDragScrollPanel : public CPanel2D {
public:
    void ApplyDragPosition(); // src: client.dll:0xb9d660
    void StopFlick();         // src: client.dll:0xba0830

    // src: guess - handles flick end or triggers flick timer (client.dll:0xb9b880)
    bool OnFlickEvent();
};

bool CDragScrollPanel::OnFlickEvent() {
    if (m_pPanel->HasClass("Flick") && Unk_53()) {
        ApplyDragPosition();
        SFlickTag tag;
        ScheduleFlickEnd(0.1f, tag, this);
        return true;
    }
    if (m_pPanel->HasClass("Flick")) {
        m_pPanel->RemoveClass("Flick");
        m_pPanel->ApplyStyles(true);
        StopFlick();
    }
    return true;
}

// =============================================================================
// 5. Numeric text-entry change handler (client.dll:0xba6510, 170 B)
// =============================================================================
class ITextInputControlExt {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0;
    virtual const char* GetText() = 0; // slot 7 (+0x38)
};

class CTextEntryRangeTarget : public CPanel2D, public ITextInputControlExt {
};

class CTextEntryRangePanel : public CPanel2D {
public:
    CTextEntryRangeTarget* m_pTextEntry; // +0x20
    uint8_t m_OpaqueHead[0x20];          // +0x28..+0x48 // RULE-EXCEPTION: filler-member, opaque state before +0x48
    bool m_bUpdating;                    // +0x48

    void SetValue(int32_t nValue, bool bClamp); // src: client.dll:0xba68a0
    void SetDisplayText(const char* pszText);   // src: client.dll:0xba6a80

    // src: guess - reads text entry string, trims whitespace, parses int and updates range value (client.dll:0xba6510)
    bool OnTextChanged();
};
static_assert(offsetof(CTextEntryRangePanel, m_pTextEntry) == 0x20, "m_pTextEntry");
static_assert(offsetof(CTextEntryRangePanel, m_bUpdating) == 0x48, "m_bUpdating");

bool CTextEntryRangePanel::OnTextChanged() {
    if (!m_bUpdating) {
        m_bUpdating = true;
        const char* pszText = m_pTextEntry->GetText();
        CUtlStringLocal str;
        str.Set(pszText);
        str.Trim("\t\r\n ");
        if (str.m_pString && str.m_pString[0] != '\0') {
            SetValue(V_atoi(str.m_pString), true);
        } else {
            SetValue(0, false);
            SetDisplayText("");
        }
        m_bUpdating = false;
    }
    return true;
}

// =============================================================================
// 6. Save layout file via CFmtStrN<8192> (client.dll:0xb98f80, 150 B)
// =============================================================================
class IUILayoutManagerExt {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0;
    virtual void v03() = 0; virtual void v04() = 0; virtual void v05() = 0;
    virtual void SaveLayoutFile(bool bFlag, CPanoramaSymbol symFile, uint32_t nLine, const char* pszText) = 0; // slot 6 (+0x30)
};

class CStyleRuleList {
public:
    uint8_t m_OpaqueHead[0x48]; // +0x00..+0x48 // RULE-EXCEPTION: filler-member, opaque prefix before +0x48
    int32_t m_nErrorCount;      // +0x48

    void FormatRule(CFmtStrN<8192>* pOut); // src: client.dll:0xb96c40
};

class CLayoutEditorPanel : public CPanel2D {
public:
    CPanoramaSymbol m_symLayoutFile; // +0x20
    uint16_t m_nPad22;               // +0x22
    uint32_t m_nLineNumber;          // +0x24
    uint64_t m_uPad28;               // +0x28
    CStyleRuleList* m_pRuleList;     // +0x30

    // src: guess - formats style rule into 8KB buffer and submits to layout manager (client.dll:0xb98f80)
    void CommitRuleToLayout();
};
static_assert(offsetof(CLayoutEditorPanel, m_symLayoutFile) == 0x20, "m_symLayoutFile");
static_assert(offsetof(CLayoutEditorPanel, m_nLineNumber) == 0x24, "m_nLineNumber");
static_assert(offsetof(CLayoutEditorPanel, m_pRuleList) == 0x30, "m_pRuleList");

void CLayoutEditorPanel::CommitRuleToLayout() {
    if (m_symLayoutFile.m_nId == 0xffff) {
        return;
    }
    if (m_pRuleList->m_nErrorCount > 0) {
        return;
    }
    CFmtStrN<8192> buf;
    m_pRuleList->FormatRule(&buf);
    IUILayoutManagerExt* pMgr = reinterpret_cast<IUILayoutManagerExt*>(g_pUIEngine->UILayoutManager());
    pMgr->SaveLayoutFile(false, m_symLayoutFile, m_nLineNumber, buf.Get());
}

// =============================================================================
// 7. Create DebugComputedRow with name/value labels (client.dll:0xb8e470, 236 B)
// =============================================================================
// src: str ("DebugComputedRow", "DebugComputedName", "DebugComputedValue" @ 0xcd69b0..0xcd69e0)
CLabel* CreateDebugComputedRow(CPanel2D* pParent, const char* pszName) {
    CPanel2D* pRow = new CPanel2D(pParent, nullptr);
    pRow->m_pPanel->AddClass("DebugComputedRow");
    CLabel* pName = new CLabel(pRow, nullptr);
    pName->m_pPanel->AddClass("DebugComputedName");
    pName->SetText(pszName, 0);
    CLabel* pValue = new CLabel(pRow, nullptr);
    pValue->m_pPanel->AddClass("DebugComputedValue");
    return pValue;
}

} // namespace panorama
