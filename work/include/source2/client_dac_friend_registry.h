#pragma once
// The client's Steam friend records. src: the object at client.dll:0x10af210 and its lookup 0x6c6b20 (first used in
// work/src/client.dll/0x0fc120_IsSteamFriendMatch.cpp). guess: type and member names.
#include <stddef.h>
#include <stdint.h>

#include "source2/steamclientpublic.h"
#include "source2/tier1/utlstring.h"

struct SteamFriendRecord_t {
    CSteamID m_steamID;         // +0x00
    uint64_t m_nFlags08;        // +0x08
    uint64_t m_nFlags10;        // +0x10
    int32_t m_nState;           // +0x18
    CUtlString m_strStatus;     // +0x20 guess: name ("#DAC_RP_IDLE", "#DAC_RP_FINDING_MATCH", client.dll:0x142329)
    CUtlString m_strRichPresence; // +0x28 shown as "user_rich_presence" (client.dll:0x23a380)
};
static_assert(offsetof(SteamFriendRecord_t, m_nState) == 0x18, "SteamFriendRecord_t::m_nState");
static_assert(offsetof(SteamFriendRecord_t, m_strRichPresence) == 0x28, "SteamFriendRecord_t::m_strRichPresence");

class CSteamFriendRegistry {
public:
    const SteamFriendRecord_t* FindFriend(CSteamID steamID) const; // src: client.dll:0x6c6b20

    const char* GetRichPresence(const CSteamID& steamID) const {
        const SteamFriendRecord_t* pFriend = FindFriend(steamID);
        return pFriend ? pFriend->m_strRichPresence.Get() : "";
    }
};

extern CSteamFriendRegistry g_SteamFriendRegistry; // src: client.dll:0x10af210
