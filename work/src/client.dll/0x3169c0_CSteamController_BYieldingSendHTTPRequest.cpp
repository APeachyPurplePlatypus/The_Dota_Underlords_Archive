#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/client_steam_controller.h"
#include "source2/tier1/cojob.h"

// src: guess - client.dll:0x1d715f checks the result against HTTP 200.
int CSteamController::BYieldingSendHTTPRequest(ISteamHTTP* pSteamHTTP, HTTPRequestHandle hRequest) {
    const int request = m_mapHTTPRequests.InsertWithDupes(hRequest);
    auto& pending = m_mapHTTPRequests[request];
    pending.m_eState = k_EHTTPRequestPending;
    pending.m_eStatusCode = 0;
    pending.m_ulUnused = 0;
    pSteamHTTP->SetHTTPRequestContextValue(hRequest, 0);
    SendHTTPRequest(pSteamHTTP, hRequest);

    while (IsHTTPRequestPending(hRequest)) {
        if (!g_pJobCur->BYieldingWaitOneFrame())
            break;
    }

    const int statusCode = GetHTTPStatusCode(hRequest);
    RemoveHTTPRequest(hRequest);
    return statusCode;
}
