#pragma once
// src: RTTI (.?AVCSource2ServerSerializers@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!_V_strncpy).
// Standalone Source 2 server CSource2ServerSerializers header.

#include <stddef.h>
#include <stdint.h>
#include "appframework/tier_app_systems.h"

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
    ServerSerializerEntry_t* m_pNext;        // +0x08 (linked list head server.dll:0x12b3838, walked by 0x748cb0)
    uint64_t m_nEntry10;                     // +0x10
    uint64_t m_nEntry18;                     // +0x18
    ServerSerializerDescPayload_t m_Payload; // +0x20
};
static_assert(offsetof(ServerSerializerEntry_t, m_Payload) == 0x20, "ServerSerializerEntry_t::m_Payload");

// src: RTTI CSource2ServerSerializers (vtable server.dll:0xef2b90) : CGameAppSystem<ISource2ServerSerializers, 0>
class ISource2ServerSerializers : public IAppSystem {};

// ---- CSource2ServerSerializers (server.dll:0x748cb0, 0x748e00) ----
class CSource2ServerSerializers : public CGameAppSystem<ISource2ServerSerializers> {
public:
    int Init() override; // slot 3, src: server.dll:0x748cb0 (309 B)
    bool InitSerializers(); // src: server.dll:0x748620; guess: name
    void GetSerializerName(int32_t nIndex, char* pBuf, int32_t nBufLen, ServerSerializerDescPayload_t* pOutPayload); // server.dll:0x748e00 (69 B)

    CUtlVector<ServerSerializerEntry_t*> m_vecSerializers; // +0x28 (elements pointer at +0x30), guess: name
};
static_assert(offsetof(CSource2ServerSerializers, m_vecSerializers) == 0x28, "CSource2ServerSerializers::m_vecSerializers");
static_assert(sizeof(CSource2ServerSerializers) == 0x40, "CSource2ServerSerializers size");
