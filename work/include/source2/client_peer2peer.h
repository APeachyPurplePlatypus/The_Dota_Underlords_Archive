#pragma once
// src: RTTI .?AVC_ServerPeerGroup@@; file name of the locks "...\src\game\client\c_peer2peer.cpp"; client.dll:0x7fc590, 0x7fc670, 0x7fcb90
#include <stddef.h>
#include <stdint.h>

#include "client_voice_record.h"
#include "steamclientpublic.h"
#include "tier0_fastmutex.h"
#include "tier1/eventdispatcher.h"
#include "tier1/utlvector.h"

class CP2P_Voice;

class CPeerToPeerAddress { // src: str "p2p_ping could not convert \"%s\" to a CPeerToPeerAddress"
public:
    bool operator==(const CPeerToPeerAddress& other) const {
        if (m_nUserType != -other.m_nUserType || m_nUserType != 0)
            return false;
        return m_steamID == other.m_steamID && m_nChannel == other.m_nChannel;
    }

    // src: expanded at client.dll:0x7fd216; guess: name
    const char* Render() const {
        if (m_nUserType != 0)
            return "";
        return m_steamID.Render();
    }

    CSteamID m_steamID; // +0x00
    int m_nChannel;     // +0x08 guess: name
    int m_nUserType;    // +0x0c guess: name; 0 for a player
};
static_assert(sizeof(CPeerToPeerAddress) == 0x10, "CPeerToPeerAddress size");

struct ServerPeer_t { // guess: name
    CPeerToPeerAddress m_Address; // +0x00
    int m_nPlayerSlot;            // +0x10 src: client.dll:0x7fcd7c
    bool m_bUnknown14;            // +0x14
    bool m_bHearVoice;            // +0x15 guess: name; client.dll:0x7fcd04 plays the voice only if it is set
};
static_assert(sizeof(ServerPeer_t) == 0x18, "ServerPeer_t size");

// src: RTTI .?AVIPeerGroupHandler@@ (the first base of C_ServerPeerGroup, vtable client.dll:0xe7d530)
class IPeerGroupHandler {
public:
    // src: the tree name string client.dll:0xe760e0. The events are the ids of the network messages (client.dll:0x7fdb15).
    struct CEventIDManager_IPeerGroupHandler {
        class EventID_t {
        public:
            explicit EventID_t(int nMessageId = -1) : m_nMessageId(nMessageId) {}
            bool operator!() const { return m_nMessageId == -1 || m_nMessageId == 0; } // src: client.dll:0x8126ab
            int m_nMessageId; // guess: name
        };
    };

    virtual ~IPeerGroupHandler();                                              // src: client.dll:0x7fb9b0
    virtual const char* GetGroupName() const = 0;                              // slot 1: client.dll:0x7fc580, guess: name
    virtual bool HasPeer(const CPeerToPeerAddress& address) const = 0;         // slot 2: client.dll:0x7fc590
    virtual void GetPeers(CUtlVector<CPeerToPeerAddress>& vecPeers) const = 0; // slot 3: client.dll:0x7fc670, guess: name

    CEventDispatcher<CEventIDManager_IPeerGroupHandler> m_MessageDispatcher; // +0x08 guess: name
};
static_assert(sizeof(IPeerGroupHandler) == 0x50, "IPeerGroupHandler size");

class C_ServerPeerGroup : public IPeerGroupHandler, public IVoiceRecordListener {
public:
    const char* GetGroupName() const override;
    bool HasPeer(const CPeerToPeerAddress& address) const override;
    void GetPeers(CUtlVector<CPeerToPeerAddress>& vecPeers) const override;
    int GetVoiceTransmitMode() override;                                                                              // client.dll:0x7fc810
    bool OnVoiceRecorded(const VoiceFormat_t* pFormat, const void* pData, int nBytes, const VoiceLevel_t* pLevel) override; // client.dll:0x7fc870

    // src: client.dll:0x7fcb90, the handler of message 0x101 (client.dll:0x7fdc60); guess: name
    void OnPeerVoice(const CP2P_Voice& msg, const CPeerToPeerAddress& from, int nUnused, uint32_t* pHandlerFlags);

    const ServerPeer_t* FindPeer(const CPeerToPeerAddress& address) const {
        for (int i = 0; i < m_Peers.Count(); ++i) {
            if (m_Peers[i].m_Address == address)
                return &m_Peers[i];
        }
        return nullptr;
    }

    // src: expanded at client.dll:0x7fc816, 0x7fc88e, 0x807558, 0x8075f1; guess: name
    EVoiceRecordMode GetVoiceRecordMode() const {
        if (!cl_voiceenabled.GetInt())
            return VOICE_RECORD_NONE;
        EVoiceRecordMode eMode = VOICE_RECORD_NONE;
        if ((m_nVoxGroup == 0 && voice_vox.Get() != 0) || voice_vox.Get() == m_nVoxGroup)
            eMode = VOICE_RECORD_OPEN_MIC;
        if (g_VoiceRecordButton[0].m_bPressed)
            eMode = VOICE_RECORD_PUSH_TO_TALK;
        return eMode;
    }

    CUtlVector<ServerPeer_t> m_Peers; // +0x58
    // volatile: the locking methods of CThreadFastMutex are volatile (tier0_fastmutex.h)
    mutable volatile CThreadFastMutex m_Mutex; // +0x70
    CUtlVector<CPeerToPeerAddress> m_VoiceReceivers; // +0x80 guess: name; client.dll:0x7fcacc sends the voice to them
    CUtlVector<CPeerToPeerAddress> m_vecUnk98; // +0x98 client.dll:0x7fc33f adds the address behind it
    CPeerToPeerAddress m_UnkB0; // +0xb0 src: the constructor of its CSteamID expanded at client.dll:0x43e3a, copied at 0x7fc33f
    bool m_bVoiceRecorded; // +0xc0 guess: name; client.dll:0x7fc888, 0x7fcb46
    int m_nVoxGroup; // +0xc4 guess: name; compared with voice_vox (client.dll:0x7fc829, 0x807564)
};
static_assert(sizeof(C_ServerPeerGroup) == 0xc8, "C_ServerPeerGroup size"); // operator delete at client.dll:0x7fbc29
static_assert(offsetof(C_ServerPeerGroup, m_Peers) == 0x58, "C_ServerPeerGroup::m_Peers");
static_assert(offsetof(C_ServerPeerGroup, m_Mutex) == 0x70, "C_ServerPeerGroup::m_Mutex");

extern C_ServerPeerGroup g_ServerPeerGroup; // src: client.dll:0x10b9840
