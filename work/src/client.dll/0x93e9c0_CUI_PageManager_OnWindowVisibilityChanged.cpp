// src: RTTI .?AVCUI_PageManager@@ (client.dll:0x93d7a0), strings "onnavigatingto", "onnavigatedto",
//      "onnavigatingaway", "onnavigatedaway" (client.dll:0x93e9c0, 290 B);
//      panorama::CPanel2D / IUIPanel (work/include/source2/panorama/panel2d.h, iuipanel.h).
// src: guess - CUI_PageManager::OnWindowVisibilityChanged (forwards window show/hide to active page).

#include <stddef.h>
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
    virtual void Slot56() = 0;
    virtual bool BIsWindowVisible() = 0; // slot 57 (+0x1c8) guess: name
};

} // namespace panorama

// src: guess - page panel base derived from panorama::CPanel2D (slots 80-84 match CUI_PageManager)
class CUI_Page : public panorama::CPanel2D {
public:
    virtual void PageSlot79() = 0;                             // slot 79 (+0x278)
    virtual void OnNavigatingAway(int nReason) = 0;            // slot 80 (+0x280) guess: name
    virtual void OnNavigatedAway(int nReason) = 0;             // slot 81 (+0x288) guess: name
    virtual void OnNavigatingTo(int nReason) = 0;              // slot 82 (+0x290) guess: name
    virtual void OnNavigatedTo(int nReason) = 0;               // slot 83 (+0x298) guess: name
    virtual const char* GetPrimaryTabName() = 0;               // slot 84 (+0x2a0)

    inline bool DispatchPanelEvent(panorama::CPanoramaSymbol symEvent) {
        return m_pPanel->DispatchPanelEvent(symEvent);
    }
};

// src: RTTI .?AVCUI_PageManager@@
class CUI_PageManager : public panorama::CPanel2D {
public:
    CUI_Page* m_pCurrentPage; // +0x20 guess: name

    bool OnWindowVisibilityChanged(panorama::IUIWindow* pWindow); // src: guess - client.dll:0x93e9c0
};
static_assert(offsetof(CUI_PageManager, m_pCurrentPage) == 0x20, "CUI_PageManager::m_pCurrentPage");

bool CUI_PageManager::OnWindowVisibilityChanged(panorama::IUIWindow* pWindow) {
    if (pWindow == m_pPanel->GetParentWindow() && m_pCurrentPage != nullptr) {
        if (pWindow->BIsWindowVisible()) {
            m_pCurrentPage->OnNavigatingTo(1);
            m_pCurrentPage->DispatchPanelEvent(panorama::CPanoramaSymbol("onnavigatingto"));
            m_pCurrentPage->OnNavigatedTo(1);
            m_pCurrentPage->DispatchPanelEvent(panorama::CPanoramaSymbol("onnavigatedto"));
        } else {
            m_pCurrentPage->OnNavigatingAway(1);
            m_pCurrentPage->DispatchPanelEvent(panorama::CPanoramaSymbol("onnavigatingaway"));
            m_pCurrentPage->OnNavigatedAway(1);
            m_pCurrentPage->DispatchPanelEvent(panorama::CPanoramaSymbol("onnavigatedaway"));
        }
    }
    return false;
}
