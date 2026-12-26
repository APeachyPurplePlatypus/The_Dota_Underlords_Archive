// src: disasm (client.dll:0x09d370, 0x09f920, 0x0ca0b0, 0x0cb100, 0x0eb780, 0x118530, 0x118a30, 0x11be00, 0x11c8f0, 0x125e50)
// Client UI panel notification event callbacks.

#include "source2/client_ui_panel_notify_callbacks.h"

bool CClientUIPanelNotifyCallbacks::OnChallengeRefresh() {
    HandleChallengeRefresh();
    return true;
}

bool CClientUIPanelNotifyCallbacks::OnBattlePassRefresh() {
    HandleBattlePassRefresh();
    return true;
}

bool CClientUIPanelNotifyCallbacks::OnCityCrawlRefresh() {
    HandleCityCrawlRefresh();
    return true;
}

bool CClientUIPanelNotifyCallbacks::OnAudioOptionRefresh() {
    HandleAudioOptionRefresh();
    return true;
}

bool CClientUIPanelNotifyCallbacks::OnLobbySyncRefresh() {
    HandleLobbySyncRefresh();
    return true;
}

bool CClientUIPanelNotifyCallbacks::OnDraftPanelClose() {
    HandleDraftPanelClose();
    return true;
}

bool CClientUIPanelNotifyCallbacks::OnDraftPanelConfirm() {
    HandleDraftPanelConfirm();
    return true;
}

bool CClientUIPanelNotifyCallbacks::OnRosterGridRefresh() {
    HandleRosterGridRefresh();
    return true;
}

bool CClientUIPanelNotifyCallbacks::OnRosterDetailRefresh() {
    HandleRosterDetailRefresh();
    return true;
}

bool CClientUIPanelNotifyCallbacks::OnBenchToggleRefresh() {
    HandleBenchToggleRefresh();
    return true;
}
