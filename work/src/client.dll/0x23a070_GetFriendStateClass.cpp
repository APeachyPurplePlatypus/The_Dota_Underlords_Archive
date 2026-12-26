// src: str "FriendPlayingGame", "FriendPlayingGameIdle", "FriendPending",
//          "FriendOnline", "FriendOffline", "#DAC_RP_MainMenuIdle";
//      imp:tier0.dll!V_stricmp_fast;
//      client.dll:0x23a070 (613 B), neighbor of CDAC_UI_UserRichPresence (0x23a380).
#include <stddef.h>
#include <stdint.h>

#include "source2/client_dac_friend_registry.h"
#include "source2/panorama/panorama_types.h"

extern CSteamID g_LocalSteamID; // src: client.dll:0x10c9e2b

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: tier0.dll!V_stricmp_fast
}

static inline int GetFriendState(CSteamID steamID) {
    if (steamID == g_LocalSteamID) {
        return 0;
    }
    const SteamFriendRecord_t* pFriend = g_SteamFriendRegistry.FindFriend(steamID);
    int nState = -1;
    if (pFriend) {
        nState = pFriend->m_nState;
    }
    return nState;
}

static inline const char* GetFriendStatus(CSteamID steamID) {
    const SteamFriendRecord_t* pFriend = g_SteamFriendRegistry.FindFriend(steamID);
    if (pFriend) {
        return reinterpret_cast<const CUtlString*>(&pFriend->m_nUnk20)->Get();
    }
    return "";
}

// src: guess - returns the Panorama style class symbol for a friend's presence state (client.dll:0x23a070, 613 B)
panorama::CPanoramaSymbol GetFriendStateClass(const CSteamID& steamID) {
    static panorama::CPanoramaSymbol symFriendPlayingGame("FriendPlayingGame");
    static panorama::CPanoramaSymbol symFriendPlayingGameIdle("FriendPlayingGameIdle");
    static panorama::CPanoramaSymbol symFriendPending("FriendPending");
    static panorama::CPanoramaSymbol symFriendOnline("FriendOnline");
    static panorama::CPanoramaSymbol symFriendOffline("FriendOffline");

    int nState = GetFriendState(steamID);

    panorama::CPanoramaSymbol symResult;
    symResult.m_nId = 0xffff;

    switch (nState) {
    case 0:
        symResult = (V_stricmp_fast(GetFriendStatus(steamID), "#DAC_RP_MainMenuIdle") == 0)
            ? symFriendPlayingGameIdle
            : symFriendPlayingGame;
        return symResult;
    case 1:
    case 2:
        symResult = symFriendPending;
        return symResult;
    case 3:
        symResult = symFriendOnline;
        return symResult;
    case 4:
        symResult = symFriendOffline;
        return symResult;
    }

    return symResult;
}
