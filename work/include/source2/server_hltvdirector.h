#pragma once
// game/server/hltvdirector.h (public Source SDK 2013 names and member order; offsets from server.dll build 552).
// src: RTTI CHLTVDirector (bases CGameEventListener +0x00, IGameSystem +0x10, IHLTVDirector +0x20:
//      deleting destructor server.dll:0x86a260 stores the three vtables and frees 0x3c0 bytes).
// Member evidence: FrameUpdatePostEntityThink server.dll:0x86b1b0 (m_pHLTVServer +0x30, m_fDelay +0x38,
// m_nBroadcastTick +0x3c, m_nNextShotTick +0x60, m_nNextAnalyzeTick +0x68), LevelInitPostEntity server.dll:0x86aeb0
// (m_nNumFixedCameras +0x6c, m_pFixedCameras +0x70 cleared as 0x200 bytes, m_iCameraManIndex +0x380,
// m_EventHistory +0x388), StartRandomShot server.dll:0x86ba90.
// The translation unit work/src/server.dll/0x86acd0_CHLTVDirector.cpp predates this header and keeps its own
// declaration; do not include both.

#include "entityindex.h"
#include "server_entities.h"
#include "gameeventlistener.h"
#include "tier1/utlrbtree.h"

class CBasePlayer;

#define HLTV_MIN_DIRECTOR_DELAY 6  // public SDK name (hltvdirector.h, 10 there); 6.0f in this build (server.dll:0x86b1e3 reads 0xfb635c)
#define HLTV_MAX_DELAY 360         // public SDK name; 360.0f in this build (server.dll:0x86c9ec reads 0xfb64b0)
#define MIN_SHOT_LENGTH 4.0f       // public SDK name
#define MAX_SHOT_LENGTH 6.0f       // public SDK name (8.0f there)
#define MAX_NUM_CAMERAS 64         // public SDK hltvdirector.h; m_pFixedCameras is cleared as 0x200 bytes

class alignas(16) IHLTVDirector {
public:
    virtual ~IHLTVDirector() {}
    virtual void SendVersionInfo(); // server.dll:0x86acd0
};
static_assert(sizeof(IHLTVDirector) == 0x10, "IHLTVDirector size");

// public SDK hltvdirector.h; m_nSequence is new in this build
class CHLTVGameEvent {
public:
    int m_Tick;          // +0x00 (server.dll:0x86bfef)
    int m_Priority;      // +0x04
    int m_nSequence;     // +0x08 guess: name; FireGameEvent (server.dll:0x86a480) counts the events up here
    IGameEvent* m_Event; // +0x10 (server.dll:0x86a39e)
};
static_assert(sizeof(CHLTVGameEvent) == 0x18, "CHLTVGameEvent size");

// CUtlRBTree<CHLTVGameEvent> in the public SDK; the destructor is server.dll:0x2d8e00.
struct CHLTVEventHistory : public CUtlRBTree<CHLTVGameEvent, int, bool (*)(const CHLTVGameEvent&, const CHLTVGameEvent&)> { // guess: name
    ~CHLTVEventHistory();
};
static_assert(sizeof(CHLTVEventHistory) == 0x30, "CHLTVEventHistory size");

class IHLTVDirectorOwned { // guess: name; only the destructor (slot 0) is known
public:
    virtual ~IHLTVDirectorOwned() = 0;
};

class CHLTVDirector : public CGameEventListener, public IGameSystem, public IHLTVDirector {
public:
    virtual ~CHLTVDirector() override;
    virtual void FireGameEvent(IGameEvent* event) override;
    // Own virtuals, public SDK order (primary vtable slots 2..12).
    virtual char* GetFixedCameraEntityName();     // slot 2 (+0x10)
    virtual void StartNewShot();                  // slot 3 (+0x18)
    virtual void StartRandomShot();               // slot 4 (+0x20)
    virtual void StartDelayMessage();             // slot 5 (+0x28)
    virtual void StartBestFixedCameraShot(bool bForce); // slot 6 (+0x30)
    virtual void StartBestPlayerCameraShot();     // slot 7 (+0x38)
    virtual void StartFixedCameraShot(int iCamera, int iTarget); // slot 8 (+0x40)
    virtual void StartChaseCameraShot(CEntityIndex iTarget1, CEntityIndex iTarget2, int distance, int phi, int theta, bool bInEye); // slot 9 (+0x48); index objects by value: the temporaries in CreateShotFromEvent (0x86bb20)
    virtual void UpdateSettings();                // slot 10 (+0x50)
    virtual void AnalyzePlayers();                // slot 11 (+0x58)
    virtual void AnalyzeCameras();                // slot 12 (+0x60)
    virtual bool StartCameraManShot();            // slot 13 (+0x68): 0x86c620
    virtual void StartInstantBroadcastShot();     // slot 14 (+0x70): 0x86c7a0
    virtual void FinishCameraManShot();           // slot 15 (+0x78): 0x86c440
    virtual void BuildActivePlayerList();         // slot 16 (+0x80): 0x86d470
    virtual CHLTVGameEvent* FindBestGameEvent();  // slot 17 (+0x88): 0x86cc80
    virtual void CreateShotFromEvent(CHLTVGameEvent* event); // slot 18 (+0x90): 0x86bb20
    virtual void OnEventInserted(const CHLTVGameEvent& event); // slot 19 (+0x98): FireGameEvent passes the new entry, empty body 0x95180; guess: name

    // IGameSystem overrides (IGameSystem vtable at +0x10). The slots keep the placeholder spelling of
    // entity_common.h: slot 15 = the public SDK LevelInitPostEntity body (server.dll:0x86aeb0), slot 25 = the public
    // SDK FrameUpdatePostEntityThink body (server.dll:0x86b1b0).
    void Shutdown() override; // slot 2, server.dll:0x86a310
    void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override;
    void v25() override;

    void SendVersionInfo() override;

    // public SDK names
    int FindFirstEvent(int tick);           // server.dll:0x86bfb0
    void RemoveEventsFromHistory(int tick); // server.dll:0x86bdb0, expanded in 0x86a310

    // Sends one event to one server; without a server it goes to m_pHLTVServer. guess: name and the type of pServer
    void BroadcastEvent(IGameEvent* event, void* pServer = nullptr); // server.dll:0x86aa20

    // +0x28: guess: eight bytes between the IHLTVDirector vtable (+0x20; the base is 16-aligned on Windows and on
    // mac552, work/cal/g6/vmi_server.tsv) and m_pHLTVServer; no reader found (nothing addresses +0x28 of the static
    // instance server.dll:0x11f8f50).
    void* m_pReserved28;
    void* m_pHLTVServer;        // +0x30 IHLTVServer* (tv_msg server.dll:0x86e22e tests it on the static instance)
    float m_fDelay;             // +0x38
    int m_nBroadcastTick;       // +0x3c
    int m_iPVSEntity;           // +0x40
    Vector m_vPVSOrigin;        // +0x44
    int m_iCameraMan;           // +0x50
    CBasePlayer* m_pHLTVClient; // +0x58
    int m_nNextShotTick;        // +0x60
    int m_iLastPlayer;          // +0x64
    int m_nNextAnalyzeTick;     // +0x68
    int m_nNumFixedCameras;     // +0x6c
    CBaseEntity* m_pFixedCameras[MAX_NUM_CAMERAS]; // +0x70..+0x270
    int m_nNumActivePlayer;     // +0x270
    CBasePlayer* m_pActivePlayers[33]; // +0x278..+0x380 (this build's player limit + 1)
    int m_iCameraManIndex;      // +0x380
    int m_nNextEventSequence;   // +0x384 guess: name; counted up by FireGameEvent, cleared by Shutdown (server.dll:0x86a467)
    CHLTVEventHistory m_EventHistory; // +0x388..+0x3b8
    IHLTVDirectorOwned* m_pOwned; // +0x3b8 guess: name; deleted by Shutdown (server.dll:0x86a33b)
};
static_assert(offsetof(CHLTVDirector, m_pHLTVServer) == 0x30, "CHLTVDirector::m_pHLTVServer");
static_assert(offsetof(CHLTVDirector, m_nBroadcastTick) == 0x3c, "CHLTVDirector::m_nBroadcastTick");
static_assert(offsetof(CHLTVDirector, m_nNextShotTick) == 0x60, "CHLTVDirector::m_nNextShotTick");
static_assert(offsetof(CHLTVDirector, m_nNextAnalyzeTick) == 0x68, "CHLTVDirector::m_nNextAnalyzeTick");
static_assert(offsetof(CHLTVDirector, m_pFixedCameras) == 0x70, "CHLTVDirector::m_pFixedCameras");
static_assert(offsetof(CHLTVDirector, m_iCameraManIndex) == 0x380, "CHLTVDirector::m_iCameraManIndex");
static_assert(offsetof(CHLTVDirector, m_EventHistory) == 0x388, "CHLTVDirector::m_EventHistory");
static_assert(sizeof(CHLTVDirector) == 0x3c0, "CHLTVDirector size");
