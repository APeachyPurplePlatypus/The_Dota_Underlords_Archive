// src: str "Failed to update item schema: HTTP status %d fetching %s\n", "Fetched %d bytes item schema version %08X via HTTP; update
//      is queued.\n"; RTTI .?AVCGCUpdateItemSchema@@, .?AVDelayedSchemaData_HTTPResponseData@@; public TF2 econ_item_system.cpp.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/gc_update_item_schema.h"
#include "source2/delayed_schema_http_response.h"
#include "source2/econ_item_system.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...);
__declspec(dllimport) void DevMsg(int level, const char* pMsg, ...);
__declspec(dllimport) void** SteamInternal_ContextInit(void* pContextInitData);
}

extern void* g_SteamCtxHTTP[3];               // server.dll:0x11a5948
extern void* g_SteamCtxGameServerInventory[3]; // server.dll:0x11a5930 (name of 0x84acd0_CSource2Server.cpp; its callback asks for the HTTP interface)

// public steam/isteamhttp.h
inline ISteamHTTP* SteamHTTP() { return static_cast<ISteamHTTP*>(*SteamInternal_ContextInit(g_SteamCtxHTTP)); }
inline ISteamHTTP* SteamGameServerHTTP() { return static_cast<ISteamHTTP*>(*SteamInternal_ContextInit(g_SteamCtxGameServerInventory)); }

// public TF2 econ_item_system.cpp
static ISteamHTTP* GetISteamHTTP() {
    if (SteamHTTP()) {
        return SteamHTTP();
    }
    if (SteamGameServerHTTP()) {
        return SteamGameServerHTTP();
    }
    return nullptr;
}

inline DelayedSchemaData_HTTPResponseData::DelayedSchemaData_HTTPResponseData(ISteamHTTP* pHTTP, uint32_t hRequest, uint32_t unBodySize,
                                                                              uint32_t nExpectedVersion)
    : m_nExpectedVersion(nExpectedVersion) {
    m_bufRawData.SetBufferType(true, true);
    m_bufRawData.SeekPut(CUtlBuffer::SEEK_HEAD, unBodySize);
    m_bValid = pHTTP->GetHTTPResponseBodyData(hRequest, static_cast<uint8_t*>(m_bufRawData.Base()), m_bufRawData.TellPut());
}

inline void CEconItemSchema::SetDelayedSchemaData(IDelayedSchemaData* pDelayedSchemaData) {
    if (pDelayedSchemaData) {
        delete m_pDelayedSchemaData;
        m_pDelayedSchemaData = pDelayedSchemaData;
    }
}

// server.dll:0x9c17f0 (481 B)
void CGCUpdateItemSchema::OnHTTPCompleted(HTTPRequestCompleted_t* arg, bool bFailed) {
    m_bHTTPCompleted = true;

    ISteamHTTP* pHTTP = GetISteamHTTP();
    if (!pHTTP) {
        return;
    }

    if (arg->m_eStatusCode != 200) {
        Warning("Failed to update item schema: HTTP status %d fetching %s\n", arg->m_eStatusCode, m_szURL);
    } else {
        if (!arg->m_bRequestSuccessful) {
            bFailed = true;
        }
        uint32_t unBodySize;
        if (!bFailed && pHTTP->GetHTTPResponseBodySize(arg->m_hRequest, &unBodySize)) {
            DevMsg(2, "Fetched %d bytes item schema version %08X via HTTP; update is queued.\n", unBodySize, m_unSchemaVersion);
            IDelayedSchemaData* pDelayedSchemaData =
                new DelayedSchemaData_HTTPResponseData(pHTTP, arg->m_hRequest, unBodySize, m_unSchemaVersion);
            ItemSystem()->GetItemSchema()->SetDelayedSchemaData(pDelayedSchemaData);
        } else {
            Warning("Failed to update item schema from %s\n", m_szURL);
        }
    }

    pHTTP->ReleaseHTTPRequest(arg->m_hRequest);
}
