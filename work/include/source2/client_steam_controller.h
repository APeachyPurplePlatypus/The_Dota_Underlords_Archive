#pragma once
// src: RTTI .?AV?$CCallback@VCSteamController@@UGameOverlayActivated_t@@$0A@@@ (vtable client.dll:0xda6fb8) and
//      .?AV?$CCallResult@VCSteamController@@UHTTPRequestCompleted_t@@@@ (vtable client.dll:0xda6fe0) for the class name;
//      layout from the inlined constructor client.dll:0x3168a0 and the methods 0x316ca0, 0x316d80, 0x3169c0.
//      Member and method names are guesses unless noted.
#include "panorama/iuiengine.h"
#include "steam_callback.h"
#include "steam_http.h"
#include "tier1/utlmap.h"

// client.dll:0x86d10 (shared by many maps); the public SDK writes DefLessFunc(HTTPRequestHandle)
inline bool HTTPRequestHandleLess(const HTTPRequestHandle& left, const HTTPRequestHandle& right) { return left < right; }

class CSteamController {
public:
    // expanded in client.dll:0x3168a0
    CSteamController()
        : m_CallbackGameOverlayActivated(this, &CSteamController::OnGameOverlayActivated), m_mapHTTPRequests(HTTPRequestHandleLess), m_bOverlayActive(false), m_bHasUnhandledEventHandlers(false) {}
    ~CSteamController(); // expanded in client.dll:0xc74d70

    // Sends the request and lets the running job wait for the answer; returns the HTTP status, 0 for a failure.
    int BYieldingSendHTTPRequest(ISteamHTTP* pSteamHTTP, HTTPRequestHandle hRequest); // client.dll:0x3169c0

    typedef CCallResult<CSteamController, HTTPRequestCompleted_t> HTTPCallResult_t;
    struct PendingHTTPRequest_t { // src: stored map name, client.dll:0xda6d40
        int32_t m_eState;                       // node +0x10 EHTTPRequestState
        int32_t m_eStatusCode;                  // node +0x14 from HTTPRequestCompleted_t
        uint64_t m_ulUnused;                    // node +0x18 only cleared in the functions studied
        HTTPCallResult_t* m_pCallResult;            // node +0x20
    };

private:
    enum EHTTPRequestState { k_EHTTPRequestFailed = 0, k_EHTTPRequestSucceeded = 1, k_EHTTPRequestPending = 2 };

    bool IsHTTPRequestPending(HTTPRequestHandle handle) const {
        const int index = m_mapHTTPRequests.FindKey(handle);
        return index != m_mapHTTPRequests.InvalidIndex() && m_mapHTTPRequests[index].m_eState == k_EHTTPRequestPending;
    }

    int GetHTTPStatusCode(HTTPRequestHandle handle) const {
        const int index = m_mapHTTPRequests.FindKey(handle);
        if (index == m_mapHTTPRequests.InvalidIndex())
            return 0;
        if (m_mapHTTPRequests[index].m_eState == k_EHTTPRequestFailed)
            return 0;
        return m_mapHTTPRequests[index].m_eStatusCode;
    }

    void RemoveHTTPRequest(HTTPRequestHandle handle) {
        const int index = m_mapHTTPRequests.FindKey(handle);
        if (index == m_mapHTTPRequests.InvalidIndex())
            return;
        delete m_mapHTTPRequests[index].m_pCallResult;
        m_mapHTTPRequests.RemoveAt(index);
    }

    void SendHTTPRequest(ISteamHTTP* pSteamHTTP, HTTPRequestHandle hRequest);           // client.dll:0x316d80
    void OnHTTPRequestCompleted(HTTPRequestCompleted_t* pCallback, bool bIOFailure);    // client.dll:0x316ca0
    void OnGameOverlayActivated(GameOverlayActivated_t* pCallback) { m_bOverlayActive = pCallback->m_bActive != 0; } // client.dll:0x3169b0

    CCallback<CSteamController, GameOverlayActivated_t> m_CallbackGameOverlayActivated; // +0x00
    CUtlMap<HTTPRequestHandle, PendingHTTPRequest_t> m_mapHTTPRequests;                        // +0x20
    bool m_bOverlayActive;                                                              // +0x48
    bool m_bHasUnhandledEventHandlers;                                                       // +0x49
};
CSteamController& SteamController(); // client.dll:0x3168a0; public Steam name
static_assert(sizeof(CSteamController) == 0x50, "CSteamController size");

inline CSteamController::~CSteamController() {
    if (m_bHasUnhandledEventHandlers) {
        if (g_pUIEngine)
            g_pUIEngine->UnregisterForUnhandledEvents(this);
        m_bHasUnhandledEventHandlers = false;
    }
}
