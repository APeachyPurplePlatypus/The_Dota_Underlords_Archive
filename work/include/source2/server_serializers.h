#pragma once
// src: RTTI (.?AVCSource2ServerSerializers@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!_V_strncpy).
// Standalone Source 2 server CSource2ServerSerializers header.

#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int nMaxLen); // src: imp:tier0.dll!_V_strncpy (0xc4c588)
}

struct ServerSerializerDescPayload_t {
    uint64_t m_nLow;
    uint64_t m_nHigh;

    ServerSerializerDescPayload_t& operator=(const ServerSerializerDescPayload_t& other) {
        if (this != &other) {
            m_nLow = other.m_nLow;
            m_nHigh = other.m_nHigh;
        }
        return *this;
    }
};
static_assert(sizeof(ServerSerializerDescPayload_t) == 0x10, "ServerSerializerDescPayload_t size");

struct ServerSerializerEntry_t {
    const char* m_pszName;                   // +0x00
    uint64_t m_nEntry08;                     // +0x08
    uint64_t m_nEntry10;                     // +0x10
    uint64_t m_nEntry18;                     // +0x18
    ServerSerializerDescPayload_t m_Payload; // +0x20
};
static_assert(offsetof(ServerSerializerEntry_t, m_Payload) == 0x20, "ServerSerializerEntry_t::m_Payload");

// ---- CSource2ServerSerializers (server.dll:0x748e00) ----
class CSource2ServerSerializers {
public:
    virtual ~CSource2ServerSerializers();
    void GetSerializerName(int32_t nIndex, char* pBuf, int32_t nBufLen, ServerSerializerDescPayload_t* pOutPayload); // server.dll:0x748e00 (69 B)

    uint64_t m_nHeader08;               // +0x08
    uint64_t m_nHeader10;               // +0x10
    uint64_t m_nHeader18;               // +0x18
    uint64_t m_nHeader20;               // +0x20
    uint64_t m_nHeader28;               // +0x28
    ServerSerializerEntry_t** m_ppList; // +0x30
};
static_assert(offsetof(CSource2ServerSerializers, m_ppList) == 0x30, "CSource2ServerSerializers::m_ppList");
