// src: RTTI (.?AV?$CCallback@VCSteamUnifiedMessageDispatcher@@USteamUnifiedMessagesSendMethodResult_t@@$0A@@@ @ client.dll:0x1248c0)
//      imp:steam_api64.dll!SteamAPI_RegisterCallback, imp:steam_api64.dll!SteamAPI_UnregisterCallback
//      client.dll:0x061e30 (66 B) - dynamic initializer for g_SteamUnifiedMessageDispatcher (client.dll:0x10c9f00)
//      client.dll:0xc86640 (165 B) - atexit destructor for g_SteamUnifiedMessageDispatcher

#include <stdint.h>
#include "source2/tier1/utlvector.h"

extern "C" {
__declspec(dllimport) void SteamAPI_RegisterCallback(void* pCallback, int iCallback);
__declspec(dllimport) void SteamAPI_UnregisterCallback(void* pCallback);
}

struct SteamUnifiedMessagesSendMethodResult_t {
    enum { k_iCallback = 2501 }; // 0x9c5
};

class CCallbackBase {
public:
    CCallbackBase() : m_nCallbackFlags(0), m_iCallback(0) {}
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall) = 0;
    virtual int GetCallbackSizeBytes() = 0;

protected:
    enum { k_ECallbackFlagsRegistered = 0x01 };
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

    ~CCallback() {
        if (m_nCallbackFlags & k_ECallbackFlagsRegistered) {
            SteamAPI_UnregisterCallback(this);
        }
    }

    virtual void Run(void* pvParam) override { (m_pObj->*m_Func)(static_cast<P*>(pvParam)); }
    virtual void Run(void* pvParam, bool, uint64_t) override { (m_pObj->*m_Func)(static_cast<P*>(pvParam)); }
    virtual int GetCallbackSizeBytes() override { return sizeof(P); }

private:
    T* m_pObj;
    func_t m_Func;
};

struct PendingUnifiedMessageCall_t { // src: guess - stride 0x10 in client.dll:0x9796c9
    uint32_t m_nRefCount; // +0x00
    uint32_t m_nFlags;    // +0x04
    uint64_t m_hHandle;   // +0x08
};

class CSteamUnifiedMessageDispatcher {
public:
    CSteamUnifiedMessageDispatcher();
    ~CSteamUnifiedMessageDispatcher() = default;

    void OnSendMethodResult(SteamUnifiedMessagesSendMethodResult_t* pResult);

    CCallback<CSteamUnifiedMessageDispatcher, SteamUnifiedMessagesSendMethodResult_t> m_cbSendMethodResult; // +0x00
    CUtlVector<PendingUnifiedMessageCall_t> m_vecPendingCalls;                                                // +0x20
    int32_t m_nNextHandle;                                                                                    // +0x38
};

CSteamUnifiedMessageDispatcher::CSteamUnifiedMessageDispatcher()
    : m_cbSendMethodResult(this, &CSteamUnifiedMessageDispatcher::OnSendMethodResult),
      m_nNextHandle(0) {}

CSteamUnifiedMessageDispatcher g_SteamUnifiedMessageDispatcher; // src: client.dll:0x10c9f00; guess: global name
