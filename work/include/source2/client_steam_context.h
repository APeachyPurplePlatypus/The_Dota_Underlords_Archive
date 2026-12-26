#pragma once
// src: RTTI CClientSteamContext; public SDK clientsteamcontext.h and steam_api.h. The global is built by client.dll:0x0618e0.
#include <stdint.h>
#include <string.h>

extern "C" {
__declspec(dllimport) void SteamAPI_RegisterCallback(void* pCallback, int iCallback);
int atexit(void(__cdecl* func)(void));
}

struct SteamServersDisconnected_t {
    enum { k_iCallback = 103 };
    int m_eResult;
};

struct SteamServerConnectFailure_t {
    enum { k_iCallback = 102 };
    int m_eResult;
    bool m_bStillRetrying;
};

struct SteamServersConnected_t {
    enum { k_iCallback = 101 };
};

class CCallbackBase {
public:
    CCallbackBase() : m_nCallbackFlags(0), m_iCallback(0) {}
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall) = 0;
    virtual int GetCallbackSizeBytes() = 0;

protected:
    uint8_t m_nCallbackFlags;
    int m_iCallback;
};

template <class T, class P, bool bGameserver = false>
class CCallback : public CCallbackBase {
public:
    typedef void (T::*func_t)(P*);

    CCallback(T* pObj, func_t func) : m_pObj(pObj), m_Func(func) {
        SteamAPI_RegisterCallback(this, P::k_iCallback);
    }

    virtual void Run(void* pvParam) override { (m_pObj->*m_Func)(static_cast<P*>(pvParam)); }
    virtual void Run(void* pvParam, bool, uint64_t) override { (m_pObj->*m_Func)(static_cast<P*>(pvParam)); }
    virtual int GetCallbackSizeBytes() override { return sizeof(P); }

private:
    T* m_pObj;
    func_t m_Func;
};

#pragma pack(push, 1)
struct CSteamIDPacked {
    uint32_t m_unAccountID;
    uint32_t m_unAccountInstance : 20;
    uint32_t m_EAccountType : 4;
    uint32_t m_EUniverse : 8;

    CSteamIDPacked() {
        m_unAccountID = 0;
        m_EAccountType = 0;
        m_EUniverse = 0;
        m_unAccountInstance = 0;
    }
};
#pragma pack(pop)

struct SteamCallbackObserverList {
    int32_t m_nSize;
    int32_t m_nAlloc;
    void* m_pMemory;
    int32_t m_nGrowSize;

    SteamCallbackObserverList() : m_nSize(0), m_pMemory(nullptr), m_nAlloc(0) {}
};

class CClientSteamContext {
public:
    CClientSteamContext();
    ~CClientSteamContext();

    void Shutdown() // public SDK clientsteamcontext.cpp; expanded in client.dll:0x81b844
    {
        if (!m_bActive) {
            return;
        }
        m_bActive = false;
        m_bLoggedOn = false;
        Clear();
    }
    void Clear() { memset(m_pSteamInterfaces, 0, sizeof(m_pSteamInterfaces)); } // CSteamAPIContext::Clear

    void OnSteamServersDisconnected(SteamServersDisconnected_t* pInfo);
    void OnSteamServerConnectFailure(SteamServerConnectFailure_t* pInfo);
    void OnSteamServersConnected(SteamServersConnected_t* pInfo);

    void* m_pSteamInterfaces[0x17]; // +0x00 .. +0xb8
    CCallback<CClientSteamContext, SteamServersDisconnected_t> m_cbServersDisconnected;   // +0xb8 (0x10c9dc8)
    CCallback<CClientSteamContext, SteamServerConnectFailure_t> m_cbServerConnectFailure; // +0xd8 (0x10c9de8)
    CCallback<CClientSteamContext, SteamServersConnected_t> m_cbServersConnected;         // +0xf8 (0x10c9e08)
    bool m_bActive;                 // +0x118 (0x10c9e28)
    bool m_bLoggedOn;               // +0x119 (0x10c9e29)
    uint8_t m_nState11A;            // +0x11a (0x10c9e2a)
    CSteamIDPacked m_LoggedOnID;    // +0x11b (0x10c9e2b)
    uint8_t m_nAlign123[5];         // +0x123
    int32_t m_nUniverseCached;      // +0x128 (0x10c9e38)
    int32_t m_nReserved12C;         // +0x12c
    int32_t m_nObserverCount;       // +0x130 (0x10c9e40)
    int32_t m_nReserved134;         // +0x134
    void* m_pObservers;             // +0x138 (0x10c9e48)
    void* m_pObserverAlloc;         // +0x140 (0x10c9e50)
};

extern CClientSteamContext g_ClientSteamContext; // src: client.dll:0x10c9d10
