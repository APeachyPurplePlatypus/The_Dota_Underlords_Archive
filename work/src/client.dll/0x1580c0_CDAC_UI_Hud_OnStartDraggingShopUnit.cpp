// src: RTTI (.?AVCDAC_UI_Hud@@ in client.dll, ctor 0x14e700)
//      str ("DAC_UI.Arena_HoldUnit_lp" @ 0xd2d8a0, "DraggingShopUnit" @ 0xd2d970)
//      disasm client.dll:0x1580c0 (180 B) - sibling of 0x157eb0 (CDAC_UI_Hud::OnStartDraggingUnit)

#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_dac_input.h"
#include "source2/interfaces/isoundopsystem.h"

// src: guess - unit preview panel at CDAC_UI_Hud+0xc8 (inherits CPanel2D, size 0x20)
class CDAC_UI_DraggedShopUnitPanel : public panorama::CPanel2D {
public:
    void SetUnit(int32_t nUnitID, int32_t nUnitRank) {
        m_bDirty = m_bDirty || (m_nUnitID != nUnitID) || (m_nUnitRank != nUnitRank);
        m_nUnitID = nUnitID;
        m_nUnitRank = nUnitRank;
        UpdatePreview(nUnitID, nUnitRank);
    }

    void UpdatePreview(int32_t nUnitID, int32_t nUnitRank); // src: client.dll:0x233e50; guess: name

    int32_t m_nUnitID;   // +0x20
    int32_t m_nUnitRank; // +0x24
    int32_t m_nFlags;    // +0x28
    bool m_bDirty;       // +0x2c
};
static_assert(offsetof(CDAC_UI_DraggedShopUnitPanel, m_nUnitID) == 0x20, "m_nUnitID");
static_assert(offsetof(CDAC_UI_DraggedShopUnitPanel, m_nUnitRank) == 0x24, "m_nUnitRank");
static_assert(offsetof(CDAC_UI_DraggedShopUnitPanel, m_bDirty) == 0x2c, "m_bDirty");

// src: guess - shop unit drag state at CDACInput+0x1e0 (client.dll:0x1158c80..0x1158c90)
struct DraggedShopUnitState_t {
    void* m_pUnit;       // +0x00
    int32_t m_nUnitID;   // +0x08
    int32_t m_nUnitRank; // +0x0c
};

static uint32_t StartClientSoundEvent(const char* pszEventName) {
    if (!g_pSoundOpSystem)
        return 0;
    uint32_t nGuid;
    g_pSoundOpSystem->StartSoundEvent(&nGuid, pszEventName);
    return nGuid;
}

// src: str - event "DACStartDraggingShopUnit" handler on CDAC_UI_Hud (client.dll:0x1580c0); guess: name
bool CDAC_UI_Hud_OnStartDraggingShopUnit(CDAC_UI_Hud* pHud) {
    const DraggedShopUnitState_t& dragState = reinterpret_cast<const DraggedShopUnitState_t&>(g_DACInput.m_Opaque1b8[0x28]);
    if (dragState.m_pUnit) {
        CDAC_UI_DraggedShopUnitPanel* pPanel = reinterpret_cast<CDAC_UI_DraggedShopUnitPanel* const&>(pHud->m_Opaquec8[0]);
        pPanel->SetUnit(dragState.m_nUnitID, dragState.m_nUnitRank);
        reinterpret_cast<uint32_t&>(pHud->m_Opaque1b8[4]) = StartClientSoundEvent("DAC_UI.Arena_HoldUnit_lp");
        pHud->m_pPanel->AddClass("DraggingShopUnit");
    }
    return true;
}
