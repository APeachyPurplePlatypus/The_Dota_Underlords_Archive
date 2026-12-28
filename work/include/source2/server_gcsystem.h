#pragma once
// src: RTTI (.?AVCDACServerGCSystem@@, .?AVCGCClientSystem@@, .?AVISharedObjectListener@GCSDK@@,
//      .?AVCGameEventListener@@, .?AVIServerGCLobby@@ in server.dll, COL 0xffede0);
//      str (`"SOCacheSubscribed owner = %s event=%d\n"`,
//           `"SOCacheUnsubscribed owner = %s event=%d\n"`,
//           `"SOCacheUnsubsribe called for the active lobby"`,
//           `"QuitServer called for reason \"%s\"\n"`,
//           `"QuitServer() executing \"quit\"\n"`, `"quit\n"`,
//           `"QuitServer() executing \"disconnect\"\n"`, `"disconnect\n"`,
//           `"QuitServer() called while already terminating\n"`);
//      imp:tier0.dll!Msg, imp:tier0.dll!Warning;
//      reads gc_client_system.h, gameeventmanager.h & server_entities.h read-only.
// Standalone Source 2 server CDACServerGCSystem header (zero ODR with gc_client_system.h).

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "engine_server_gc.h"
#include "gameeventmanager.h"
#include "gc_client_system.h"
#include "gcsdk_shared_object_listener.h"
#include "steamclientpublic.h"
#include "tier1/utlstring.h"

extern "C" {
__declspec(dllimport) void Msg(const char* pMsg, ...);
__declspec(dllimport) void Warning(const char* pMsg, ...);
__declspec(dllimport) void RegisterAssertionFailureListener(void* pListener);
__declspec(dllimport) void UnregisterAssertionFailureListener(void* pListener);
__declspec(dllimport) void RegisterMobileEventListener(IMobileEventListener* pListener);
__declspec(dllimport) void UnregisterMobileEventListener(IMobileEventListener* pListener);
}

class CDACGameAssertListener; // RTTI .?AVCDACGameAssertListener@@ (vtable server.dll:0xccf030)
extern CDACGameAssertListener g_DACGameAssertListener; // src: server.dll:0x11ef220 guess: name
extern bool g_bDACGameAssertListenerRegistered;        // src: server.dll:0x1270310 guess: name

struct CGCServerSteamID {
    union {
        struct {
            uint32_t m_unAccountID;           // +0x00
            uint32_t m_unAccountInstance : 20;// +0x04 bits 0..19
            uint32_t m_EAccountType : 4;      // +0x04 bits 20..23
            uint32_t m_EUniverse : 8;         // +0x04 bits 24..31
        } m_comp;
        uint64_t m_unAll64Bits;               // +0x00..+0x08
    };
    uint32_t m_nAccountFlags;                 // +0x08
    uint32_t m_nAccountExtra;                 // +0x0c
};
static_assert(sizeof(CGCServerSteamID) == 0x10, "CGCServerSteamID size");

struct CGCLobbyOwnerRecord {
    ~CGCLobbyOwnerRecord(); // src: server.dll:0x31bea0

    uint64_t m_aReserved00[3]; // +0x00..+0x18
    uint64_t m_nSteamID64;     // +0x18
    uint32_t m_nOwnerExtra;    // +0x20
    uint32_t m_aRest[79];      // +0x24..+0x160
};
static_assert(offsetof(CGCLobbyOwnerRecord, m_nSteamID64) == 0x18, "CGCLobbyOwnerRecord::m_nSteamID64");
static_assert(offsetof(CGCLobbyOwnerRecord, m_nOwnerExtra) == 0x20, "CGCLobbyOwnerRecord::m_nOwnerExtra");
static_assert(sizeof(CGCLobbyOwnerRecord) == 0x160, "CGCLobbyOwnerRecord size");

bool Server_IsGCOfflineMode(); // src: server.dll:0xbfefc0

struct CGCServerLogPath {
    void Purge(); // src: server.dll:0xbdce80
    const char* m_pString;
};

void Server_RemoveGCLogFile(const char* pszPath);                       // src: server.dll:0xc18ec8
const char* Server_RenderSteamID(char* pBuf, CGCServerSteamID steamID); // src: server.dll:0xb51f00

// src: guess - server.dll:0xb51f00 formats the shared object owner for logging
const char* Server_RenderSOID(char* buffer, GCSDK::CSOID owner);

// ---- Server GCSDK::CGCClient body (+0x38..+0x3d8) after CGCClientCore (+0x30) ----
struct CGCClientJobMgrStorage {
    CUtlRBTreeRaw m_mapJobs;          // +0x00..+0x28
    CUtlRBTreeRaw m_mapJobsByTime;    // +0x28..+0x50
    CUtlRBTreeRaw m_mapJobsByFrame;   // +0x50..+0x78
    CUtlVectorRaw m_vecMsgHandlers;   // +0x78..+0x90
    uint64_t m_aJobMgrFields[82];     // +0x90..+0x320
};
static_assert(sizeof(CGCClientJobMgrStorage) == 0x320, "CGCClientJobMgrStorage size");

class CGCClientSystemServer : public CGCClientSystem {
public:
    void* m_pSteamGameCoordinator;      // +0x38
    CUtlMemoryRaw m_memRecvBuffer;      // +0x40..+0x50
    CUtlRBTreeRaw m_mapSOCaches;        // +0x50..+0x78
    CUtlRBTreeRaw m_mapSharedObjTypes;  // +0x78..+0xa0
    CUtlVectorRaw m_vecSOListeners;     // +0xa0..+0xb8
    CGCClientJobMgrStorage m_JobMgr;    // +0xb8..+0x3d8
};
static_assert(sizeof(CGCClientSystemServer) == 0x3d8, "CGCClientSystemServer size");

class CGCServerGameEventListener : public IGameEventListener2 {
public:
    // src: public SDK GameEventListener.h CGameEventListener::ListenForGameEvent; here the listener number is returned
    int ListenForGameEvent(const char* pszName) {
        IGameEventManager2* pGameEventManager = g_pGameEventManager;
        m_bRegisteredForEvents = true;
        return pGameEventManager->AddListener(this, pszName, true);
    }

    // src: public SDK GameEventListener.h CGameEventListener::StopListeningForAllEvents
    void StopListeningForAllEvents() {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManager) {
                g_pGameEventManager->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }

    bool m_bRegisteredForEvents; // +0x08
};
static_assert(sizeof(CGCServerGameEventListener) == 0x10, "CGCServerGameEventListener size");

class IServerGCLobby {
public:
    virtual void LobbySlot0();
};

// ---- CDACServerGCSystem (RTTI COL 0xffede0: CGCClientSystem +0x00, IMobileEventListener +0x10,
//      GCSDK::ISharedObjectListener +0x3d8, CGameEventListener +0x3e0, IServerGCLobby +0x3f0) ----
class CDACServerGCSystem
    : public CGCClientSystemServer
    , public GCSDK::ISharedObjectListener
    , public CGCServerGameEventListener
    , public IServerGCLobby {
public:
    void Shutdown(); // server.dll:0x31c0f0 (156 B, vtable 0xde7308 slot 2)
    bool Init();              // server.dll:0x31c000 (vtable 0xde7308 slot 0)
    void PreInitGCClient() override;  // server.dll:0x31c190 (slot 42)
    void PostInitGCClient() override; // server.dll:0x31c2c0 (slot 43)
    void ScheduleQuit(int nSeconds, int nRandomRange, const char* pszReason); // guess: name; expanded at server.dll:0x31c096 and 0x31df1c
    void QuitServer(const char* pszReason); // server.dll:0x31d270, name: str "QuitServer called for reason \"%s\"\n"
    // A lobby object of one of the three kinds arrived; the other two are null. guess: name
    void OnLobbyCreated(GCSDK::CSOID owner, const GCSDK::CSharedObject* pLobby, const GCSDK::CSharedObject* pStaticLobby,
                        const GCSDK::CSharedObject* pDynamicLobby); // server.dll:0x31d9e0
    void SOCreated(GCSDK::CSOID owner, const GCSDK::CSharedObject* pObject, int32_t eEvent) override;   // server.dll:0x31d350
    void SOUpdated(GCSDK::CSOID owner, const GCSDK::CSharedObject* pObject, int32_t eEvent) override;   // server.dll:0x31d470
    void SODestroyed(GCSDK::CSOID owner, const GCSDK::CSharedObject* pObject, int32_t eEvent) override; // server.dll:0x31d610
    // src: guess - server.dll:0x31e060 dispatches shared object changes by type and operation
    void OnSharedObjectChanged(GCSDK::CSOID owner, const GCSDK::CSharedObject* pObject, int32_t operation);
    void SOCacheSubscribed(GCSDK::CSOID owner, int32_t eEvent) override;   // server.dll:0x31d6c0 (63 B)
    void SOCacheUnsubscribed(GCSDK::CSOID owner, int32_t eEvent) override; // server.dll:0x31d700 (322 B)

    int32_t m_nReserved3f8;               // +0x3f8
    uint32_t m_rtRestart;                 // +0x3fc guess: name; two to three days after Init
    uint32_t m_rtQuit;                    // +0x400 guess: name; when to quit without a GC, 0 for never (server.dll:0x31c0a7)
    CUtlString m_strQuitReason;           // +0x408 guess: name
    int32_t m_eServerState;               // +0x410 (ISharedObjectListener+0x38)
    uint64_t m_ulReserved418;             // +0x418
    CSteamID m_steamIDServer;             // +0x420 guess: name; the id of this game server (server.dll:0x31c2e4)
    uint64_t m_ulReserved428;             // +0x428
    CGCLobbyOwnerRecord* m_pActiveLobby;  // +0x430 (ISharedObjectListener+0x58)
    uint64_t m_ulReserved438;             // +0x438
    int32_t m_nItemSchemaListener;        // +0x440 guess: name; result of the "item_schema_initialized" registration
};
static_assert(offsetof(CDACServerGCSystem, m_eServerState) == 0x410, "CDACServerGCSystem::m_eServerState");
static_assert(offsetof(CDACServerGCSystem, m_strQuitReason) == 0x408, "CDACServerGCSystem::m_strQuitReason");
static_assert(offsetof(CDACServerGCSystem, m_nItemSchemaListener) == 0x440, "CDACServerGCSystem::m_nItemSchemaListener");
static_assert(offsetof(CDACServerGCSystem, m_pActiveLobby) == 0x430, "CDACServerGCSystem::m_pActiveLobby");

extern CGCServerLogPath g_GCServerLogPath; // src: server.dll:0x11eff58
