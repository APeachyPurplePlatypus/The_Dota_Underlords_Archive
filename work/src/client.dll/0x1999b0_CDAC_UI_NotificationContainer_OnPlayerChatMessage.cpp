// src: RTTI .?AVCDAC_UI_NotificationContainer@@ (handler registered by the constructor client.dll:0x1992e0); str "ChatMessage", "chat_msg"
#include "dac_gamemessages.pb.h"
#include "source2/client_panorama_party_match_event_parsers.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_ui_panel_layouts.h"
#include "source2/tier1/convar.h"

extern ConVar dac_chat_message_duration;           // src: client.dll:0x114a310
extern ConVar dac_leaderboard_notifications;       // src: client.dll:0x114a3a0
extern ConVar dac_show_combat_chat_in_leaderboard; // src: client.dll:0x114a440

// client.dll:0x1999b0
bool CDAC_UI_NotificationContainer::OnPlayerChatMessage(const CMsgServerToClientChatMsg& message) {
    PlayerSlot_t playerSlot;
    playerSlot.m_nSlot = message.player_slot();
    const uint32_t nMessageID = message.message_id();
    const char* pszCustomText = message.custom_text().c_str();
    const uint32_t nNotificationID = message.has_notification_id() ? message.notification_id() : 0;
    if (message.chat_type() != k_eInGameChatType_Global && !dac_show_combat_chat_in_leaderboard.GetBool())
        return true;
    const int iPlayer = m_vecPlayerSlots.Find(playerSlot);
    if (m_bFieldA8 || iPlayer == -1)
        return true;

    if (dac_leaderboard_notifications.GetBool()) {
        CUtlString strMessage = g_pDACUIHud->GetChatMessageText(playerSlot, nMessageID, pszCustomText);
        if (strMessage.IsEmpty())
            return true;
        panorama::CPanel2D* pNotification = CreateNotification("ChatMessage", nNotificationID, true);
        if (pNotification) {
            pNotification->SetDialogVariableLocString("chat_msg", strMessage.Get());
            pNotification->m_pPanel->SetAttribute("IsChat", 1);
        }
    } else {
        const float flDuration = dac_chat_message_duration.GetFloat();
        if (flDuration <= 0.0f || !g_pDACUIHud)
            return true;
        CUtlString strMessage = g_pDACUIHud->GetChatMessageText(playerSlot, nMessageID, pszCustomText);
        if (strMessage.IsEmpty())
            return true;
        SetDialogVariableLocString("chat_msg", strMessage.Get());
        m_pPanel->AddClass("ShowChatMessage");
        panorama::UIEngine()->DispatchEventAsync(flDuration, CreateUIEvent_AsyncUpdate(this));
    }
    UpdateNotifications();
    return true;
}
