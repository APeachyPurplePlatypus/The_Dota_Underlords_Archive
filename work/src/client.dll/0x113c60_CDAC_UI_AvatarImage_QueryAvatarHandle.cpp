// src: RTTI (.?AVCDAC_UI_AvatarImage@@), imp (steam_api64.dll!SteamInternal_ContextInit),
//      Steamworks SDK ISteamFriends::{GetSmall,GetMedium,GetLarge}FriendAvatar;
//      disasm client.dll:0x113c60
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/client_dac_avatarimage.h"

extern "C" __declspec(dllimport) void* SteamInternal_ContextInit(void* pContextInitData);

// src: Steamworks public SDK steam/isteamfriends.h (slots 34..36: +0x110, +0x118, +0x120)
class ISteamFriends {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0;
    virtual int32_t GetSmallFriendAvatar(CSteamID steamIDFriend) = 0;  // slot 34 (+0x110)
    virtual int32_t GetMediumFriendAvatar(CSteamID steamIDFriend) = 0; // slot 35 (+0x118)
    virtual int32_t GetLargeFriendAvatar(CSteamID steamIDFriend) = 0;  // slot 36 (+0x120)
};

extern void* g_SteamFriendsContextInit[];

static inline ISteamFriends* SteamFriends() {
    return *static_cast<ISteamFriends**>(SteamInternal_ContextInit(g_SteamFriendsContextInit));
}

int32_t CDAC_UI_AvatarImage::QueryAvatarHandle() {
    if (!m_steamID.IsValid()) {
        return -1;
    }

    float flWidth;
    float flHeight;
    if (HasBeenLayedOut()) {
        flWidth = m_pPanel->GetActualLayoutWidth();
        flHeight = m_pPanel->GetActualLayoutHeight();
    } else {
        flWidth = 32.0f;
        flHeight = 32.0f;
    }

    ISteamFriends* pSteamFriends = SteamFriends();
    if (!pSteamFriends) {
        return -1;
    }

    float flSize = (flHeight > flWidth) ? flHeight : flWidth;
    if (flSize <= 0.0f || flSize > 64.0f) {
        return pSteamFriends->GetLargeFriendAvatar(m_steamID);
    }
    if (flSize > 32.0f) {
        return pSteamFriends->GetMediumFriendAvatar(m_steamID);
    }
    return pSteamFriends->GetSmallFriendAvatar(m_steamID);
}
