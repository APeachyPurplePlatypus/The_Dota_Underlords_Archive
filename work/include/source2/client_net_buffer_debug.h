#pragma once
// src: RTTI (.?AV?$CGameNetBufferHandler@$03VCDACNetBuffer_Debug@@@@, .?AVIGameNetBufferHandler@@ in client.dll:0x6c2390)
// Canonical Source 2 CGameNetBufferHandler<4, CDACNetBuffer_Debug> header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

#include "tier1/utlmap.h"

class CDACNetBuffer_Debug;

class CNetBufferDebugRegistry {
public:
    void UnregisterBuffer(int32_t nBufferType, void* pBuffer); // src: client.dll:0x6bf8b0

    typedef CUtlMap<int, void*, int, CDefLess<int>> HandlerMap_t;

    uint8_t m_Opaque00[0xb0];    // RULE-EXCEPTION: filler-member, a vector and three maps not used here (constructor 0x6be050)
    HandlerMap_t m_mapHandlers;  // +0xb0 by buffer type
};
static_assert(offsetof(CNetBufferDebugRegistry, m_mapHandlers) == 0xb0, "CNetBufferDebugRegistry::m_mapHandlers");

extern CNetBufferDebugRegistry* GetDACNetBufferRegistry(); // src: client.dll:0x6be050

class IGameNetBufferHandler {
public:
    virtual ~IGameNetBufferHandler() {}
};

template <int kBufferType, typename TMsg>
class CGameNetBufferHandler : public IGameNetBufferHandler {
public:
    ~CGameNetBufferHandler() override; // src: client.dll:0x6c2390
};
static_assert(sizeof(CGameNetBufferHandler<4, CDACNetBuffer_Debug>) == 0x08, "CGameNetBufferHandler size");
