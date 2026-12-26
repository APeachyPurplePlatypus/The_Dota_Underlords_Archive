// src: client.dll:0xaf8190 (420 B), str "onload" @ 0xcbe56c,
//      canonical panorama/panel2d.h, panorama/iuipanel.h, panorama/panelptr.h.
// guess: method name CPanel2D_OnPanelLoaded (virtual/event handler on CPanel2D),
//        IUIWindow::GetWindowMode slot 59 (+0x1d8).
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include <float.h>
#include <stdint.h>

#include "source2/panorama/panel2d.h"

namespace panorama {

class IUIWindow {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0;
    virtual uint8_t GetWindowMode() = 0; // slot 59 (+0x1d8), guess name
};

CPanoramaSymbol MakePanoramaSymbol(const char* pchName); // src: client.dll:0xaff4f0

// client.dll:0xaf8190 (420 B)
// src: guess - CPanel2D onload handler disabling focus on mouse down based on window mode
bool CPanel2D_OnPanelLoaded(CPanel2D* pSelf, const CPanelPtr<IUIPanel>& hPanel)
{
    IUIWindow* pWindow = pSelf->m_pPanel->GetParentWindow();
    if (pWindow && pWindow->GetWindowMode() != 0)
    {
        if (pWindow->GetWindowMode() == 2)
        {
            pSelf->m_pPanel->SetDisableFocusOnMouseDown(true);
        }
        else if (pSelf->m_pPanel->BAcceptsFocus() &&
                 !pSelf->Unk_67() &&
                 pSelf->m_pPanel->GetSelectionPositionXRaw() == -FLT_MAX &&
                 pSelf->m_pPanel->GetSelectionPositionYRaw() == -FLT_MAX &&
                 pSelf->m_pPanel->GetTabIndexRaw() == -FLT_MAX)
        {
            pSelf->m_pPanel->SetDisableFocusOnMouseDown(true);
        }
    }

    static CPanoramaSymbol s_symOnLoad = MakePanoramaSymbol("onload");
    if (hPanel.Get() == pSelf->m_pPanel)
    {
        pSelf->m_pPanel->DispatchPanelEvent(s_symOnLoad);
    }
    return true;
}

} // namespace panorama
