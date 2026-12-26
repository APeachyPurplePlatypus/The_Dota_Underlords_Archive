// src: RTTI (.?AVCDropDownMenu@panorama@@; client.dll:0xb60120, 260 B);
//      uses canonical source2/panorama/panel2d.h, iuipanel.h, panorama_style_p16.h.
// guess: method and struct names (OnLayoutTraverse / PanelRect_t / DropDownPositionParams_t).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"
#include "source2/panorama_style_p16.h"

namespace panorama {

struct PanelBounds_t {
    float flX;
    float flY;
    float flWidth;
    float flHeight;
    float flZ;
    float flDepth;
};
static_assert(sizeof(PanelBounds_t) == 0x18, "PanelBounds_t size");

struct DropDownPositionParams_t {
    uint8_t rgPriority[4];
    CStyleLength flX;
    CStyleLength flY;
    CStyleLength flWidth;
    CStyleLength flHeight;
};
static_assert(sizeof(DropDownPositionParams_t) == 0x24, "DropDownPositionParams_t size");

extern void GetPanelBoundsInWindow(PanelBounds_t* pOut, CPanel2D* pPanel, IUIWindow* pWindow); // src: client.dll:0xb730d0
extern bool BParseStyleLengthPair(CStyleLength* pX, CStyleLength* pY, const char* pszText, const char** ppEnd, float flDefault); // src: client.dll:0xb395e0

class CDropDownMenu : public CPanel2D {
public:
    void OnLayoutTraverse(float flFinalWidth, float flFinalHeight); // src: client.dll:0xb60120
    void PositionRelativeToRect(const PanelBounds_t& rect, const DropDownPositionParams_t& params); // src: client.dll:0xb72360

    CPanel2D* m_pOwnerDropDown;  // +0x20
    CPanel2D* m_pSelectedOption; // +0x28
    bool m_bScrollToSelected;    // +0x30
};
static_assert(offsetof(CDropDownMenu, m_pOwnerDropDown) == 0x20, "CDropDownMenu::m_pOwnerDropDown");
static_assert(offsetof(CDropDownMenu, m_pSelectedOption) == 0x28, "CDropDownMenu::m_pSelectedOption");
static_assert(offsetof(CDropDownMenu, m_bScrollToSelected) == 0x30, "CDropDownMenu::m_bScrollToSelected");
static_assert(sizeof(CDropDownMenu) == 0x38, "CDropDownMenu size");

void CDropDownMenu::OnLayoutTraverse(float flFinalWidth, float flFinalHeight) {
    m_pPanel->OnLayoutTraverse(flFinalWidth, flFinalHeight);

    PanelBounds_t bounds;
    GetPanelBoundsInWindow(&bounds, m_pOwnerDropDown, m_pPanel->GetParentWindow());

    DropDownPositionParams_t params;
    params.rgPriority[0] = 4;
    params.rgPriority[1] = 2;
    params.rgPriority[2] = 3;
    params.rgPriority[3] = 1;
    params.flX.m_flValue = 0.0f;
    params.flX.m_eUnits = 2;
    params.flY.m_flValue = 0.0f;
    params.flY.m_eUnits = 2;
    params.flWidth.m_flValue = 50.0f;
    params.flWidth.m_eUnits = 2;
    params.flHeight.m_flValue = 50.0f;
    params.flHeight.m_eUnits = 2;

    if (m_pOwnerDropDown) {
        const char* pszPos = m_pOwnerDropDown->m_pPanel->GetAttribute("dropdownbodyposition", "");
        if (pszPos) {
            BParseStyleLengthPair(&params.flX, &params.flY, pszPos, &pszPos, 1.0f);
        }
    }

    PositionRelativeToRect(bounds, params);

    if (m_bScrollToSelected) {
        m_bScrollToSelected = false;
        if (m_pSelectedOption) {
            m_pSelectedOption->m_pPanel->ScrollParentToMakePanelFit(static_cast<ScrollBehavior_t>(0), true);
        }
    }
}

} // namespace panorama
