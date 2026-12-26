#pragma once
// src: disasm (client.dll:0x15a620, 0x15a640, 0x13dec0, 0x13d560, 0x15b3e0, 0x15b400, 0x167aa0, 0x184430, 0x15aa10)
// Client UI HUD command registry action dispatchers (0 filler arrays, 0 pad virtuals, 0 ODR).

#include <stdint.h>

class CClientUIHudCommandRegistry {
public:
    void DispatchUnitSelection(int32_t nUnitSlot);                 // src: client.dll:0x6539a0
    void DispatchBoardCommand(int32_t nCommandId, int32_t nFlags); // src: client.dll:0x655c70
    void RequestRerollShop();                                      // src: client.dll:0x654e00
    void RequestBuyExperience();                                   // src: client.dll:0x653d60
    void RequestToggleShopLock();                                  // src: client.dll:0x653ed0
    void RequestSellSelectedUnit();                                // src: client.dll:0x653bf0
    void RequestCycleSpectateTarget();                             // src: client.dll:0x65cb80
};

extern CClientUIHudCommandRegistry g_ClientUIHudCommandRegistry; // src: client.dll:0x1158aa0
extern int32_t g_nClientUIHudSelectedUnitSlot;                   // src: client.dll:0x1158c50

class CClientUIHudActionPanel {
public:
    void ApplySelectedUnitSlot(int32_t nUnitSlot); // src: client.dll:0x15a660
    void SelectHudBenchSlot(int32_t nUnitSlot);    // src: client.dll:0x15aa30

    bool OnDispatchSelectedUnit();                   // src: client.dll:0x15a620
    bool OnApplySelectedUnit();                      // src: client.dll:0x15a640
    bool OnDispatchBoardCommand(int32_t nCommandId); // src: client.dll:0x13dec0
    bool OnRequestRerollShop();                      // src: client.dll:0x13d560
    bool OnRequestBuyExperience();                   // src: client.dll:0x15b3e0
    bool OnRequestToggleShopLock();                  // src: client.dll:0x15b400
    bool OnRequestSellSelectedUnit();                // src: client.dll:0x167aa0
    bool OnRequestCycleSpectate();                   // src: client.dll:0x184430
    bool OnSelectHudBenchSlot();                     // src: client.dll:0x15aa10
};
