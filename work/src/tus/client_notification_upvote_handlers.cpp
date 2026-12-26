// The two upvote handlers of the notification panels. Both build CMsgClientToServerUpvoteNotification, so they are linked
// together with the whole generated file: --protobuf-obj dac_gamemessages (matching New(): client.dll 0x366970, 0x3c7800).
// src: RTTI .?AVCDAC_UI_NotificationContainer@@ (handler of "DACNotificationUpVoted", registered by the constructor 0x1992e0),
//      .?AVCDAC_UI_Notifications@@ (handler of "DACNotificationActivated", registered by the constructor 0x19f170);
//      str "notification%d", "HasUpvoted"
#define SOURCE2_NO_GLOBAL_DELETE
#include "dac_gamemessages.pb.h"
#include "../client.dll/include/cdac_ui_notifications_handlers.h"
#include "source2/client_game_message_handlers.h"
#include "source2/client_ui_panel_layouts.h"
#include "source2/tier1/fmtstr.h"

// guess: name
static inline panorama::CPanel2D* FindChildPanel(panorama::CPanel2D* pParent, const char* pszID) {
    panorama::IUIPanel* pChild = pParent->m_pPanel->FindChild(pszID);
    return pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
}

// client.dll:0x19e0c0
bool CDAC_UI_NotificationContainer::OnNotificationUpVoted(uint32_t nNotificationID) {
    CMsgClientToServerUpvoteNotification msg;
    msg.set_notification_id(nNotificationID);
    GetDACGameMessageRegistry()->SendMessageToServer(k_EMsgClientToServerUpvoteNotification, msg);

    if (panorama::CPanel2D* pNotification = FindChildPanel(m_pEventNotificationContainer, CFmtStr("notification%d", nNotificationID)))
        pNotification->m_pPanel->AddClass("HasUpvoted");
    return true;
}

// client.dll:0x1a09e0
bool CDAC_UI_Notifications::OnNotificationActivated(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel, uint32_t nNotificationID) {
    CMsgClientToServerUpvoteNotification msg;
    msg.set_notification_id(nNotificationID);
    GetDACGameMessageRegistry()->SendMessageToServer(k_EMsgClientToServerUpvoteNotification, msg);

    if (panorama::CPanel2D* pNotification = FindChildPanel(m_pNotificationsContainer, CFmtStr("notification%d", nNotificationID)))
        pNotification->m_pPanel->AddClass("HasUpvoted");
    return true;
}
