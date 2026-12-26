// src: guess - Steam friend relationship check (client.dll:0x0fc120, 211 B)

#include <stdint.h>

extern "C" __declspec(dllimport) void** SteamInternal_ContextInit(void* pContextInitData);

union CSteamIDPacked {
    struct SteamIDComponent_t {
        uint32_t m_unAccountID;
        uint32_t m_unAccountInstance : 20;
        uint32_t m_EAccountType : 4;
        uint32_t m_EUniverse : 8;
    } m_comp;
    uint64_t m_unAll64Bits;

    CSteamIDPacked() {}

    void Set(uint32_t unAccountID, int eUniverse, int eAccountType) {
        m_comp.m_unAccountID = unAccountID;
        m_comp.m_EUniverse = static_cast<uint32_t>(eUniverse);
        m_comp.m_EAccountType = static_cast<uint32_t>(eAccountType);
        m_comp.m_unAccountInstance = (eAccountType == 1) ? 1u : 0u;
    }
};

struct ISteamUtilsLite {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual int GetConnectedUniverse() = 0; // +0x10
};

struct ISteamFriendsLite {
    virtual void VSlot0() = 0;
    virtual void VSlot1() = 0;
    virtual void VSlot2() = 0;
    virtual void VSlot3() = 0;
    virtual void VSlot4() = 0;
    virtual int GetFriendRelationship(uint64_t steamIDFriend) = 0; // +0x28 (slot 5)
};

struct FriendRecord_t {
    uint64_t m_unSteamID;
    uint64_t m_nFlags08;
    uint64_t m_nFlags10;
    int32_t m_nState; // +0x18
};

struct CFriendRegistry {
    FriendRecord_t* FindRecord(uint64_t steamID); // src: client.dll:0x6c6b20
};

extern uint32_t g_nLocalAccount_10c9e2b; // src: client.dll:0x10c9e2b
extern int g_eCachedUniverse_118e7f8;    // src: client.dll:0x118e7f8
extern uint8_t g_SteamCtx1052d50[];      // src: client.dll:0x1052d50
extern uint8_t g_SteamCtx1052b30[];      // src: client.dll:0x1052b30
extern CFriendRegistry g_FriendRegistry; // src: client.dll:0x10af210

static inline int GetSteamUniverse() {
    if (g_eCachedUniverse_118e7f8 == 0) {
        void** ppUtils = SteamInternal_ContextInit(&g_SteamCtx1052d50);
        if (*ppUtils) {
            ISteamUtilsLite* pUtils = static_cast<ISteamUtilsLite*>(*SteamInternal_ContextInit(&g_SteamCtx1052d50));
            g_eCachedUniverse_118e7f8 = pUtils->GetConnectedUniverse();
        }
    }
    return g_eCachedUniverse_118e7f8;
}

// src: guess - IsSteamFriendWithState3 (client.dll:0x0fc120, 211 B)
bool IsSteamFriendWithState3(uint32_t unAccountID) {
    if (unAccountID == 0 || unAccountID == g_nLocalAccount_10c9e2b) {
        return false;
    }

    int eUniverse = GetSteamUniverse();
    if (eUniverse == 0) {
        eUniverse = 4;
    }

    CSteamIDPacked steamID;
    steamID.Set(unAccountID, eUniverse, 1);

    ISteamFriendsLite* pFriends = static_cast<ISteamFriendsLite*>(*SteamInternal_ContextInit(&g_SteamCtx1052b30));
    if (!pFriends) {
        return false;
    }

    if (pFriends->GetFriendRelationship(steamID.m_unAll64Bits) != 3) {
        return false;
    }

    FriendRecord_t* pRec = g_FriendRegistry.FindRecord(steamID.m_unAll64Bits);
    if (!pRec || pRec->m_nState != 3) {
        return false;
    }

    return true;
}
