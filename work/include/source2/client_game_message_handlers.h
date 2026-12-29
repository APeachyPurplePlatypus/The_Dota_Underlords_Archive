#pragma once
// src: RTTI (.?AV?$CGameMessageHandler@$03VCMsgClientConnectionComplete@@@@,
//            .?AV?$CGameMessageHandler@$02VCMsgClientConnectionStarted@@@@,
//            .?AV?$CGameMessageHandler@$01VCMsgNetBufferContents@@@@,
//            .?AV?$CGameMessageHandler@$07VCMsgPlayerCombinedHero@@@@,
//            .?AV?$CGameMessageHandler@$08VCMsgPlayerCombatResult@@@@,
//            .?AVIGameMessageBufferHandler@@ in client.dll:0x100000, 0x66d5f0, 0x6c0e10, 0x6c0e70, 0x6c0f10, 0x6c1060)
// Canonical Source 2 CGameMessageHandler template header (forward-declares message types only; 0 shadow structs).

#include <stddef.h>
#include <stdint.h>
#include <string>
#include "tier1/utlvector.h"

#include "net_buffer_key.h"
#include "tier1/utlhashtable.h"
#include "tier1/utlmap.h"

namespace google { namespace protobuf { class Message; } }

class CMsgClientConnectionComplete;
class CMsgClientConnectionStarted;
class CMsgNetBufferContents;
class CMsgNetBufferRemoved;
class CMsgPlayerCombinedHero;
class CMsgPlayerCombatResult;
class IGameNetBufferHandler;
enum EDACNetBuffer : int;

class CClientNetBuffer {
public:
    ~CClientNetBuffer(); // src: client.dll:0x6be680

    // src: guess - OnNetBufferContents updates the two payloads and counters (client.dll:0x6bfba0).
    NetBufferKey_t m_key;
    std::string m_sContents;
    bool m_bCompressed;
    CUtlVector<uint8_t> m_vecData;
    CUtlVector<uint8_t> m_vecUncompressed;
    uint32_t m_nUpdates;
    uint32_t m_nBytes;
    uint32_t m_nMaxSize;
};
static_assert(offsetof(CClientNetBuffer, m_key) == 0, "CClientNetBuffer::m_key");
static_assert(offsetof(CClientNetBuffer, m_sContents) == 0x08, "CClientNetBuffer::m_sContents");
static_assert(offsetof(CClientNetBuffer, m_bCompressed) == 0x28, "CClientNetBuffer::m_bCompressed");
static_assert(offsetof(CClientNetBuffer, m_vecData) == 0x30, "CClientNetBuffer::m_vecData");
static_assert(offsetof(CClientNetBuffer, m_vecUncompressed) == 0x48, "CClientNetBuffer::m_vecUncompressed");
static_assert(offsetof(CClientNetBuffer, m_nUpdates) == 0x60, "CClientNetBuffer::m_nUpdates");
static_assert(offsetof(CClientNetBuffer, m_nBytes) == 0x64, "CClientNetBuffer::m_nBytes");
static_assert(offsetof(CClientNetBuffer, m_nMaxSize) == 0x68, "CClientNetBuffer::m_nMaxSize");
static_assert(sizeof(CClientNetBuffer) == 0x70, "CClientNetBuffer size");

class CDACGameMessageRegistry {
public:
    void UnregisterMessageHandler(int32_t nMsgType, void* pHandler); // src: client.dll:0x6bf530
    // src: client.dll:0x6bf740 (registers a handler in m_mapNetBufferHandlers if not already registered)
    void RegisterNetBufferHandler(EDACNetBuffer eNetBuffer, IGameNetBufferHandler* pHandler);
    void OnNetBufferContents(const CMsgNetBufferContents* pMsg);     // src: client.dll:0x6bfba0

    void OnNetBufferRemoved(const CMsgNetBufferRemoved* pMsg);       // src: client.dll:0x6bf9a0

    // guess: name; sends a message to the server
    void SendMessageToServer(int32_t nMsgType, const ::google::protobuf::Message& msg); // src: client.dll:0x6be1e0

    // Counts a message and its bytes in one of the two maps at +0x20 (sent) and +0x50 (received). guess: name
    void RecordMessage(int32_t nMsgType, bool bSent, uint64_t unBytes); // src: client.dll:0x6be7a0

    typedef CUtlMap<int, void*, int, CDefLess<int>> HandlerMap_t;
    typedef CUtlMap<EDACNetBuffer, IGameNetBufferHandler*, int, CDefLess<EDACNetBuffer>> NetBufferHandlerMap_t;

    CUtlHashtable<NetBufferKey_t, CClientNetBuffer*> m_mapNetBuffers; // +0x00
    uint8_t m_Opaque20[0x60];    // +0x20 // RULE-EXCEPTION: filler-member, a vector and two maps not used here (constructor 0x6be050)
    HandlerMap_t m_mapHandlers;  // +0x80 by message type
    NetBufferHandlerMap_t m_mapNetBufferHandlers; // +0xb0 (src: client.dll:0x6be050, 0x6bf740, NewNode 0x6d7f50)
};
static_assert(offsetof(CDACGameMessageRegistry, m_mapHandlers) == 0x80, "CDACGameMessageRegistry::m_mapHandlers");
static_assert(offsetof(CDACGameMessageRegistry, m_mapNetBufferHandlers) == 0xb0,
              "CDACGameMessageRegistry::m_mapNetBufferHandlers");

extern CDACGameMessageRegistry* GetDACGameMessageRegistry(); // src: client.dll:0x6be050

class IGameMessageBufferHandler {
public:
    virtual ~IGameMessageBufferHandler() {}
};

template <int kMsgType, typename TMsg>
class CGameMessageHandler : public IGameMessageBufferHandler {
public:
    ~CGameMessageHandler() override; // src: client.dll:0x100000, 0x66d5f0, 0x6c0e10, 0x6c0f10, 0x6c1060
};
static_assert(sizeof(CGameMessageHandler<3, CMsgClientConnectionStarted>) == 0x08, "CGameMessageHandler size");

class CGameMsg_k_EMsgNetBufferContents : public CGameMessageHandler<2, CMsgNetBufferContents> {
public:
    void HandleMessage(const CMsgNetBufferContents* pMsg); // src: client.dll:0x6c0e70
};
