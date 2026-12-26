#pragma once
// src: disasm (client.dll:0x1d8b90, 0x1df370, 0x21ef30, 0x2242a0, 0x228990, 0x22ca60, 0x240db0, 0x247060)
// Client UI HUD and overlay notification callbacks (0 filler arrays, 0 pad virtuals, 0 ODR).

class CClientUIHudNotifyCallbacks {
public:
    void HandleTooltipLayoutRefresh();   // src: client.dll:0x1d75b0
    void HandleUnitPreviewRefresh();     // src: client.dll:0x1df380
    void HandleTalentBadgeRefresh();     // src: client.dll:0x21e5f0
    void HandleUnderlordGridRefresh();   // src: client.dll:0x2242b0
    void HandleSynergyTooltipRefresh();  // src: client.dll:0x227fb0
    void HandleOverlayBannerRefresh();   // src: client.dll:0x22bc30
    void HandleMatchHistoryRefresh();    // src: client.dll:0x240dc0
    void HandleSettingsSectionRefresh(); // src: client.dll:0x246ba0

    bool OnTooltipLayoutRefresh();   // src: client.dll:0x1d8b90
    bool OnUnitPreviewRefresh();     // src: client.dll:0x1df370
    bool OnTalentBadgeRefresh();     // src: client.dll:0x21ef30
    bool OnUnderlordGridRefresh();   // src: client.dll:0x2242a0
    bool OnSynergyTooltipRefresh();  // src: client.dll:0x228990
    bool OnOverlayBannerRefresh();   // src: client.dll:0x22ca60
    bool OnMatchHistoryRefresh();    // src: client.dll:0x240db0
    bool OnSettingsSectionRefresh(); // src: client.dll:0x247060
};
