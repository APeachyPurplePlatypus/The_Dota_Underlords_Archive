// src: RTTI (.?AVCDAC_UI_WorldMain@@, .?AVCPanel2D@panorama@@, .?AVIUIPanelClient@panorama@@) + str "DACWorldMain", "file://{resources}/layout/dac_world_main.xml"
// client.dll:0x246540 (445 B) - CreatePanel_CDAC_UI_WorldMain
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"

extern panorama::CPanoramaSymbol g_SymWorldMainEvt0; // client.dll:0x10a8ca8
extern panorama::CPanoramaSymbol g_SymWorldMainEvt1; // client.dll:0x10a8f20
extern panorama::CPanoramaSymbol g_SymWorldMainEvt2; // client.dll:0x10a8cc4
extern panorama::CPanoramaSymbol g_SymWorldMainEvt3; // client.dll:0x10a8f10
extern panorama::CPanoramaSymbol g_SymWorldMainEvt4; // client.dll:0x10a8be8

class CDAC_UI_WorldMain : public panorama::CPanel2D {
public:
    CDAC_UI_WorldMain(panorama::CPanel2D* pParent);
    virtual ~CDAC_UI_WorldMain() override {}

    bool OnWorldMainEvent0(); // client.dll:0x247060 (ICF-merged)
    bool OnWorldMainEvent1(); // client.dll:0x247060 (ICF-merged)
    bool OnWorldMainEvent2(); // client.dll:0x247060 (ICF-merged)
    bool OnWorldMainEvent3(); // client.dll:0x247060 (ICF-merged)
    bool OnWorldMainEvent4(); // client.dll:0x247060 (ICF-merged)
    void Update();            // client.dll:0x246ba0
};
static_assert(sizeof(CDAC_UI_WorldMain) == 0x20, "CDAC_UI_WorldMain size");

inline CDAC_UI_WorldMain::CDAC_UI_WorldMain(panorama::CPanel2D* pParent)
    : panorama::CPanel2D(pParent, "DACWorldMain")
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_world_main.xml", false, false);
    RegisterForUnhandledEvent(g_SymWorldMainEvt0, this, &CDAC_UI_WorldMain::OnWorldMainEvent0);
    RegisterForUnhandledEvent(g_SymWorldMainEvt1, this, &CDAC_UI_WorldMain::OnWorldMainEvent1);
    RegisterForUnhandledEvent(g_SymWorldMainEvt2, this, &CDAC_UI_WorldMain::OnWorldMainEvent2);
    RegisterForUnhandledEvent(g_SymWorldMainEvt3, this, &CDAC_UI_WorldMain::OnWorldMainEvent3);
    RegisterForUnhandledEvent(g_SymWorldMainEvt4, this, &CDAC_UI_WorldMain::OnWorldMainEvent4);
    Update();
}

panorama::CPanel2D* CreatePanel_CDAC_UI_WorldMain(const char* pchPanelID, panorama::IUIPanel* pParent) {
    return new CDAC_UI_WorldMain(pParent ? static_cast<panorama::CPanel2D*>(pParent->ClientPtr()) : nullptr);
}
