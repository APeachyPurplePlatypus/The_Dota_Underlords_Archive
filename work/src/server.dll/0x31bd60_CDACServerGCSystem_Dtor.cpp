// src: RTTI (.?AVCDACServerGCSystem@@, .?AVCGCClientSystem@@, .?AVISharedObjectListener@GCSDK@@,
//            .?AVCGameEventListener@@, .?AVIGameEventListener2@@, .?AVIServerGCLobby@@,
//            .?AVIMobileEventListener@@, .?AVIGameSystem@@, .?AV?$CCallbackImpl@$00@@ in server.dll);
//      imp:steam_api64.dll!SteamAPI_UnregisterCallback (0xc4c3a8);
//      imp:tier0.dll!UnregisterMobileEventListener (0xc4c5f8).
// Reconstructed Source 2 CDACServerGCSystem destructor (server.dll:0x31bd60, 319 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) void __cdecl SteamAPI_UnregisterCallback(void* pCallback);
__declspec(dllimport) void __cdecl UnregisterMobileEventListener(void* pListener);
}

struct CGCLobbyOwnerRecord {
    ~CGCLobbyOwnerRecord(); // src: server.dll:0x31bea0
    uint8_t m_Data[0x160];  // RULE-EXCEPTION: filler-member, opaque lobby record sizeof 0x160
};

struct CUtlStringSimple {
    ~CUtlStringSimple() {
        if (m_pString) {
            Purge(); // src: server.dll:0xbdd1b0
        }
    }
    void Purge();

    char* m_pString; // +0x00
};

class IGameSystem {
public:
    virtual ~IGameSystem() {}

    const char* m_pName; // +0x08
};
static_assert(sizeof(IGameSystem) == 0x10, "IGameSystem size");

class IMobileEventListener {
public:
    virtual ~IMobileEventListener() {
        if (m_bRegistered) {
            UnregisterMobileEventListener(this);
        }
    }

    uint64_t m_nReserved08; // +0x08
    bool m_bRegistered;     // +0x10
};
static_assert(sizeof(IMobileEventListener) == 0x18, "IMobileEventListener size");

class IGameEventManager2 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void RemoveListener(void* pListener); // slot 5 (+0x28)
};

extern IGameEventManager2* g_pGameEventManager; // src: server.dll:0x12b3870

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class CGameEventListener : public IGameEventListener2 {
public:
    virtual ~CGameEventListener() {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManager) {
                g_pGameEventManager->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }

    bool m_bRegisteredForEvents; // +0x08
};
static_assert(sizeof(CGameEventListener) == 0x10, "CGameEventListener size");

template <int N>
class CCallbackImpl {
public:
    virtual ~CCallbackImpl() {
        if (m_nCallbackFlags & 1) {
            SteamAPI_UnregisterCallback(this);
        }
    }

    uint8_t m_nCallbackFlags; // +0x08
    int32_t m_iCallback;      // +0x0c
};
static_assert(sizeof(CCallbackImpl<1>) == 0x10, "CCallbackImpl<1> size");

struct CGCClientBody {
    ~CGCClientBody();       // src: server.dll:0xb42940
    uint64_t m_aFields[76]; // +0x00..+0x260
};
static_assert(sizeof(CGCClientBody) == 0x260, "CGCClientBody size");

struct CGCClientSystemTail {
    uint64_t m_aFields[46]; // +0x00..+0x170
};

class CGCClientSystem : public IGameSystem, public IMobileEventListener {
public:
    virtual ~CGCClientSystem() {}

    uint64_t m_aPre[1];           // +0x28..+0x30
    CGCClientBody m_GCClient;     // +0x30..+0x290
    uint64_t m_aMid[36];          // +0x290..+0x3b0
    CCallbackImpl<1> m_Callback;  // +0x3b0..+0x3c0
    uint64_t m_aPost[3];          // +0x3c0..+0x3d8
};
static_assert(offsetof(CGCClientSystem, m_GCClient) == 0x30, "m_GCClient");
static_assert(offsetof(CGCClientSystem, m_Callback) == 0x3b0, "m_Callback");
static_assert(sizeof(CGCClientSystem) == 0x3d8, "CGCClientSystem size");

namespace GCSDK {
class ISharedObjectListener {
public:
    virtual void SOListenerSlot0();
};
} // namespace GCSDK

class IServerGCLobby {
public:
    virtual void LobbySlot0();
};

class CDACServerGCSystem
    : public CGCClientSystem
    , public GCSDK::ISharedObjectListener
    , public CGameEventListener
    , public IServerGCLobby {
public:
    virtual ~CDACServerGCSystem();

    void* m_pLobbySession;               // +0x3f8
    void* m_pMatchContext;               // +0x400
    CUtlStringSimple m_sLogPath;         // +0x408
    int32_t m_eServerState;              // +0x410
    uint64_t m_aLobbyBindings[3];        // +0x418..+0x430
    CGCLobbyOwnerRecord* m_pActiveLobby; // +0x430
};
static_assert(offsetof(CDACServerGCSystem, m_sLogPath) == 0x408, "m_sLogPath");
static_assert(offsetof(CDACServerGCSystem, m_pActiveLobby) == 0x430, "m_pActiveLobby");

extern CDACServerGCSystem* g_pDACServerGCSystem; // src: server.dll:0x12bdac8

// server.dll:0x31bd60 (319 B)
CDACServerGCSystem::~CDACServerGCSystem() {
    CGCLobbyOwnerRecord* pLobby = m_pActiveLobby;
    g_pDACServerGCSystem = nullptr;
    delete pLobby;
}
