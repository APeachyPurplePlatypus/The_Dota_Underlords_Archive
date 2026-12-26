#pragma once
// src: disasm (client.dll:0x09d370, 0x09f920, 0x0ca0b0, 0x0cb100, 0x0eb780, 0x118530, 0x118a30, 0x11be00, 0x11c8f0, 0x125e50)
// Client UI panel notification event callbacks (0 filler arrays, 0 pad virtuals, 0 ODR).

class CClientUIPanelNotifyCallbacks {
public:
    void HandleChallengeRefresh();    // src: client.dll:0x09d560
    void HandleBattlePassRefresh();   // src: client.dll:0x09f9e0
    void HandleCityCrawlRefresh();    // src: client.dll:0x0ca290
    void HandleAudioOptionRefresh();  // src: client.dll:0x0cb380
    void HandleLobbySyncRefresh();    // src: client.dll:0x648cc0
    void HandleDraftPanelClose();     // src: client.dll:0x117ef0
    void HandleDraftPanelConfirm();   // src: client.dll:0x1190a0
    void HandleRosterGridRefresh();   // src: client.dll:0x11ca40
    void HandleRosterDetailRefresh(); // src: client.dll:0x11d450
    void HandleBenchToggleRefresh();  // src: client.dll:0x0f9140

    bool OnChallengeRefresh();    // src: client.dll:0x09d370
    bool OnBattlePassRefresh();   // src: client.dll:0x09f920
    bool OnCityCrawlRefresh();    // src: client.dll:0x0ca0b0
    bool OnAudioOptionRefresh();  // src: client.dll:0x0cb100
    bool OnLobbySyncRefresh();    // src: client.dll:0x0eb780
    bool OnDraftPanelClose();     // src: client.dll:0x118530
    bool OnDraftPanelConfirm();   // src: client.dll:0x118a30
    bool OnRosterGridRefresh();   // src: client.dll:0x11be00
    bool OnRosterDetailRefresh(); // src: client.dll:0x11c8f0
    bool OnBenchToggleRefresh();  // src: client.dll:0x125e50
};
