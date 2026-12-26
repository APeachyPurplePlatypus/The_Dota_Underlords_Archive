// src: disasm (client.dll:0x142070, 0x15f570, 0x1834c0, 0x185be0, 0x18fe50, 0x18fe60, 0x1a7530, 0x1bd9a0, 0x1c9220, 0x1d4380)
// Client UI scene & hud notification event callbacks.

#include "source2/client_ui_scene_notify_callbacks.h"

bool CClientUISceneNotifyCallbacks::OnFocusReset() {
    HandleFocusReset();
    return false;
}

bool CClientUISceneNotifyCallbacks::OnShopRefresh() {
    HandleShopRefresh();
    return true;
}

bool CClientUISceneNotifyCallbacks::OnProfileHeaderUpdate() {
    HandleProfileHeaderUpdate();
    return true;
}

bool CClientUISceneNotifyCallbacks::OnRankBadgeUpdate() {
    HandleRankBadgeUpdate();
    return true;
}

bool CClientUISceneNotifyCallbacks::OnCombatMeterToggle() {
    HandleCombatMeterToggle();
    return true;
}

bool CClientUISceneNotifyCallbacks::OnCombatMeterReset() {
    HandleCombatMeterReset();
    return true;
}

bool CClientUISceneNotifyCallbacks::OnOptionViewRefresh() {
    HandleOptionViewRefresh();
    return true;
}

bool CClientUISceneNotifyCallbacks::OnPostGameHeaderSync() {
    HandlePostGameHeaderSync();
    return true;
}

bool CClientUISceneNotifyCallbacks::OnPopupLayoutSync() {
    HandlePopupLayoutSync();
    return true;
}

bool CClientUISceneNotifyCallbacks::OnScoreboardSortSync() {
    HandleScoreboardSortSync();
    return true;
}
