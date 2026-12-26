// src: disasm (client.dll:0x15a620, 0x15a640, 0x13dec0, 0x13d560, 0x15b3e0, 0x15b400, 0x167aa0, 0x184430, 0x15aa10)
// Client UI HUD command registry action dispatchers.

#include "source2/client_ui_hud_registry_actions.h"

bool CClientUIHudActionPanel::OnDispatchSelectedUnit() {
    g_ClientUIHudCommandRegistry.DispatchUnitSelection(g_nClientUIHudSelectedUnitSlot);
    return true;
}

bool CClientUIHudActionPanel::OnApplySelectedUnit() {
    ApplySelectedUnitSlot(g_nClientUIHudSelectedUnitSlot);
    return true;
}

bool CClientUIHudActionPanel::OnDispatchBoardCommand(int32_t nCommandId) {
    g_ClientUIHudCommandRegistry.DispatchBoardCommand(nCommandId, 0);
    return true;
}

bool CClientUIHudActionPanel::OnRequestRerollShop() {
    g_ClientUIHudCommandRegistry.RequestRerollShop();
    return true;
}

bool CClientUIHudActionPanel::OnRequestBuyExperience() {
    g_ClientUIHudCommandRegistry.RequestBuyExperience();
    return true;
}

bool CClientUIHudActionPanel::OnRequestToggleShopLock() {
    g_ClientUIHudCommandRegistry.RequestToggleShopLock();
    return true;
}

bool CClientUIHudActionPanel::OnRequestSellSelectedUnit() {
    g_ClientUIHudCommandRegistry.RequestSellSelectedUnit();
    return true;
}

bool CClientUIHudActionPanel::OnRequestCycleSpectate() {
    g_ClientUIHudCommandRegistry.RequestCycleSpectateTarget();
    return true;
}

bool CClientUIHudActionPanel::OnSelectHudBenchSlot() {
    SelectHudBenchSlot(g_nClientUIHudSelectedUnitSlot);
    return true;
}
