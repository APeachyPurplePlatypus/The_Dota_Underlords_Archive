#pragma once
// src: RTTI .?AVCDACClientSimulation@@ (client.dll): bases CAutoGameSystem, IGameNetBufferHandler (+0x10),
//      IGameResourceManifestLoadCompletionCallback (+0x18), IDACGameManager::IChangeHandler (+0x20);
//      layout: constructor client.dll:0x667bf0, DACManifestSet_t constructor client.dll:0x665e90.
// Canonical Source 2 CDACClientSimulation header.

#include <stddef.h>
#include "source2/tier1/utlstringmap.h"
#include "source2/tier1/utlstring.h"
#include <stdint.h>

#include "source2/entity_common.h"
#include "source2/dac_game_manager.h"
#include "source2/client_player_slot.h"
#include "source2/game_resource_service.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlvector.h"

class CMsgClientConnectionStarted; // dac_gamemessages.proto
class CMsgPublicPlayerState;       // dac_gamemessages.proto
class CMsgMatchState;              // dac_gamemessages.proto

// Lightweight layout mirror of CMsgGameModeState (dac_gamemessages.pb.h, sizeof 0x28, vtable client.dll:0xdc0508)
// used when dac_gamemessages.pb.h is not included before this header.
struct CMsgGameModeStateLayout_t {
    void* m_pVtable;
    void* m_pInternalMetadata;
    uint32_t m_nHasBits;
    int32_t m_nCachedSize;
    void* m_pDetails;
    uint32_t m_nOneofCase;
};
static_assert(sizeof(CMsgGameModeStateLayout_t) == 0x28, "CMsgGameModeStateLayout_t size");

// src: RTTI .?AVIGameNetBufferHandler@@ (vtable client.dll:0xe42c20, 2 slots)
class IGameNetBufferHandler {
public:
    virtual ~IGameNetBufferHandler() {} // slot 0
    virtual void OnNetBuffer() = 0;     // slot 1, guess: name; the parameters are not read yet
};

// src: RTTI .?AVIGameResourceManifestLoadCompletionCallback@@ (2 slots in CDACClientSimulation, client.dll:0xe42710)
class IGameResourceManifestLoadCompletionCallback {
public:
    virtual void OnManifestLoadCompleted() = 0; // slot 0, guess: name; the parameters are not read yet
    virtual void OnManifestReleased() = 0;      // slot 1, guess: name; the parameters are not read yet
};

// guess: names. The manifests of one precache group: queued by client.dll:0x6692e0 ("DACGlobalManifest"), started in
// order by client.dll:0x669670, released by client.dll:0x6698d0 and CDACClientSimulation::Shutdown.
struct DACManifestSet_t {
    DACManifestSet_t();  // src: client.dll:0x665e90
    ~DACManifestSet_t(); // src: client.dll:0x665ee0

    void FreeManifests() {
        for (int i = 0; i < m_vecManifests.Count(); i++) {
            g_pGameResourceService->FreeGameResourceManifest(m_vecManifests[i]);
        }
        m_vecManifests.RemoveAll();
        m_vecLoadingManifests.RemoveAll();
        m_nStartedManifests = 0;
    }

    CGameResourceManifestLock m_ManifestLock;                // +0x00
    IEntityPrecacheConfiguration* m_pPrecacheConfiguration;  // +0xc0 result of LockGameResourceManifest
    int m_nStartedManifests;                                 // +0xc8
    bool m_bDeferrable;                                      // +0xcc set on the second set of a round; 0x6694e0 skips it
    CUtlVector<HGameResourceManifest> m_vecManifests;        // +0xd0
    CUtlVector<HGameResourceManifest> m_vecLoadingManifests; // +0xe8
};
static_assert(offsetof(DACManifestSet_t, m_nStartedManifests) == 0xc8, "DACManifestSet_t::m_nStartedManifests");
static_assert(offsetof(DACManifestSet_t, m_vecManifests) == 0xd0, "DACManifestSet_t::m_vecManifests");
static_assert(offsetof(DACManifestSet_t, m_vecLoadingManifests) == 0xe8, "DACManifestSet_t::m_vecLoadingManifests");
static_assert(sizeof(DACManifestSet_t) == 0x100, "DACManifestSet_t size");

// guess: names. src: client.dll:0x667c40..0x667c75 (constructed three times), "definition %d tier %d" of client.dll:0x6694e0:
// the outer index is the definition set, the inner one the tier.
struct DACDefinitionManifests_t {
    enum { NUM_TIERS = 2 };

    DACManifestSet_t m_Tiers[NUM_TIERS]; // +0x000
    bool m_bLoading;                     // +0x200
    bool m_bComplete;                    // +0x201
};
static_assert(sizeof(DACDefinitionManifests_t) == 0x210, "DACDefinitionManifests_t size");

class CDACClientSimulation
    : public CAutoGameSystem,
      public IGameNetBufferHandler,
      public IGameResourceManifestLoadCompletionCallback,
      public IDACGameManager::IChangeHandler {
public:
    enum { NUM_DEFINITION_SETS = 3 }; // guess: name

    void Shutdown() override;               // slot 2, src: client.dll:0x66be70
    void GameDeactivate(const EventGameDeactivate_t& msg) override; // slot 11, src: client.dll:0x66c7d0

    void OnNetBuffer() override;
    void OnManifestLoadCompleted() override;
    void OnManifestReleased() override;
    void OnGameManagerChanged() override;

    // src: str "CDACClientSimulation::OnClientConnectionStarted" (assert text; expanded in client.dll:0x66d650)
    void OnClientConnectionStarted(const CMsgClientConnectionStarted& msg);
    // src: guess - client.dll:0x6736b0 checks local public state health.
    uint32_t GetLocalAccountID() const;
    void SetSelectedPlayerSlot(PlayerSlot_t slot); // src: guess - client.dll:0x673b60, called on DACSelectPlayerSlot
    PlayerSlot_t GetLocalPlayerSlot() const;
    // src: guess - client.dll:0x674d80 resolves a player loadout slot to an item definition.
    class item_definition_index_t GetLoadoutItem(PlayerSlot_t player, int slot, uint16_t variant) const;
    bool IsLocalPlayerAlive() const;
    bool IsLocalPlayerSpectating() const; // src: client.dll:0x6737a0; guess: name (true for a dead player and without a slot)
    // guess: name. All public player states.
    CUtlVector<const class CMsgPublicPlayerState*>& GetPublicPlayerStates(CUtlVector<const class CMsgPublicPlayerState*>& vecPlayerStates); // src: client.dll:0x6732f0 (returns its argument, read by 0x62ab73)
    // The state of the other player of the same lobby_team, null without one. guess: name
    const class CMsgPublicPlayerState* FindPartnerState(const CMsgPublicPlayerState* pPlayerState); // src: client.dll:0x673450
    bool IsLocalPlayerUnit(int nEntIndex) const;  // src: client.dll:0x673570; guess: name (a unit of the local player's state)
    bool CanFastForward() const;                  // src: client.dll:0x6774f0; guess: name (class "CanFastForward", 0x153201)
    // src: guess - client.dll:0x6780f0 increments the local command sequence.
    uint64_t NextSequenceNumber();
    // src: guess - client.dll:0x6773e0 floors the countdown and clamps to zero.
    int GetRoundTimeRemaining() const;
    void InitMatch(void** ppNetMsg);
    class C_DAC_NPC* FindUnitByEntIndex(int nEntIndex);  // src: client.dll:0x673000 (map at +0xc78); guess: name
    CUtlVector<class C_DAC_NPC*> GetVisibleUnits();      // src: client.dll:0x673870 (the units of +0xc78 whose ShouldDraw is true); guess: name
    void AssignItemToUnit(int nItemID, int nUnitEntIndex); // src: client.dll:0x677f80; guess: name
    void SetWorldLayerEnabled(const char* pszEntityName, bool bEnabled); // src: client.dll:0x674c40; guess: name
    void LoadUnitSpawnGroup(); // src: client.dll:0x673a00; guess: name

    DACDefinitionManifests_t m_DefinitionManifests[NUM_DEFINITION_SETS]; // +0x030
    DACManifestSet_t m_PlayerLoadoutManifests;                           // +0x660 str "player loadouts" (client.dll:0x66950c)
    int32_t m_nRemoteDAC;                                                // +0x760
    // src: constructor client.dll:0x667bf0 (stores +0x768..+0x79c one by one); the message fields are copied by
    //      OnClientConnectionStarted. guess: member names; the class goes on after +0x7a0 (not declared yet)
    const CMsgMatchState* m_pMatchState; // +0x768 null; guess: name. The generated class explains every read of client.dll:0x115a338:
                                         //        has bits +0x10, game_state +0x40, round_state +0x44, match_id +0x58 (0x22f840, 0x6cabce, 0x1e13d0)
    bool m_bInDeveloperMode;     // +0x770 message field in_developer_mode
    bool m_bInOfflineMode;       // +0x771 message field in_offline_mode
    bool m_bIsListenServerGame;  // +0x772 message field is_listen_server_game
    bool m_bIsSingleHumanGame;   // +0x773 message field is_single_human_game
    bool m_bUnk774;              // +0x774 false
    bool m_bUnk775;              // +0x775 false
    bool m_bUnk776;              // +0x776 false
    bool m_bInputDirectMode;     // +0x777 false; read by CDACInput (client.dll:0x651250, g_bDacInputDirectMode in client_dac_input.h)
    bool m_bUnk778;              // +0x778 false
    bool m_bUnk779;              // +0x779 true
    int32_t m_nUnk77c;           // +0x77c 0
    int32_t m_nUnk780;           // +0x780 1
    int32_t m_nUnk784;           // +0x784 1 (set to 1 or 2 by client.dll:0x0cb510)
    int32_t m_nUnk788;           // +0x788 0
    int32_t m_nMatchMode;        // +0x78c message field match_mode
    int32_t m_nGameMode;         // +0x790 message field game_mode (g_nClientOverlayPhase in client_ui_format_and_callback_ops.h)
    int32_t m_nUnk794;           // +0x794 zeroed in ctor 0x667d13
    int32_t m_nUnk798;           // +0x798 zeroed in ctor 0x667d13
    int32_t m_nUnk79c;           // +0x79c zeroed in ctor 0x667d1a
    uint64_t m_nUnk7a0;          // +0x7a0
#ifdef PROTOBUF_dac_5fgamemessages_2eproto__INCLUDED
    CMsgGameModeState m_GameModeState;           // +0x7a8 RTTI vtable client.dll:0xdc0508
#else
    CMsgGameModeStateLayout_t m_GameModeState;   // +0x7a8 RTTI CMsgGameModeState (0x28 bytes)
#endif
    CUtlVector<void*> m_vecUnk7d0;               // +0x7d0 ctor 0x667d7c
    CUtlVector<void*> m_vecUnk7e8;               // +0x7e8 ctor 0x667d92
    CUtlVector<void*> m_vecUnk800;               // +0x800 ctor 0x667da6
    CUtlVector<void*> m_vecUnk818;               // +0x818 ctor 0x667dba
    // src: ctor client.dll:0x667dce / 0x667e38; Find = client.dll:0x6ac3b0 (PSTATE_MAP, 260 B)
    CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*> m_mapPublicPlayerStates;     // +0x830
    CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*> m_mapPrevPublicPlayerStates; // +0x888

    // src: RTTI client.dll:0xdc1018 and 0xdb6dd0, constructed at 0x667e78 and 0x667f2e.
#ifdef PROTOBUF_dac_5fgamemessages_2eproto__INCLUDED
    CMsgIndividualPostMatchStats m_IndividualPostMatchStats; // +0x8e0
    CMsgPublicPostMatchStats m_PublicPostMatchStats;         // +0x960
#else
    // Layout mirrors of dac_gamemessages.pb.h for TUs without protobuf headers.
    struct RepeatedMessageLayout {
        void* arena;
        int size, capacity;
        void* rep;
    };
    struct IndividualPostMatchStatsLayout {
        void* vtable;
        void* metadata;
        uint32_t hasBits;
        int cachedSize;
        RepeatedMessageLayout rounds, events;
        void *individualRankUpdate, *duosRankUpdate, *gameModeSettings;
        uint32_t playerSlot, position;
        int gameMode, matchMode, botDifficulty;
        uint32_t underlordID, underlordBuildID;
    } m_IndividualPostMatchStats;
    struct PublicPostMatchStatsLayout {
        void* vtable;
        void* metadata;
        uint32_t hasBits;
        int cachedSize;
        RepeatedMessageLayout players;
        uint64_t matchID;
        uint32_t gameMode;
    } m_PublicPostMatchStats;
#endif

    // src: guess - field names and container element types. Constructor 0x667faf..0x66839f,
    // destructor 0x6684f5..0x668cce. Two triples and a float passed by address at 0x6728d4.
    float m_flUnk9a0;
    int m_nUnk9a4, m_nUnk9a8, m_nUnk9ac, m_nUnk9b0;
    struct FloatTriple { float x, y, z; };
    FloatTriple m_vecUnk9b4, m_vecUnk9c0;
    float m_flUnk9cc, m_flUnk9d0;
    bool m_bUnk9d4;
    CUtlHashMapLarge<int, void*> m_mapUnk9d8;
    CUtlHashMapLarge<int, void*> m_mapUnka30;
    CUtlHashMapLarge<int, void*> m_mapUnka88;
    CUtlHashMapLarge<int, void*> m_mapUnkae0;
    CUtlVector<void*> m_vecUnkb38;
    void* m_pUnkb50;
    bool m_bUnkb58;
    CUtlString m_sUnkb60, m_sUnkb68;
    CUtlStringMap<void*> m_mapUnkb70; // 0x6681e9 symbol table, initial capacity 32
    PlayerSlot_t m_SelectedPlayerSlot; // +0xc08 (client.dll:0x673b60); guess: name
    uint8_t m_nUnkc09;                 // +0xc09
    int m_nUnkc0c, m_nUnkc10;
    uint8_t m_unOpponentPlayerSlot; // +0xc14 guess: name (used in the modes whose state has no opponent_player_slot, client.dll:0x155c2f)
    void *m_pUnkc18, *m_pUnkc20, *m_pUnkc28, *m_pUnkc30;
    uint32_t m_hUnitSpawnGroup; // +0xc38 handle of the spawn group "DAC Units" (client.dll:0x673b31); guess: name
    CUtlVector<void*> m_vecUnkc40;
    CUtlMemory<void*> m_Memoryc58;
    int m_nCountc68;
    void** m_pElementsc70;
    CUtlHashMapLarge<int, void*> m_mapUnkc78;
    CUtlVector<void*> m_vecUnkcd0;
    CUtlHashMapLarge<int, void*> m_mapUnkce8;
    int m_nUnkd40;
    float m_flUnkd44, m_flUnkd48, m_flUnkd4c, m_flUnkd50;
    int m_nUnkd54;
    uint16_t m_nUnkd58;
    uint64_t m_nSequenceNumber; // +0xd60 initially zero, seeded from CMsgPublicPlayerState
};
static_assert(offsetof(CDACClientSimulation, m_DefinitionManifests) == 0x30, "CDACClientSimulation::m_DefinitionManifests");
static_assert(offsetof(CDACClientSimulation, m_PlayerLoadoutManifests) == 0x660, "CDACClientSimulation::m_PlayerLoadoutManifests");
static_assert(offsetof(CDACClientSimulation, m_nRemoteDAC) == 0x760, "CDACClientSimulation::m_nRemoteDAC");
static_assert(offsetof(CDACClientSimulation, m_bInDeveloperMode) == 0x770, "CDACClientSimulation::m_bInDeveloperMode");
static_assert(offsetof(CDACClientSimulation, m_nMatchMode) == 0x78c, "CDACClientSimulation::m_nMatchMode");
static_assert(offsetof(CDACClientSimulation, m_GameModeState) == 0x7a8, "CDACClientSimulation::m_GameModeState");
static_assert(offsetof(CDACClientSimulation, m_mapPublicPlayerStates) == 0x830, "CDACClientSimulation::m_mapPublicPlayerStates");
static_assert(offsetof(CDACClientSimulation, m_mapPrevPublicPlayerStates) == 0x888, "CDACClientSimulation::m_mapPrevPublicPlayerStates");

extern CDACClientSimulation g_DACClientSimulation; // src: client.dll:0x1159bd0 (constructed by 0x035ad0); guess: name
static_assert(offsetof(CDACClientSimulation, m_IndividualPostMatchStats) == 0x8e0, "m_IndividualPostMatchStats offset");
static_assert(offsetof(CDACClientSimulation, m_PublicPostMatchStats) == 0x960, "m_PublicPostMatchStats offset");
static_assert(offsetof(CDACClientSimulation, m_mapUnk9d8) == 0x9d8, "m_mapUnk9d8 offset");
static_assert(offsetof(CDACClientSimulation, m_mapUnkb70) == 0xb70, "m_mapUnkb70 offset");
static_assert(offsetof(CDACClientSimulation, m_mapUnkc78) == 0xc78, "m_mapUnkc78 offset");
static_assert(offsetof(CDACClientSimulation, m_nSequenceNumber) == 0xd60, "m_nSequenceNumber offset");
