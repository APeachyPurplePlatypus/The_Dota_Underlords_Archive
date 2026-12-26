// src: RTTI (.?AVCDropDownMenu@panorama@@ in client.dll, vtable 0xcd0258)
// Reconstructed panorama::CDropDownMenu::CDropDownMenu (client.dll:0xb5e090, 524 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_symDropDownMenuA; // src: client.dll:0x104c120
extern CPanoramaSymbol g_symDropDownMenuB; // src: client.dll:0x104c124
extern CPanoramaSymbol g_symDropDownMenuC; // src: client.dll:0x104c138
extern CPanoramaSymbol g_symDropDownMenuD; // src: client.dll:0x104c1a4
extern CPanoramaSymbol g_symDropDownMenuE; // src: client.dll:0x104c130
extern CPanoramaSymbol g_symDropDownMenuF; // src: client.dll:0x104c134

class CDropDownMenu : public CPanel2D {
public:
    CDropDownMenu(CPanel2D* pParent, const char* pchPanelID);
    ~CDropDownMenu() override;

    bool OnEventA(void* pEvent); // src: guess - client.dll:0xb5f6d0
    bool OnEventB(void* pEvent); // src: guess - client.dll:0xb5ee50
    bool OnEventC(void* pEvent); // src: guess - client.dll:0xb5f4a0
    bool OnEventD(void* pEvent); // src: guess - client.dll:0xb5f7d0
    bool OnEventE(void* pEvent); // src: guess - client.dll:0xb5f380
    bool OnEventF(void* pEvent); // src: guess - client.dll:0xb5f2f0

    CPanel2D* m_pDropDown; // +0x20
    void* m_pField28;      // +0x28
    bool m_bFlag30;        // +0x30
};

// client.dll:0xb5e090 (524 B)
CDropDownMenu::CDropDownMenu(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent->m_pPanel->GetParentWindow(), pchPanelID),
      m_pDropDown(pParent),
      m_pField28(nullptr),
      m_bFlag30(false) {
    {
        CPanoramaSymbol symLayout = pParent->m_pPanel->GetLayoutFile();
        m_pPanel->SetLayoutFile(symLayout);
    }
    IUIPanel* pParentPanel = pParent->UIPanel();
    m_pPanel->SetLayoutLoadedFromParent(pParentPanel);

    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symDropDownMenuA, this, UtlMakeDelegate(this, &CDropDownMenu::OnEventA));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symDropDownMenuB, this, UtlMakeDelegate(this, &CDropDownMenu::OnEventB));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symDropDownMenuC, this, UtlMakeDelegate(this, &CDropDownMenu::OnEventC));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symDropDownMenuD, this, UtlMakeDelegate(this, &CDropDownMenu::OnEventD));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symDropDownMenuE, this, UtlMakeDelegate(this, &CDropDownMenu::OnEventE));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symDropDownMenuF, this, UtlMakeDelegate(this, &CDropDownMenu::OnEventF));
    }
}

} // namespace panorama
