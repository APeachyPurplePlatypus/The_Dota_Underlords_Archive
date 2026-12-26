// client.dll:0x316ca0 CSteamController::OnHTTPRequestCompleted, client.dll:0x316d80 CSteamController::SendHTTPRequest.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/client_steam_controller.h"

void CSteamController::OnHTTPRequestCompleted(HTTPRequestCompleted_t* pCallback, bool bIOFailure) {
    int i = m_mapHTTPRequests.FindKey(pCallback->m_hRequest);
    if (i != m_mapHTTPRequests.InvalidIndex()) {
        m_mapHTTPRequests[i].m_eState = !bIOFailure && pCallback->m_bRequestSuccessful ? k_EHTTPRequestSucceeded : k_EHTTPRequestFailed;
        m_mapHTTPRequests[i].m_eStatusCode = pCallback->m_eStatusCode;
    }
}

void CSteamController::SendHTTPRequest(ISteamHTTP* pSteamHTTP, HTTPRequestHandle hRequest) {
    int i = m_mapHTTPRequests.FindKey(hRequest);
    if (i != m_mapHTTPRequests.InvalidIndex()) {
        uint64_t hAPICall;
        pSteamHTTP->SendHTTPRequest(hRequest, &hAPICall);
        m_mapHTTPRequests[i].m_pCallResult = new HTTPCallResult_t;
        m_mapHTTPRequests[i].m_pCallResult->Set(hAPICall, this, &CSteamController::OnHTTPRequestCompleted);
    }
}
