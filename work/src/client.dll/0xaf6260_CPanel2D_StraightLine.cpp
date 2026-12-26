// src: RTTI (.?AVCPanel2D@panorama@@ in client.dll;
//      str "CPanel2D::BSetProperty" @ 0xcbe5d0, str "PanoramaUI" @ 0xd00b10;
//      imp:tier0.dll!g_VProfCurrentProfile, ?EnterScope@CVProfile@@QEAAXPEBDH0_NH@Z, ?ExitScope@CVProfile@@QEAAXXZ)
// Reconstructed Source 2 panorama::CPanel2D straight-line methods (4 RVAs in client.dll):
//   ReSortChild (0x0c3090, 71 B; IUIPanelClient slot 72, formerly recorded as SetDialogVariable),
//   GetTooltipPanel (0x20ea40, 178 B), BSetProperty (0xaf6260, 166 B; slot 26, symbol by value),
//   Clone (0xaf6440, 146 B; slot 71, formerly recorded as CreateChildPanel).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_panel2d.h"

class CVProfile {
public:
    __declspec(dllimport) void EnterScope(const char* pszName, int detailLevel, const char* pBudgetGroupName, bool bAssertAccounted, int budgetFlags);
    __declspec(dllimport) void ExitScope();

    uint8_t m_OpaqueVProfHeader[0x1020]; // RULE-EXCEPTION: filler-member, opaque tier0 CVProfile layout before m_enabled (+0x1020)
    int32_t m_enabled;                   // +0x1020
};
static_assert(offsetof(CVProfile, m_enabled) == 0x1020, "CVProfile::m_enabled offset");

extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile;

namespace panorama {

class CTooltipPanelOwner : public CPanel2D {
public:
    uint8_t m_OpaqueTooltipPrefix[0x18]; // +0x20..+0x38 // RULE-EXCEPTION: filler-member, opaque tooltip panel fields before m_hTooltipPanel (+0x38)
    CPanelHandle m_hTooltipPanel;        // +0x38

    IUIPanel* GetTooltipPanel();
};
static_assert(offsetof(CTooltipPanelOwner, m_hTooltipPanel) == 0x38, "m_hTooltipPanel offset");

// client.dll:0x0c3090 (71 B) IUIPanelClient slot 72 -> IUIPanel slot 267
void CPanel2D::ReSortChild(bool (*pfnLess)(IUIPanelClient* const&, IUIPanelClient* const&), CPanel2D* pChild) {
    m_pPanel->ResortChild(pfnLess, pChild->UIPanel());
}

// client.dll:0x20ea40 (178 B)
IUIPanel* CTooltipPanelOwner::GetTooltipPanel() {
    if (m_hTooltipPanel != g_InvalidPanelHandle && g_pUIEngine) {
        IUIPanel* pPanel = g_pUIEngine->GetPanelPtr(m_hTooltipPanel);
        if (pPanel) {
            return pPanel;
        }
        m_hTooltipPanel = g_InvalidPanelHandle;
    }
    IUIPanel* pParent = m_pPanel->GetParent();
    if (pParent && pParent->ClientPtr()) {
        IUIPanel* pParent2 = m_pPanel->GetParent();
        CPanel2D* pClient = pParent2 ? static_cast<CPanel2D*>(pParent2->ClientPtr()) : nullptr;
        return pClient->m_pPanel;
    }
    return nullptr;
}

// client.dll:0xaf6260 (166 B)
bool CPanel2D::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    int32_t bVProf = g_VProfCurrentProfile.m_enabled;
    if (bVProf) {
        g_VProfCurrentProfile.EnterScope("CPanel2D::BSetProperty", 0, "PanoramaUI", false, 4);
    }
    bool bResult = UIPanel()->BSetProperty(symName, pchValue);
    if (bVProf) {
        g_VProfCurrentProfile.ExitScope();
    }
    return bResult;
}

// client.dll:0xaf6440 (146 B) IUIPanelClient slot 71
CPanel2D* CPanel2D::Clone() {
    if (!IsClonable()) {
        return nullptr;
    }
    CPanel2D* pChild = new CPanel2D(m_pPanel->GetParentWindow());
    InitClonedPanel(pChild);
    return pChild;
}

} // namespace panorama
