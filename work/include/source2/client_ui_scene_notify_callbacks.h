#pragma once
// src: disasm (client.dll:0x142070, 0x15f570, 0x1834c0, 0x185be0, 0x18fe50, 0x18fe60, 0x1a7530, 0x1bd9a0, 0x1c9220, 0x1d4380)
// Client UI scene & hud notification event callbacks (0 filler arrays, 0 pad virtuals, 0 ODR).

class CClientUISceneNotifyCallbacks {
public:
    void HandleFocusReset();          // src: client.dll:0x1422f0
    void HandleShopRefresh();         // src: client.dll:0x15f5a0
    void HandleProfileHeaderUpdate(); // src: client.dll:0x1834d0
    void HandleRankBadgeUpdate();     // src: client.dll:0x185180
    void HandleCombatMeterToggle();   // src: client.dll:0x15de80
    void HandleCombatMeterReset();    // src: client.dll:0x15dbe0
    void HandleOptionViewRefresh();   // src: client.dll:0x1a6c30
    void HandlePostGameHeaderSync();  // src: client.dll:0x1bd9b0
    void HandlePopupLayoutSync();     // src: client.dll:0x1c9230
    void HandleScoreboardSortSync();  // src: client.dll:0x1d1650

    bool OnFocusReset();          // src: client.dll:0x142070
    bool OnShopRefresh();         // src: client.dll:0x15f570
    bool OnProfileHeaderUpdate(); // src: client.dll:0x1834c0
    bool OnRankBadgeUpdate();     // src: client.dll:0x185be0
    bool OnCombatMeterToggle();   // src: client.dll:0x18fe50
    bool OnCombatMeterReset();    // src: client.dll:0x18fe60
    bool OnOptionViewRefresh();   // src: client.dll:0x1a7530
    bool OnPostGameHeaderSync();  // src: client.dll:0x1bd9a0
    bool OnPopupLayoutSync();     // src: client.dll:0x1c9220
    bool OnScoreboardSortSync();  // src: client.dll:0x1d4380
};
