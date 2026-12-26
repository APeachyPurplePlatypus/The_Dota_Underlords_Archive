#pragma once
// src: public Steamworks SDK steam/isteamhttp.h (STEAMHTTP_INTERFACE_VERSION003); moved from gc_update_item_schema.h
#include <stdint.h>

typedef uint32_t HTTPRequestHandle;

// public steam/isteamhttp.h (k_iClientHTTPCallbacks + 1)
struct HTTPRequestCompleted_t {
    enum { k_iCallback = 2101 };
    uint32_t m_hRequest;       // +0x00
    uint64_t m_ulContextValue; // +0x08
    bool m_bRequestSuccessful; // +0x10
    int32_t m_eStatusCode;     // +0x14 EHTTPStatusCode
    uint32_t m_unBodySize;     // +0x18
};
static_assert(sizeof(HTTPRequestCompleted_t) == 0x20, "HTTPRequestCompleted_t size");

// public steam/isteamhttp.h, STEAMHTTP_INTERFACE_VERSION003
class ISteamHTTP {
public:
    virtual uint32_t CreateHTTPRequest(int eHTTPRequestMethod, const char* pchAbsoluteURL) = 0;
    virtual bool SetHTTPRequestContextValue(uint32_t hRequest, uint64_t ulContextValue) = 0;
    virtual bool SetHTTPRequestNetworkActivityTimeout(uint32_t hRequest, uint32_t unTimeoutSeconds) = 0;
    virtual bool SetHTTPRequestHeaderValue(uint32_t hRequest, const char* pchHeaderName, const char* pchHeaderValue) = 0;
    virtual bool SetHTTPRequestGetOrPostParameter(uint32_t hRequest, const char* pchParamName, const char* pchParamValue) = 0;
    virtual bool SendHTTPRequest(uint32_t hRequest, uint64_t* pCallHandle) = 0;
    virtual bool SendHTTPRequestAndStreamResponse(uint32_t hRequest, uint64_t* pCallHandle) = 0;
    virtual bool DeferHTTPRequest(uint32_t hRequest) = 0;
    virtual bool PrioritizeHTTPRequest(uint32_t hRequest) = 0;
    virtual bool GetHTTPResponseHeaderSize(uint32_t hRequest, const char* pchHeaderName, uint32_t* unResponseHeaderSize) = 0;
    virtual bool GetHTTPResponseHeaderValue(uint32_t hRequest, const char* pchHeaderName, uint8_t* pHeaderValueBuffer, uint32_t unBufferSize) = 0;
    virtual bool GetHTTPResponseBodySize(uint32_t hRequest, uint32_t* unBodySize) = 0;
    virtual bool GetHTTPResponseBodyData(uint32_t hRequest, uint8_t* pBodyDataBuffer, uint32_t unBufferSize) = 0;
    virtual bool GetHTTPStreamingResponseBodyData(uint32_t hRequest, uint32_t cOffset, uint8_t* pBodyDataBuffer, uint32_t unBufferSize) = 0;
    virtual bool ReleaseHTTPRequest(uint32_t hRequest) = 0;
};
