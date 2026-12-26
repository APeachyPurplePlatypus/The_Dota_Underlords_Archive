// Reconstructed Source 2 panorama batch 14 (gem-w1, r8)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <math.h>
#include <stdlib.h>

#include "source2/panorama_panel2d.h"

extern "C" {
__declspec(dllimport) void ThreadShellExecute(const char* pszOp, const char* pszFile, const char* pszDir); // src: tier0.dll!ThreadShellExecute
}

class CVProfile {
public:
    __declspec(dllimport) void EnterScope(const char* pszName, int budgetGroupID, const char* pszGroup, bool bDetail, int budgetFlags);
    __declspec(dllimport) void ExitScope();

    uint8_t m_OpaqueVProfHead[0x1020]; // +0x00..+0x1020 // RULE-EXCEPTION: filler-member, opaque CVProfile prefix before m_nEnabled (+0x1020)
    int32_t m_nEnabled;                // +0x1020
};
static_assert(offsetof(CVProfile, m_nEnabled) == 0x1020, "CVProfile::m_nEnabled");

extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile; // src: tier0.dll!g_VProfCurrentProfile

namespace panorama {

// =============================================================================
// 2. HTML panel focus/deactivate event handler (client.dll:0xb81c10, 192 B)
// =============================================================================
class IUIHTMLController {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void NotifyBrowserState(int32_t nBrowserID) = 0; // slot 8 (+0x40)
};

class CHTMLPanelState : public CPanel2D {
public:
    uint8_t m_OpaqueHead[0x4a4]; // +0x20..+0x4c4 // RULE-EXCEPTION: filler-member, opaque CHTML state before +0x4c4
    bool m_bActive;              // +0x4c4
    uint8_t m_OpaqueMid[0xa7];   // +0x4c5..+0x56c // RULE-EXCEPTION: filler-member, opaque CHTML state before +0x56c
    int32_t m_nBrowserID;        // +0x56c

    // src: guess - clears active flag and notifies HTML controller on self event (client.dll:0xb81c10)
    bool OnBrowserDeactivated(CPanelPtr<IUIPanel>& pPanel);
};
static_assert(offsetof(CHTMLPanelState, m_bActive) == 0x4c4, "m_bActive");
static_assert(offsetof(CHTMLPanelState, m_nBrowserID) == 0x56c, "m_nBrowserID");

bool CHTMLPanelState::OnBrowserDeactivated(CPanelPtr<IUIPanel>& pPanel) {
    if (pPanel.Get() == UIPanel()) {
        m_bActive = false;
        if (g_pUIEngine->AccessHTMLController()) {
            g_pUIEngine->AccessHTMLController()->NotifyBrowserState(m_nBrowserID);
        }
        return true;
    }
    return false;
}

// =============================================================================
// 3. HTML panel rect/visibility update (client.dll:0xb82430, 161 B)
// =============================================================================
struct SBrowserRectState {
    bool m_bVisible;     // +0x00
    int32_t m_nWidth;    // +0x04
    int32_t m_nHeight;   // +0x08
    int32_t m_nDepth;    // +0x0c
    int32_t m_nReserved; // +0x10
};
static_assert(sizeof(SBrowserRectState) == 0x14, "SBrowserRectState size");

struct SBrowserResizeMsg {
    int32_t m_nBrowserID; // +0x00
    int32_t m_nWidth;     // +0x04
    int32_t m_nDepth;     // +0x08
    uint32_t m_nUnused0C; // +0x0c
    bool m_bVisible;      // +0x10
    int32_t m_nHeight;    // +0x14
};

class CHTMLPanelLayout : public CPanel2D {
public:
    uint8_t m_OpaqueHead[0x41c]; // +0x20..+0x43c // RULE-EXCEPTION: filler-member, opaque CHTML state before +0x43c
    SBrowserRectState m_Rect;    // +0x43c
    uint8_t m_OpaqueMid[0x11c];  // +0x450..+0x56c // RULE-EXCEPTION: filler-member, opaque CHTML state before +0x56c
    int32_t m_nBrowserID;        // +0x56c

    void ApplyBrowserRect(); // src: client.dll:0xb85480

    // src: guess - updates browser rect state if changed and invalidates panel (client.dll:0xb82430)
    void OnBrowserResizeMsg(const SBrowserResizeMsg& msg);
};
static_assert(offsetof(CHTMLPanelLayout, m_Rect) == 0x43c, "m_Rect");
static_assert(offsetof(CHTMLPanelLayout, m_nBrowserID) == 0x56c, "m_nBrowserID");

void CHTMLPanelLayout::OnBrowserResizeMsg(const SBrowserResizeMsg& msg) {
    if (msg.m_nBrowserID != m_nBrowserID) {
        return;
    }
    SBrowserRectState next = m_Rect;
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
// 5. Analog scroll step helper (client.dll:0xb84da0, 176 B)
// =============================================================================
class CAnalogScrollPanel : public CPanel2D {
public:
    void DispatchScrollAxis(bool bVertical, float flDelta, float flScale, bool bFlag, uint64_t uReserved); // src: client.dll:0xb85570

    // src: guess - converts analog stick delta to horizontal/vertical scroll steps (client.dll:0xb84da0)
    void ApplyAnalogScroll(float flY, float flX, float flDeadzone, bool bFlag);
};

void CAnalogScrollPanel::ApplyAnalogScroll(float flY, float flX, float flDeadzone, bool bFlag) {
    float flThresh = flDeadzone * 0.5f;
    if (fabsf(flX) > flThresh) {
        DispatchScrollAxis(false, flX * (-0.15f * 0.1f), 1.0f, bFlag, 0);
    }
    if (fabsf(flY) > flThresh) {
        DispatchScrollAxis(true, flY * (0.15f * 0.1f), 1.0f, bFlag, 0);
    }
}

// =============================================================================
// 6. Open external URL via ThreadShellExecute (client.dll:0xb88f90, 95 B)
// =============================================================================
class CUrlStringBox {
public:
    void* m_pVTable;       // +0x00
    const char* m_pString; // +0x08
    uint8_t m_OpaqueTail[0x18]; // +0x10..+0x28 // RULE-EXCEPTION: filler-member, opaque string container tail

    CUrlStringBox(const void* pSrc); // src: client.dll:0xbb2ad0
    ~CUrlStringBox();                  // src: client.dll:0xbb2b20
    const char** GetStringPtr();       // src: client.dll:0x0bda20
};

// src: guess - extracts URL string and launches shell handler with HOME dir (client.dll:0xb88f90)
bool OpenUrlEvent(void* pUnused1, void* pUnused2, const void* pUrlArg) {
    CUrlStringBox urlBox(pUrlArg);
    const char* pszUrl = *urlBox.GetStringPtr();
    if (!pszUrl) {
        pszUrl = "";
    }
    ThreadShellExecute("start", pszUrl, getenv("HOME"));
    return true;
}

// =============================================================================
// 7. Conditional panel handle append (client.dll:0xb8c710, 59 B)
// =============================================================================
class CUtlVoidPtrVec {
public:
    int32_t m_Size;
    void** m_pElements;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    int32_t AddToTail(void* const& src); // src: client.dll:0x0b97f0
};

class CPanelListTarget {
public:
    uint8_t m_OpaqueHead[0xe0]; // +0x00..+0xe0 // RULE-EXCEPTION: filler-member, opaque IUIPanel prefix before +0xe0
    CUtlVoidPtrVec m_vecItems;  // +0xe0

    int32_t CheckItem(void* pItem); // src: client.dll:0xb8b6f0
};
static_assert(offsetof(CPanelListTarget, m_vecItems) == 0xe0, "m_vecItems");

class CItemRegistrarPanel {
public:
    void* m_pVTable;          // +0x00
    CPanelListTarget* m_pTarget; // +0x08

    // src: guess - appends handle pointer to panel vector when check passes (client.dll:0xb8c710)
    bool OnRegisterItem(void* const& pItemRef);
};

bool CItemRegistrarPanel::OnRegisterItem(void* const& pItemRef) {
    void* pItem = pItemRef;
    if (m_pTarget->CheckItem(pItem)) {
        m_pTarget->m_vecItems.AddToTail(pItem);
    }
    return true;
}

// =============================================================================
// 8. Typed panel dispatch event (client.dll:0xb8d1d0, 169 B)
// =============================================================================
extern CPanoramaSymbol g_symExpectedPanelType; // src: client.dll:0x104ba6c

class CTypedDispatchPanel : public CPanel2D {
public:
    void HandleTypedPanel(CPanel2D* pTarget); // src: client.dll:0xb8de90

    // src: guess - dispatches target panel if its panel type symbol matches (client.dll:0xb8d1d0)
    bool OnTypedPanelEvent(const CPanelPtr<IUIPanel>& pPanel);
};

bool CTypedDispatchPanel::OnTypedPanelEvent(const CPanelPtr<IUIPanel>& pPanel) {
    CPanel2D* pTarget = ToPanel2D(pPanel.Get());
    if (!pTarget) {
        return false;
    }
    CPanoramaSymbol symExpected = g_symExpectedPanelType;
    if (pTarget->GetPanelType() != symExpected) {
        return false;
    }
    HandleTypedPanel(pTarget);
    return true;
}

// =============================================================================
// 11. Clear focus-active flag when unfocused (client.dll:0xb9b930, 81 B)
// =============================================================================
class CFocusClearPanel : public CPanel2D {
public:
    bool m_bActive; // +0x20

    void ClearFocusHooks(); // src: client.dll:0xba0c40

    // src: guess - clears active flag and invalidates position when neither self nor descendants have key focus (client.dll:0xb9b930)
    bool OnFocusLostCheck();
};
static_assert(offsetof(CFocusClearPanel, m_bActive) == 0x20, "m_bActive");

bool CFocusClearPanel::OnFocusLostCheck() {
    if (!m_pPanel->BHasKeyFocus() && !m_pPanel->BHasDescendantKeyFocus() && m_bActive) {
        m_pPanel->InvalidatePosition();
        ClearFocusHooks();
        m_bActive = false;
    }
    return false;
}

// =============================================================================
// 12. CGrid::GetVisibleChildCount (client.dll:0xb9c9d0, 126 B)
// =============================================================================
class CGridVisibleCountView : public CPanel2D {
public:
    uint8_t m_OpaqueHead[0x72];    // +0x20..+0x92 // RULE-EXCEPTION: filler-member, opaque CGrid prefix before +0x92
    bool m_bLayoutDirty;           // +0x92
    uint8_t m_OpaqueMid[0x25];     // +0x93..+0xb8 // RULE-EXCEPTION: filler-member, opaque CGrid state before +0xb8
    int32_t m_nVisibleChildCount;  // +0xb8

    void UpdateLayout(); // src: client.dll:0xba1da0

    // src: str ("CGrid::GetVisibleChildCount" @ 0xcd8a80)
    int32_t GetVisibleChildCount();
};
static_assert(offsetof(CGridVisibleCountView, m_bLayoutDirty) == 0x92, "m_bLayoutDirty");
static_assert(offsetof(CGridVisibleCountView, m_nVisibleChildCount) == 0xb8, "m_nVisibleChildCount");

int32_t CGridVisibleCountView::GetVisibleChildCount() {
    int32_t nEnabled = g_VProfCurrentProfile.m_nEnabled;
    if (nEnabled) {
        g_VProfCurrentProfile.EnterScope("CGrid::GetVisibleChildCount", 0, "PanoramaUI", false, 4);
    }
    if (m_bLayoutDirty) {
        UpdateLayout();
    }
    int32_t nCount = m_nVisibleChildCount;
    if (nEnabled) {
        g_VProfCurrentProfile.ExitScope();
    }
    return nCount;
}

} // namespace panorama
