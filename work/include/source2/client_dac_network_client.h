#pragma once
// CDACNetwork_Client: the connection of the client to a game server.
// src: str "CDACNetwork_Client::DisconnectFromServer( %d, '%s' )\n" (client.dll:0x6c0950), "CDACNetwork_Client::ConnectToServer"
//      (client.dll:0x6c1f80, 0x6c1fd0, 0x6c0b30)
#include <stddef.h>
#include <stdint.h>

#include "client_game_message_handlers.h" // NetBufferKey_t, CClientNetBuffer
#include "tier1/utlhashtable.h"
#include "tier1/utlmap.h"

class CSteamID;
struct netadr_s;
class IGameNetBufferHandler;
enum EDACGameMessages : int32_t;

// guess: name and method names. The base of the CGameMsg_k_EMsg... classes (vtable of e.g. client.dll:0xe446f0).
class IDACGameMessageHandler {
public:
    virtual ~IDACGameMessageHandler() {}
    virtual void HandleMessage(int nMessageID, const void* pData, int cubData); // slot 1 (parses the message, e.g. client.dll:0x6d3eb0)
};

class CDACNetwork_Client {
public:
    CDACNetwork_Client() : m_bConnected(false), m_bUnkE1(false) {}
    ~CDACNetwork_Client() { ResetSession(); } // src: client.dll:0xc77f10

    void DisconnectFromServer(int32_t nReason, const char* pszMsg);           // client.dll:0x6c0950
    void ConnectToServer(CSteamID steamIDServer, const netadr_s& adrServer);  // src: client.dll:0x6c0b30
    // Reads the state of the connection and tells the UI about a change of it. guess: name
    void UpdateConnectionState();                                             // src: client.dll:0x6c0ce0
    void ReportMessageStats(); // src: guess - client.dll:0x6be930
    void ReportNetBuffers(); // src: guess - client.dll:0x6bec30, console report by buffer type and ID
    void ResetSession();                                                      // src: client.dll:0x6be560 guess: name; deletes all net buffers

    // Takes over the connection whose handle is in the ConVar dac_local_server_hnetconnection. The name is in the text that its
    // two callers pass on (client.dll:0x6c1f80, 0x6c1fd0, where it is expanded); that it has no parameter is from the order there.
    void ConnectToServer();

    uint32_t GetServerConnection() const { return m_hConnection; } // src: assert text of client.dll:0x645290

    // Passes the message to the handler registered for its id. guess: name
    void DispatchMessage(int nMessageID, const void* pData, int cubData);     // src: client.dll:0x6bf620

    // src: client.dll:0x6be7a0 selects the map by direction, 0x6be900 updates the counters.
    void RecordMessageStats(EDACGameMessages messageID, bool sent, size_t bytes);

    struct MsgStats_t {
        MsgStats_t() : m_nMessages(0), m_nMaxBytes(0), m_nTotalBytes(0) {}

        uint32_t m_nMessages;
        uint32_t m_nMaxBytes;
        uint32_t m_nTotalBytes;
    };
    typedef CUtlMap<EDACGameMessages, MsgStats_t, int, CDefLess<EDACGameMessages>> MessageStatsMap_t;
    typedef CUtlMap<int, IGameNetBufferHandler*, int, CDefLess<int>> BufferHandlerMap_t;
    typedef CUtlMap<int, IDACGameMessageHandler*, int, CDefLess<int>> HandlerMap_t; // guess: name

    CUtlHashtable<NetBufferKey_t, CClientNetBuffer*> m_mapNetBuffers; // +0x00 guess: name; src: client.dll:0x6be560
    MessageStatsMap_t m_mapSent;         // +0x20
    MessageStatsMap_t m_mapReceived;     // +0x50
    HandlerMap_t m_mapHandlers;          // +0x80
    BufferHandlerMap_t m_mapBufferHandlers; // +0xb0 src: client.dll:0x6bf8b0
    bool m_bConnected;        // +0xe0
    bool m_bUnkE1;            // +0xe1 cleared before a new connection (client.dll:0x64532c)
    uint8_t m_nAlignE2[2];    // +0xe2
    int32_t m_hConnection;    // +0xe4 HSteamNetConnection
};
static_assert(offsetof(CDACNetwork_Client, m_mapSent) == 0x20, "CDACNetwork_Client::m_mapSent");
static_assert(offsetof(CDACNetwork_Client, m_mapReceived) == 0x50, "CDACNetwork_Client::m_mapReceived");
static_assert(offsetof(CDACNetwork_Client, m_mapHandlers) == 0x80, "CDACNetwork_Client::m_mapHandlers");
static_assert(offsetof(CDACNetwork_Client, m_mapBufferHandlers) == 0xb0, "CDACNetwork_Client::m_mapBufferHandlers");
static_assert(offsetof(CDACNetwork_Client, m_hConnection) == 0xe4, "CDACNetwork_Client::m_hConnection");

// The one object, a local static of the function. guess: name
CDACNetwork_Client* DACNetworkClient(); // src: client.dll:0x6be050
// The name of the accessor is in the assert text "GDACNetwork_Client().GetServerConnection() != k_HSteamNetConnection_Invalid"
// (client.dll:0x645290).
CDACNetwork_Client& GDACNetwork_Client(); // src: client.dll:0x6be050
