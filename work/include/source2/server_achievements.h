#pragma once
// src: RTTI (.?AVCServerAchievementManager@@, .?AVIAchievementMgr@@, .?AVCGameEventListener@@ in server.dll, COLs 0xfbf430, 0xfbf480);
//      str (`"entity_killed"`, `"entity_hurt"`,
//           `"Achievements disabled: in commentary mode.\n"`,
//           `"Achievements disabled: cheats turned on in this app session.\n"`);
//      imp:tier0.dll!Msg, imp:tier0.dll!_V_strncpy, imp:tier0.dll!_V_strncmp;
//      schema (work/schemas/server.dll.json via work/include/source2/server_entities.h)
// Standalone Source 2 server CServerAchievementManager header (reads server_entities.h & gameeventmanager.h read-only).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "server_entities.h"
#include "gameeventlistener.h"
#include "steamclientpublic.h"
#include "steam_callback.h"
#include "tier1/utlmap.h"

extern "C" {
__declspec(dllimport) void Msg(const char* pMsg, ...);
__declspec(dllimport) void Warning(const char* pMsg, ...);
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
__declspec(dllimport) int _V_strncmp(const char* s1, const char* s2, int count);
}

// src: guess - server.dll:0x09a850 compares signed achievement IDs.
bool AchievementIdLess(const int& lhs, const int& rhs);

class IAchievementMgr;
class CBaseAchievement;
class IAchievementInterface;

// src: public Steamworks SDK isteamgameserverstats.h (4 byte packing)
#pragma pack(push, 4)
struct GSStatsReceived_t {
    enum { k_iCallback = 1800 };
    int m_eResult;          // EResult
    uint64_t m_steamIDUser; // CSteamID
};
struct GSStatsStored_t {
    enum { k_iCallback = 1801 };
    int m_eResult;          // EResult
    uint64_t m_steamIDUser; // CSteamID
};
#pragma pack(pop)

// What the manager keeps for one player; allocated with 0x140 bytes (server.dll:0x09a600 deletes it with that size after
// the destructor 0x0961d0). Member names after CAchievementMgr of the public Source SDK 2013 achievementmgr.h where the use
// is the same.
// src: RTTI .?AV?$CCallback@VCPlayerAchievementState@@UGSStatsReceived_t@@$0A@@@ (class name);
//      server.dll:0x0997c0 (OnPlayerConnected allocates it, calls the constructor and Init)
class CPlayerAchievementState {
public:
    CPlayerAchievementState(int32_t nPlayerID, CSteamID steamID); // src: server.dll:0x096060
    ~CPlayerAchievementState();                                   // src: server.dll:0x0961d0
    void Init(IAchievementMgr* pMgr);                             // src: server.dll:0x0967c0
    void OnUserStatsReceived(GSStatsReceived_t* pUserStatsReceived); // src: server.dll:0x097310 guess: name (SDK Steam_OnUserStatsReceived)
    void OnUserStatsStored(GSStatsStored_t* pUserStatsStored); // src: server.dll:0x0976d0 guess: name (SDK Steam_OnUserStatsStored)
    static void* operator new(size_t n) { return g_pMemAlloc->Alloc(n); }

    CUtlMap<int, CBaseAchievement*> m_mapAchievement;      // +0x00 deleted element by element in 0x0961d0
    CUtlVector<CBaseAchievement*> m_vecAchievement;        // +0x28 server.dll:0x099520, 0x0996d0
    CUtlVector<CBaseAchievement*> m_vecKillEventListeners; // +0x40 SDK name (position)
    CUtlVector<CBaseAchievement*> m_vecMapEventListeners;  // +0x58 SDK name; server.dll:0x099120
    CUtlVector<CBaseAchievement*> m_vecComponentListeners; // +0x70 SDK name; server.dll:0x099120
    CUtlVector<CBaseAchievement*> m_vecAchievementInOrder; // +0x88 server.dll:0x0995f0
    CUtlVector<CBaseAchievement*> m_vecHurtEventListeners; // +0xa0 server.dll:0x098ea0; guess: name
    int m_nUnknownb8;                                      // +0xb8 guess: use not known; 0 in the constructor
    bool m_bDirty;                                         // +0xbc server.dll:0x099cb0
    CUtlVector<int> m_AchievementsAwarded;                 // +0xc0 SDK name; OnUserStatsStored drops the first one
    CUtlVector<int> m_vecAwards;                           // +0xd8 server.dll:0x099b80; guess: the element type
    int32_t m_nPlayerID;                                   // +0xf0 first argument of the constructor; server.dll:0x097d11
    uint64_t m_ulSteamID;                                  // +0xf8 server.dll:0x097bfd, 0x0976d6; a CSteamID as a number: the constructor does not zero it
    // guess: member names, after the public SDK
    CCallback<CPlayerAchievementState, GSStatsReceived_t> m_CallbackUserStatsReceived; // +0x100
    CCallback<CPlayerAchievementState, GSStatsStored_t> m_CallbackUserStatsStored;     // +0x120
};
static_assert(offsetof(CPlayerAchievementState, m_vecAchievement) == 0x28, "CPlayerAchievementState::m_vecAchievement");
static_assert(offsetof(CPlayerAchievementState, m_vecAchievementInOrder) == 0x88, "CPlayerAchievementState::m_vecAchievementInOrder");
static_assert(offsetof(CPlayerAchievementState, m_bDirty) == 0xbc, "CPlayerAchievementState::m_bDirty");
static_assert(offsetof(CPlayerAchievementState, m_vecAwards) == 0xd8, "CPlayerAchievementState::m_vecAwards");
static_assert(sizeof(CPlayerAchievementState) == 0x140, "CPlayerAchievementState size");

class IAchievementMgr {
public:
    // src: public Source SDK 2013 iachievementmgr.h (method names); the player argument is from the shipped code
    virtual IAchievementInterface* GetAchievementByIndex(int nIndex, int nPlayer);          // slot 0
    virtual IAchievementInterface* GetAchievementByDisplayOrder(int nOrder, int nPlayer);   // slot 1 (+0x08) guess: name
    virtual void AchSlot2(); virtual void AchSlot3();
    virtual int GetAchievementCount(int nPlayer);                                           // slot 4 (+0x20)
    virtual void AchSlot5(); virtual void AchSlot6();
    virtual void OnMapEvent(const char* pszEventName, int nPlayer); // slot 7 (+0x38) SDK name; nPlayer -1 = every player
    virtual void SaveGlobalStateIfDirty();               // slot 8 (+0x40) SDK name
    virtual void AchSlot9();
    virtual const CUtlVector<int>& GetAwards(int nPlayer); // slot 10 (+0x50) guess: name and element type
    virtual bool WereCheatsEverOn();                     // slot 11 (+0x58)
    virtual void SetDirty(bool bDirty, int nPlayer);     // slot 12 (+0x60)
    virtual bool CheckAchievementsEnabled();             // slot 13 (+0x68)
    virtual const char* GetMapName();                    // slot 14 (+0x70)
    virtual void AchSlot15(); virtual void AchSlot16();
    virtual void OnPlayerConnected(CBasePlayer* pPlayer);    // slot 17 (+0x88): server.dll:0x0997c0
    virtual void OnPlayerDisconnected(CBasePlayer* pPlayer); // slot 18 (+0x90) guess: name
    virtual void AchSlot19();
    virtual bool HasMapPrefix(const char* pszPrefix);    // slot 20 (+0xa0)

    uint64_t m_nAchBaseReserved;          // +0x08 (CServerAchievementManager+0x28)
};
static_assert(sizeof(IAchievementMgr) == 0x10, "IAchievementMgr size");

class IEngineServerAch {
public:
    virtual void EngSlot0(); virtual void EngSlot1(); virtual void EngSlot2(); virtual void EngSlot3();
    virtual void EngSlot4(); virtual void EngSlot5(); virtual void EngSlot6(); virtual void EngSlot7();
    virtual void EngSlot8(); virtual void EngSlot9(); virtual void EngSlot10(); virtual void EngSlot11();
    virtual void EngSlot12(); virtual void EngSlot13(); virtual void EngSlot14(); virtual void EngSlot15();
    virtual void EngSlot16(); virtual void EngSlot17(); virtual void EngSlot18(); virtual void EngSlot19();
    virtual void EngSlot20(); virtual void EngSlot21(); virtual void EngSlot22(); virtual void EngSlot23();
    virtual void EngSlot24(); virtual void EngSlot25(); virtual void EngSlot26(); virtual void EngSlot27();
    virtual int32_t GetClientPlayerID(int32_t nPlayerSlot);                  // slot 28 (+0xe0) guess: name; CServerAchievementManager::GetPlayerID returns it
    virtual void EngSlot29(); virtual void EngSlot30(); virtual void EngSlot31();
    virtual void EngSlot32(); virtual void EngSlot33(); virtual void EngSlot34(); virtual void EngSlot35();
    virtual void EngSlot36(); virtual void EngSlot37(); virtual void EngSlot38(); virtual void EngSlot39();
    virtual void EngSlot40(); virtual void EngSlot41(); virtual void EngSlot42(); virtual void EngSlot43();
    virtual void EngSlot44(); virtual void EngSlot45(); virtual void EngSlot46(); virtual void EngSlot47();
    virtual void EngSlot48(); virtual void EngSlot49(); virtual void EngSlot50(); virtual void EngSlot51();
    virtual void EngSlot52(); virtual void EngSlot53(); virtual void EngSlot54(); virtual void EngSlot55();
    virtual void UnloadSpawnGroup(uint32_t hGroup, int flags); // src: guess - server.dll:0x3cdab1, slot 56 (+0x1c0)
    virtual void EngSlot57(); virtual void EngSlot58(); virtual void EngSlot59();
    virtual void EngSlot60(); virtual void EngSlot61(); virtual void EngSlot62(); virtual void EngSlot63();
    virtual void EngSlot64(); virtual void EngSlot65(); virtual void EngSlot66(); virtual void EngSlot67();
    virtual const CSteamID* GetClientSteamIDPtr(int32_t nEntIndex); // slot 68 (+0x220): server.dll:0x0997c0
    virtual void EngSlot69(); virtual void EngSlot70(); virtual void EngSlot71();
    virtual void EngSlot72(); virtual void EngSlot73(); virtual void EngSlot74(); virtual void EngSlot75();
    virtual void EngSlot76(); virtual void EngSlot77(); virtual void EngSlot78(); virtual void EngSlot79();
    virtual void RegisterServerAchievementMgr(IAchievementMgr* pMgr);  // slot 80 (+0x280)
    virtual IAchievementMgr* GetAchievementMgr();                      // slot 81 (+0x288): 0x89a130; public Source SDK eiface.h
    virtual void EngSlot82(); virtual void EngSlot83(); virtual void EngSlot84();
    virtual class IPVS* GetPVS(uint32_t nWorldId); // src: guess - server.dll:0x92b74c, slot 85 (+0x2a8)
};

void Server_QueryEntityIndex(const CBaseEntity* pEntity, int32_t* pOutIndex); // src: server.dll:0xb18d20

// src: guess - server listener registration in CServerAchievementManager::Init.
inline void CGameEventListener::ListenForGameEvent(const char* pszEventName) {
    IGameEventManager2* pMgr = g_pGameEventManager;
    m_bRegisteredForEvents = true;
    pMgr->AddListener(this, pszEventName, true);
}

class CServerAchievementManager
    : public CAutoGameSystem
    , public CGameEventListener
    , public IAchievementMgr {
public:
    CServerAchievementManager();
    ~CServerAchievementManager() override;
    void FireGameEvent(IGameEvent* event) override;
    void SetGameSystemGlobal(IGameSystem* pSystem) override; // server.dll:0x096020
    bool Init() override;                                  // server.dll:0x097a10 (109 B)
    void Shutdown() override;                              // server.dll:0x097a80 (34 B)
    // Legacy names for the independently compiled bodies of slots 22 and 3.
    void v22() override;
    void GameInit(const EventGameInit_t& msg) override;
    // own slots after the destructor (38)
    virtual void MgrSlot39();                             // 0x095180, empty
    // The caller 0x0997c0 tests the 32-bit result for "no valid PlayerID".
    virtual int32_t GetPlayerID(CBasePlayer* pPlayer);    // slot 40 (+0x140): server.dll:0x099790 (44 B)
    virtual void OnKillEvent(CBaseEntity* pVictim, CBaseEntity* pAttacker, CBaseEntity* pInflictor, IGameEvent* event); // slot 41 (+0x148): server.dll:0x098c30 (615 B); SDK name
    virtual void OnHurtEvent(CBaseEntity* pVictim, CBaseEntity* pAttacker, CBaseEntity* pInflictor, IGameEvent* event); // slot 42 (+0x150): server.dll:0x098ea0 (631 B); guess: name
    virtual bool MgrSlot43();                             // slot 43 (+0x158): 0x0951f0 returns true
    virtual void FrameUpdatePostEntityThink();            // server.dll:0x097ab0 (56 B)
    virtual void LevelInitPreEntity();                    // server.dll:0x097af0 (67 B)
    bool CheckAchievementsEnabled() override;              // server.dll:0x098890 (83 B)
    void OnPlayerConnected(CBasePlayer* pPlayer) override; // slot 17 (+0x88): server.dll:0x0997c0 (653 B, 8 chunks)
    bool HasMapPrefix(const char* pszPrefix) override;     // server.dll:0x09a020 (80 B)
    IAchievementInterface* GetAchievementByIndex(int nIndex, int nPlayer) override;        // server.dll:0x099520
    IAchievementInterface* GetAchievementByDisplayOrder(int nOrder, int nPlayer) override; // server.dll:0x0995f0
    int GetAchievementCount(int nPlayer) override;          // server.dll:0x0996d0
    const CUtlVector<int>& GetAwards(int nPlayer) override; // server.dll:0x099b80
    void SetDirty(bool bDirty, int nPlayer) override;       // server.dll:0x099cb0
    void OnPlayerDisconnected(CBasePlayer* pPlayer) override; // server.dll:0x099a50

    void OnMapEvent(const char* pszEventName, int nPlayer) override; // server.dll:0x099120
    void SaveGlobalStateIfDirty() override;                // server.dll:0x097ca0
    void SaveGlobalState(int nPlayer);                     // SDK name; server.dll:0x097b40
    void PreRestoreSavedGame();                            // SDK name; server.dll:0x0983d0
    void PostRestoreSavedGame();                           // SDK name; server.dll:0x098630
    CPlayerAchievementState* FindPlayerState(int nPlayer) const     // guess: name; expanded in the interface functions
    {
        int i = m_mapAchievement.FindKey(nPlayer);
        if (i == m_mapAchievement.InvalidIndex())
            return nullptr;
        return m_mapAchievement[i];
    }

    CUtlMap<int, CPlayerAchievementState*> m_mapAchievement; // +0x30 keyed by player
    bool m_bReserved58;                   // +0x58
    bool m_bCheatsEverOn;                 // +0x59
    uint16_t m_nAlign5a;                  // +0x5a
    uint32_t m_nReserved5c;               // +0x5c
    char m_szMap[260];                    // +0x60..+0x164
    uint32_t m_nAlign164;                 // +0x164
};
static_assert(offsetof(CServerAchievementManager, m_bCheatsEverOn) == 0x59, "CServerAchievementManager::m_bCheatsEverOn");
static_assert(offsetof(CServerAchievementManager, m_szMap) == 0x60, "CServerAchievementManager::m_szMap");
static_assert(sizeof(CServerAchievementManager) == 0x168, "CServerAchievementManager size");

extern IEngineServerAch* g_pEngineServerAch;      // src: server.dll:0x12b5fb8
extern ConVar* g_pConVar_sv_cheats_ach;           // src: server.dll:0x12b5660
extern ConVar* g_pConVar_achievements_disabled;   // src: server.dll:0x126efb8
extern bool g_bInCommentaryMode;                  // src: server.dll:0x12b4308
