#pragma once
// src: Steamworks SDK steam_api_common.h (CCallbackBase / CCallResult), RTTI
//      .?AV?$CCallResult@VCAsyncWriteInProgress@@URemoteStorageFileWriteAsyncComplete_t@@@@ (client.dll vtable 0xe81cf0);
//      imp:steam_api64.dll!SteamAPI_RegisterCallResult, SteamAPI_UnregisterCallResult.

#include <stddef.h>
#include <stdint.h>

typedef uint64_t SteamAPICall_t;
const SteamAPICall_t k_uAPICallInvalid = 0x0;

extern "C" __declspec(dllimport) void SteamAPI_RegisterCallResult(class CCallbackBase* pCallback, SteamAPICall_t hAPICall);
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallResult(class CCallbackBase* pCallback, SteamAPICall_t hAPICall);

class CCallbackBase {
public:
    CCallbackBase() { m_nCallbackFlags = 0; m_iCallback = 0; }
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, SteamAPICall_t hSteamAPICall) = 0;
    int GetICallback() { return m_iCallback; }
    virtual int GetCallbackSizeBytes() = 0;

protected:
    uint8_t m_nCallbackFlags; // +0x08
    int m_iCallback;          // +0x0c
};

template <class T, class P>
class CCallResult : private CCallbackBase {
public:
    typedef void (T::*func_t)(P*, bool);

    CCallResult() {
        m_hAPICall = k_uAPICallInvalid;
        m_pObj = nullptr;
        m_Func = nullptr;
        m_iCallback = P::k_iCallback;
    }
    ~CCallResult() { Cancel(); }

    void Set(SteamAPICall_t hAPICall, T* p, func_t func) {
        if (m_hAPICall)
            SteamAPI_UnregisterCallResult(this, m_hAPICall);
        m_hAPICall = hAPICall;
        m_pObj = p;
        m_Func = func;
        if (hAPICall)
            SteamAPI_RegisterCallResult(this, hAPICall);
    }

    void Cancel() {
        if (m_hAPICall != k_uAPICallInvalid) {
            SteamAPI_UnregisterCallResult(this, m_hAPICall);
            m_hAPICall = k_uAPICallInvalid;
        }
    }

private:
    virtual void Run(void* pvParam) {
        m_hAPICall = k_uAPICallInvalid;
        (m_pObj->*m_Func)((P*)pvParam, false);
    }
    virtual void Run(void* pvParam, bool bIOFailure, SteamAPICall_t hSteamAPICall) {
        if (hSteamAPICall == m_hAPICall) {
            m_hAPICall = k_uAPICallInvalid;
            (m_pObj->*m_Func)((P*)pvParam, bIOFailure);
        }
    }
    virtual int GetCallbackSizeBytes() { return sizeof(P); }

    SteamAPICall_t m_hAPICall; // +0x10
    T* m_pObj;                 // +0x18
    func_t m_Func;             // +0x20
};
