// src: RTTI (.?AV?$CCallback@VCSteamUnifiedMessageDispatcher@@USteamUnifiedMessagesSendMethodResult_t@@$0A@@@,
//           .?AVISteamUnifiedMessageListener@@ in client.dll);
//      str ("CSteamUnifiedMessageDispatcher::SendMethod: ...",
//           "Received method callback. Handle: %llu. Context: %llu. EResult: %d. Response Size: %d.\n",
//           "Can't access unified message interface. Make sure Steam is up-to-date!\n",
//           "Incorrect data received or wrong callback result!\n");
//      imp (tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log, tier0.dll!g_pMemAlloc,
//           steam_api64.dll!SteamInternal_ContextInit).
// src: guess - CSteamUnifiedMessageDispatcher::OnSendMethodResult (client.dll:0x979800, 601 B, 6 chunks).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"

extern "C" __declspec(dllimport) void* SteamInternal_ContextInit(void* pContextInitData);
extern "C" __declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);

extern int LOG_SteamUnifiedMessages; // src: client.dll:0x1161898

enum EResult {
    k_EResultOK = 1,
};

typedef uint64_t ClientUnifiedMessageHandle;

struct SteamUnifiedMessagesSendMethodResult_t {
    ClientUnifiedMessageHandle m_hHandle; // +0x00
    uint64_t m_unContext;                 // +0x08
    EResult m_eResult;                    // +0x10
    uint32_t m_unResponseSize;            // +0x14
};
static_assert(sizeof(SteamUnifiedMessagesSendMethodResult_t) == 0x18, "SteamUnifiedMessagesSendMethodResult_t size");

class ISteamUnifiedMessages {
public:
    virtual ClientUnifiedMessageHandle SendMethod(const char* pchServiceMethod, const void* pRequestBuffer, uint32_t unRequestBufferSize, uint64_t unContext) = 0; // slot 0 (+0x00)
    virtual bool GetMethodResponseInfo(ClientUnifiedMessageHandle hHandle, uint32_t* punResponseSize, EResult* peResult) = 0;                                        // slot 1 (+0x08)
    virtual bool GetMethodResponseData(ClientUnifiedMessageHandle hHandle, void* pResponseBuffer, uint32_t unResponseBufferSize, bool bAutoRelease) = 0;              // slot 2 (+0x10)
    virtual bool ReleaseMethod(ClientUnifiedMessageHandle hHandle) = 0;                                                                                              // slot 3 (+0x18)
};

extern void* g_SteamUnifiedMessagesContextInit[3]; // src: client.dll:0x10a53b8

inline ISteamUnifiedMessages* SteamUnifiedMessages() {
    return *static_cast<ISteamUnifiedMessages**>(SteamInternal_ContextInit(g_SteamUnifiedMessagesContextInit));
}

class ISteamUnifiedMessageListener {
public:
    virtual void OnUnifiedMessageResponse(ClientUnifiedMessageHandle hHandle, EResult eResult, const void* pResponseBuffer, uint32_t unResponseSize) = 0; // slot 0 (+0x00)
};

class __single_inheritance CSteamUnifiedMessageDispatcher;

template <class T, class P>
class CSteamUnifiedCallback {
public:
    virtual void Run(void* pvParam) {}
    virtual void Run(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall) {}
    virtual int GetCallbackSizeBytes() { return sizeof(P); }

    uint8_t m_nCallbackFlags;
    int32_t m_iCallback;
    T* m_pObj;
    void (T::*m_Func)(P*);
};
static_assert(sizeof(CSteamUnifiedCallback<CSteamUnifiedMessageDispatcher, SteamUnifiedMessagesSendMethodResult_t>) == 0x20, "CCallback size");

class CSteamUnifiedMessageDispatcher {
public:
    struct ListenerEntry_t {
        uint32_t m_unContext;                       // +0x00
        ISteamUnifiedMessageListener* m_pListener;  // +0x08
    };
    static_assert(sizeof(ListenerEntry_t) == 0x10, "ListenerEntry_t size");

    CSteamUnifiedCallback<CSteamUnifiedMessageDispatcher, SteamUnifiedMessagesSendMethodResult_t> m_CallbackSendMethodResult; // +0x00
    CUtlVector<ListenerEntry_t> m_vecListeners; // +0x20

    ISteamUnifiedMessageListener* FindListener(uint32_t unContext) const {
        for (int i = 0; i < m_vecListeners.Count(); ++i) {
            if (m_vecListeners[i].m_unContext == unContext) {
                return m_vecListeners[i].m_pListener;
            }
        }
        return nullptr;
    }

    void OnSendMethodResult(SteamUnifiedMessagesSendMethodResult_t* pResult);
};
static_assert(offsetof(CSteamUnifiedMessageDispatcher, m_vecListeners) == 0x20, "CSteamUnifiedMessageDispatcher::m_vecListeners");

void CSteamUnifiedMessageDispatcher::OnSendMethodResult(SteamUnifiedMessagesSendMethodResult_t* pResult) {
    if (LoggingSystem_IsChannelEnabled(LOG_SteamUnifiedMessages, LS_WARNING)) {
        LoggingSystem_Log(
            LOG_SteamUnifiedMessages,
            LS_WARNING,
            "Received method callback. Handle: %llu. Context: %llu. EResult: %d. Response Size: %d.\n",
            pResult->m_hHandle,
            pResult->m_unContext,
            pResult->m_eResult,
            pResult->m_unResponseSize);
    }

    if (SteamUnifiedMessages()) {
        ISteamUnifiedMessageListener* pListener = FindListener(static_cast<uint32_t>(pResult->m_unContext));
        if (!pListener) {
            SteamUnifiedMessages()->ReleaseMethod(pResult->m_hHandle);
            return;
        }

        if (pResult->m_eResult == k_EResultOK) {
            uint32_t unResponseSize;
            EResult eResult;
            SteamUnifiedMessages()->GetMethodResponseInfo(pResult->m_hHandle, &unResponseSize, &eResult);
            if (pResult->m_unResponseSize != unResponseSize || pResult->m_eResult != eResult) {
                if (LoggingSystem_IsChannelEnabled(LOG_SteamUnifiedMessages, LS_ASSERT)) {
                    LoggingSystem_Log(
                        LOG_SteamUnifiedMessages,
                        LS_ASSERT,
                        "Incorrect data received or wrong callback result!\n");
                }
                return;
            }

            uint8_t* pResponseBuffer = static_cast<uint8_t*>(g_pMemAlloc->Alloc(pResult->m_unResponseSize));
            SteamUnifiedMessages()->GetMethodResponseData(pResult->m_hHandle, pResponseBuffer, pResult->m_unResponseSize, true);
            SteamUnifiedMessages()->ReleaseMethod(pResult->m_hHandle);
            pListener->OnUnifiedMessageResponse(pResult->m_hHandle, pResult->m_eResult, pResponseBuffer, pResult->m_unResponseSize);
            g_pMemAlloc->Free(pResponseBuffer);
        } else {
            pListener->OnUnifiedMessageResponse(pResult->m_hHandle, pResult->m_eResult, nullptr, 0);
        }
    } else {
        if (LoggingSystem_IsChannelEnabled(LOG_SteamUnifiedMessages, LS_ASSERT)) {
            LoggingSystem_Log(
                LOG_SteamUnifiedMessages,
                LS_ASSERT,
                "Can't access unified message interface. Make sure Steam is up-to-date!\n");
        }
    }
}
