#define PANORAMA_GAME_INLINE_NEW
#define CLIENT_DLL
#include "source2/tier1/fmtstr.h"
#include "source2/client_notification_upvote_event.h"
#include "source2/client_ui_panel_layouts.h"
#include "source2/dac_client_player_states.h"
#include "source2/econ_item_view_styles.h"
#include "source2/tier1/convar.h"

extern ConVar dac_leaderboard_notifications;   // src: client.dll:0x114a3a0
extern ConVar dac_notification_upvote_enabled; // src: client.dll:0x114a7d0

// src: guess - slot 9 supplies the upvote style in client.dll:0x19a3bb.
static void ApplyUpvoteStyle(panorama::CPanel2D* notification) {
    constexpr int upvoteSlot = 9;
    const auto item = g_DACClientSimulation.GetLoadoutItem(GetLocalPlayerSlot(), upvoteSlot, 0);
    const uint32_t itemIndex = item.m_nValue;
    if (!itemIndex)
        return;

    const auto* definition = static_cast<const CDACItemDefinition*>(GetItemSchema()->GetItemDefinition(itemIndex, true));
    if (definition)
        notification->m_pPanel->AddClass(CUtlSymbolLarge(definition->m_pszPanoramaClass).String());
}

// src: guess - client.dll:0x19a200 builds a pending panel from a layout snippet and assigns its NotificationId.
panorama::CPanel2D* CDAC_UI_NotificationContainer::CreateNotification(const char* pszSnippet, uint32_t nNotificationID, bool bEvent) {
    if (g_DACClientSimulation.m_bInDeveloperMode)
        return nullptr;
    switch (g_DACClientSimulation.m_nGameMode) {
    case k_EDACGameMode_Sandbox:
    case k_EDACGameMode_Puzzle:
    case k_EDACGameMode_Tutorial:
    case k_EDACGameMode_Streetfight:
        return nullptr;
    }
    if (!m_pEventNotificationContainer || !dac_leaderboard_notifications.GetBool())
        return nullptr;

    auto* notification = new panorama::CPanel2D(m_pEventNotificationContainer, CFmtStr("notification%d", nNotificationID));
    if (m_pPanel->BHasLayoutSnippet(pszSnippet))
        notification->m_pPanel->LoadLayoutSnippet(pszSnippet);
    notification->m_pPanel->AddClass("NotificationItemContainer");
    notification->m_pPanel->ApplyStyles(false);

    if (bEvent && dac_notification_upvote_enabled.GetBool()) {
        notification->SetOnActivate(DACNotificationUpVoted::MakeEvent(this, nNotificationID));
        ApplyUpvoteStyle(notification);
    }
    notification->m_pPanel->SetAttribute("NotificationId", nNotificationID);
    m_vecPending.AddToTail(notification);
    return notification;
}
