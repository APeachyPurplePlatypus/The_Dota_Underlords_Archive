// src: disasm (client.dll:0x1d8b90, 0x1df370, 0x21ef30, 0x2242a0, 0x228990, 0x22ca60, 0x240db0, 0x247060)
// Client UI HUD and overlay notification callbacks.

#include "source2/client_ui_hud_notify_callbacks.h"

bool CClientUIHudNotifyCallbacks::OnTooltipLayoutRefresh() {
    HandleTooltipLayoutRefresh();
    return true;
}

bool CClientUIHudNotifyCallbacks::OnUnitPreviewRefresh() {
    HandleUnitPreviewRefresh();
    return true;
}

bool CClientUIHudNotifyCallbacks::OnTalentBadgeRefresh() {
    HandleTalentBadgeRefresh();
    return true;
}

bool CClientUIHudNotifyCallbacks::OnUnderlordGridRefresh() {
    HandleUnderlordGridRefresh();
    return true;
}

bool CClientUIHudNotifyCallbacks::OnSynergyTooltipRefresh() {
    HandleSynergyTooltipRefresh();
    return true;
}

bool CClientUIHudNotifyCallbacks::OnOverlayBannerRefresh() {
    HandleOverlayBannerRefresh();
    return true;
}

bool CClientUIHudNotifyCallbacks::OnMatchHistoryRefresh() {
    HandleMatchHistoryRefresh();
    return true;
}

bool CClientUIHudNotifyCallbacks::OnSettingsSectionRefresh() {
    HandleSettingsSectionRefresh();
    return true;
}
