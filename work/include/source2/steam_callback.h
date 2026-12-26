#pragma once
// src: public Steamworks SDK steam/steam_api_common.h, steam_api_internal.h (CCallbackBase, CCallbackImpl, CCallback),
//      isteamclient.h, isteamuser.h, isteamgameserver.h (order of the virtual functions), isteamgamecoordinator.h;
//      imp:steam_api64.dll!SteamAPI_RegisterCallback, SteamAPI_UnregisterCallback;
//      RTTI .?AV?$CCallback@VCGCClient@GCSDK@@USteamServersDisconnected_t@@$0A@@@ (vtable server.dll:0xc6f970).
#include <stddef.h>
#include <stdint.h>

class CCallbackBase;
extern "C" __declspec(dllimport) void __cdecl SteamAPI_RegisterCallback(CCallbackBase* pCallback, int iCallback);
extern "C" __declspec(dllimport) void __cdecl SteamAPI_UnregisterCallback(CCallbackBase* pCallback);
extern "C" __declspec(dllimport) void __cdecl SteamAPI_RegisterCallResult(CCallbackBase* pCallback, uint64_t hAPICall);
extern "C" __declspec(dllimport) void __cdecl SteamAPI_UnregisterCallResult(CCallbackBase* pCallback, uint64_t hAPICall);

class CCallbackBase {
public:
    CCallbackBase() { m_nCallbackFlags = 0; m_iCallback = 0; }
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall) = 0;
    virtual int GetCallbackSizeBytes() = 0;

protected:
    enum { k_ECallbackFlagsRegistered = 0x01, k_ECallbackFlagsGameServer = 0x02 };
    uint8_t m_nCallbackFlags; // +0x08
    int m_iCallback;          // +0x0c
};

template <int sizeof_P>
class CCallbackImpl : protected CCallbackBase {
public:
    virtual ~CCallbackImpl() {
        if (m_nCallbackFlags & k_ECallbackFlagsRegistered) {
            SteamAPI_UnregisterCallback(this);
        }
    }
    void SetGameserverFlag() { m_nCallbackFlags |= k_ECallbackFlagsGameServer; }

protected:
    void Run(void* pvParam) override = 0;
    void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall) override { Run(pvParam); }
    int GetCallbackSizeBytes() override { return sizeof_P; }
};

// No destructor of its own, as in the public Steamworks SDK with interface SteamClient020 (steam_api_common.h; the text of an
// older SDK had one): server.dll:0x961d0 calls SteamAPI_UnregisterCallback once per callback member.
template <class T, class P, bool bGameserver = false>
class CCallback : public CCallbackImpl<sizeof(P)> {
public:
    typedef void (T::*func_t)(P*);

    CCallback(T* pObj, func_t func) : m_pObj(nullptr), m_Func(nullptr) {
        if (bGameserver) {
            this->SetGameserverFlag();
        }
        Register(pObj, func);
    }

    void Register(T* pObj, func_t func) {
        if (!pObj || !func) {
            return;
        }
        if (this->m_nCallbackFlags & CCallbackBase::k_ECallbackFlagsRegistered) {
            Unregister();
        }
        m_pObj = pObj;
        m_Func = func;
        SteamAPI_RegisterCallback(this, P::k_iCallback);
    }
    void Unregister() { SteamAPI_UnregisterCallback(this); }

protected:
    void Run(void* pvParam) override { (m_pObj->*m_Func)((P*)pvParam); }

    T* m_pObj;     // +0x10
    func_t m_Func; // +0x18
};

// public steam_api_internal.h; Set client.dll:0x316e88, Run client.dll:0x316f20 and 0x316f40
template <class T, class P>
class CCallResult : private CCallbackBase {
public:
    typedef void (T::*func_t)(P*, bool);

    CCallResult() {
        m_hAPICall = 0;
        m_pObj = nullptr;
        m_Func = nullptr;
        m_iCallback = P::k_iCallback;
    }
    ~CCallResult() { Cancel(); }

    void Set(uint64_t hAPICall, T* p, func_t func) {
        if (m_hAPICall)
            SteamAPI_UnregisterCallResult(this, m_hAPICall);
        m_hAPICall = hAPICall;
        m_pObj = p;
        m_Func = func;
        if (hAPICall)
            SteamAPI_RegisterCallResult(this, hAPICall);
    }
    bool IsActive() const { return m_hAPICall != 0; } // expanded in client.dll:0x314b48
    void Cancel() {
        if (m_hAPICall != 0) {
            SteamAPI_UnregisterCallResult(this, m_hAPICall);
            m_hAPICall = 0;
        }
    }

private:
    void Run(void* pvParam) override {
        m_hAPICall = 0;
        (m_pObj->*m_Func)((P*)pvParam, false);
    }
    void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall) override {
        if (hSteamAPICall == m_hAPICall) {
            m_hAPICall = 0;
            (m_pObj->*m_Func)((P*)pvParam, bIOFailure);
        }
    }
    int GetCallbackSizeBytes() override { return sizeof(P); }

    uint64_t m_hAPICall; // +0x10
    T* m_pObj;           // +0x18
    func_t m_Func;       // +0x20
};

// steam/isteamfriends.h (k_iSteamFriendsCallbacks = 300)
struct GameOverlayActivated_t {
    enum { k_iCallback = 331 };
    uint8_t m_bActive; // +0x00
};
// steam/isteamuser.h (k_iSteamUserCallbacks = 100)
struct SteamServersConnected_t {
    enum { k_iCallback = 101 };
};
struct SteamServerConnectFailure_t {
    enum { k_iCallback = 102 };
    uint32_t m_eResult;    // +0x00
    bool m_bStillRetrying; // +0x04
};
struct SteamServersDisconnected_t {
    enum { k_iCallback = 103 };
    uint32_t m_eResult; // +0x00
};
// steam/isteamgamecoordinator.h (k_iSteamGameCoordinatorCallbacks = 1700)
struct GCMessageAvailable_t {
    enum { k_iCallback = 1701 };
    uint32_t m_nMessageSize; // +0x00
};

typedef int32_t HSteamPipe;
typedef int32_t HSteamUser;

class ISteamUser { // "SteamUser023"
public:
    virtual HSteamUser GetHSteamUser() = 0;
    virtual bool BLoggedOn() = 0; // slot 1
};

class ISteamGameServer { // "SteamGameServer014"
public:
    virtual bool InitGameServer(uint32_t unIP, uint16_t usGamePort, uint16_t usQueryPort, uint32_t unFlags, uint32_t nGameAppId, const char* pchVersionString) = 0;
    virtual void SetProduct(const char* pszProduct) = 0;
    virtual void SetGameDescription(const char* pszGameDescription) = 0;
    virtual void SetModDir(const char* pszModDir) = 0;
    virtual void SetDedicatedServer(bool bDedicated) = 0;
    virtual void LogOn(const char* pszToken) = 0;
    virtual void LogOnAnonymous() = 0;
    virtual void LogOff() = 0;
    virtual bool BLoggedOn() = 0; // slot 8
};

class ISteamClient {
public:
    virtual HSteamPipe CreateSteamPipe() = 0;
    virtual bool BReleaseSteamPipe(HSteamPipe hSteamPipe) = 0;
    virtual HSteamUser ConnectToGlobalUser(HSteamPipe hSteamPipe) = 0;
    virtual HSteamUser CreateLocalUser(HSteamPipe* phSteamPipe, int eAccountType) = 0;
    virtual void ReleaseUser(HSteamPipe hSteamPipe, HSteamUser hUser) = 0;
    virtual ISteamUser* GetISteamUser(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;             // slot 5
    virtual ISteamGameServer* GetISteamGameServer(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0; // slot 6
    virtual void SetLocalIPBinding(const void* pLocalIP, uint16_t usPort) = 0;
    virtual void* GetISteamFriends(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;
    virtual void* GetISteamUtils(HSteamPipe hSteamPipe, const char* pchVersion) = 0;
    virtual void* GetISteamMatchmaking(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;
    virtual void* GetISteamMatchmakingServers(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0;
    virtual void* GetISteamGenericInterface(HSteamUser hSteamUser, HSteamPipe hSteamPipe, const char* pchVersion) = 0; // slot 12
};
