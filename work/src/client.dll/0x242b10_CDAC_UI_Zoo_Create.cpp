// src: RTTI (.?AVCDAC_UI_Zoo@@, .?AVCPanel2D@panorama@@, .?AVIUIPanelClient@panorama@@) + str "file://{resources}/layout/dac_ui_zoo.xml"
// client.dll:0x242b10 (502 B) - CreatePanel_CDAC_UI_Zoo
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"
#include "include/dac_ui_zoo.h"

extern panorama::CPanoramaSymbol g_SymZooEvt0; // client.dll:0x10a96b0
extern panorama::CPanoramaSymbol g_SymZooEvt1; // client.dll:0x104cde0 DropDownSelectionChanged
extern panorama::CPanoramaSymbol g_SymZooEvt2; // client.dll:0x10a8f28
extern panorama::CPanoramaSymbol g_SymZooEvt3; // client.dll:0x10a96b8

inline CDAC_UI_Zoo::CDAC_UI_Zoo(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_bInitialized(true)
    , m_pHeroDropdown(nullptr)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_zoo.xml", false, false);
    RegisterEventHandler(g_SymZooEvt0, this, this, &CDAC_UI_Zoo::OnZooEvent0);
    RegisterEventHandler(g_SymZooEvt1, this, this, &CDAC_UI_Zoo::OnDropDownSelectionChanged);
    RegisterForUnhandledEvent(g_SymZooEvt2, this, &CDAC_UI_Zoo::OnZooEvent2);
    RegisterEventHandler(g_SymZooEvt3, this, this, &CDAC_UI_Zoo::OnZooEvent3);
    m_pPanel->SwitchClass("Page", "Page0");
    panorama::IUIPanel* pDrop = m_pPanel->FindChildInLayoutFileRequired("HeroDropdown");
    m_pHeroDropdown = pDrop ? static_cast<panorama::CDropDown*>(pDrop->ClientPtr()) : nullptr;
}

panorama::CPanel2D* CreatePanel_CDAC_UI_Zoo(const char* pchPanelID, panorama::IUIPanel* pParent) {
    return new CDAC_UI_Zoo(pParent ? static_cast<panorama::CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
