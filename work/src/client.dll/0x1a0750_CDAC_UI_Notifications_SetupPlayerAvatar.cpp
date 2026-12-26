// src: str "PlayerAvatar", "file://{images}/hud/dac_profile_avatar_%i.png", "file://{images}/hud/dac_profile_avatar_bot.png",
//      "BotHue%i", "LocalPlayer"; a member of CDAC_UI_Notifications at its callers 0x19fe40, 0x19fee0, 0x1a0000.
#define CLIENT_DLL
#include "include/cdac_ui_notifications_handlers.h"
#include "source2/client_ui_notification_items.h"
#include "source2/dac_client_player_lookup.h"
#include "source2/tier1/fmtstr.h"

extern uint32_t MurmurHash2(const void* pKey, int nLen, uint32_t nSeed); // src: client.dll:0xbf8860

// guess: name. One of the 8 default avatars, chosen by the account (or the slot of a player without one).
static inline int GetProfileAvatarIndex(const CMsgPublicPlayerState* pPlayerState) {
    enum { NUM_PROFILE_AVATARS = 8, AVATAR_HASH_SEED = 0x3501a674 };
    const uint32_t unID = pPlayerState->account_id() ? pPlayerState->account_id() : pPlayerState->player_slot();
    return MurmurHash2(&unID, sizeof(unID), AVATAR_HASH_SEED) % NUM_PROFILE_AVATARS;
}

// client.dll:0x1a0750
void CDAC_UI_Notifications::SetupPlayerAvatar(panorama::CPanel2D* pNotification, PlayerSlot_t playerSlot) {
    panorama::IUIPanel* pAvatarPanel = pNotification->m_pPanel->FindChildTraverseRequired("PlayerAvatar");
    panorama::CImagePanel* pAvatar = pAvatarPanel ? static_cast<panorama::CImagePanel*>(pAvatarPanel->ClientPtr()) : nullptr;
    if (!pAvatar)
        return;
    const CMsgPublicPlayerState* pPlayerState = FindPublicPlayerState(playerSlot);
    if (!pPlayerState)
        return;

    CUtlString strImage(CFmtStr("file://{images}/hud/dac_profile_avatar_%i.png", GetProfileAvatarIndex(pPlayerState)).Get());
    if (!pPlayerState->is_human_player()) {
        strImage = "file://{images}/hud/dac_profile_avatar_bot.png";
        AddClass(CFmtStr("BotHue%i", pPlayerState->player_slot()));
    }
    SetImageSource(pAvatar, strImage.Get());
    if (GetLocalPlayerSlot().m_nSlot == playerSlot.m_nSlot)
        pNotification->AddClass("LocalPlayer");
}
