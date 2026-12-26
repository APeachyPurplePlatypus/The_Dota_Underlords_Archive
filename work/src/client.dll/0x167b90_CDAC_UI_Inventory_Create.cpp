// src: RTTI (.?AVCDAC_UI_Inventory@@, .?AVCPanel2D@panorama@@, .?AVIUIPanelClient@panorama@@) + str "file://{resources}/layout/dac_ui_inventory.xml"
// client.dll:0x167b90 (536 B) - CreatePanel_CDAC_UI_Inventory
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"
#include "source2/tier1/utlvector.h"

extern panorama::CPanoramaSymbol g_SymInventoryEvt0; // client.dll:0x10a8de4
extern panorama::CPanoramaSymbol g_SymInventoryEvt1; // client.dll:0x10a8ddc
extern panorama::CPanoramaSymbol g_SymInventoryEvt2; // client.dll:0x10a8dd0
extern panorama::CPanoramaSymbol g_SymInventoryEvt3; // client.dll:0x10a8dd4
extern panorama::CPanoramaSymbol g_SymInventoryEvt4; // client.dll:0x10a8dd8
extern panorama::CPanoramaSymbol g_SymInventoryEvt5; // client.dll:0x10a8de0

class CDAC_UI_Inventory : public panorama::CPanel2D {
public:
    CDAC_UI_Inventory(panorama::CPanel2D* pParent, const char* pchPanelID);
    virtual ~CDAC_UI_Inventory() override;

    bool OnInventoryEvent0(); // client.dll:0x168590
    bool OnInventoryEvent1(); // client.dll:0x168990
    bool OnInventoryEvent2(); // client.dll:0x168c00
    bool OnInventoryEvent3(); // client.dll:0x168cb0
    bool OnInventoryEvent4(); // client.dll:0x168d50
    bool OnInventoryEvent5(); // client.dll:0x1686b0

    CUtlVector<panorama::CPanel2D*> m_vecItems; // +0x20..+0x37
    bool m_bDirty;                              // +0x38
    int32_t m_nHoveredSlot;                     // +0x3c
    int32_t m_nSelectedSlot;                    // +0x40
};
static_assert(sizeof(CDAC_UI_Inventory) == 0x48, "CDAC_UI_Inventory size");

inline CDAC_UI_Inventory::CDAC_UI_Inventory(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_vecItems()
    , m_bDirty(false)
    , m_nHoveredSlot(0)
    , m_nSelectedSlot(-1)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_inventory.xml", false, false);
    RegisterForUnhandledEvent(g_SymInventoryEvt0, this, &CDAC_UI_Inventory::OnInventoryEvent0);
    RegisterForUnhandledEvent(g_SymInventoryEvt1, this, &CDAC_UI_Inventory::OnInventoryEvent1);
    RegisterForUnhandledEvent(g_SymInventoryEvt2, this, &CDAC_UI_Inventory::OnInventoryEvent2);
    RegisterForUnhandledEvent(g_SymInventoryEvt3, this, &CDAC_UI_Inventory::OnInventoryEvent3);
    RegisterForUnhandledEvent(g_SymInventoryEvt4, this, &CDAC_UI_Inventory::OnInventoryEvent4);
    RegisterForUnhandledEvent(g_SymInventoryEvt5, this, &CDAC_UI_Inventory::OnInventoryEvent5);
}

panorama::CPanel2D* CreatePanel_CDAC_UI_Inventory(const char* pchPanelID, panorama::IUIPanel* pParent) {
    return new CDAC_UI_Inventory(pParent ? static_cast<panorama::CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
