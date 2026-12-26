#pragma once
// src: RTTI .?AVC_ServerVoiceHandler@@ (vtable client.dll:0xe79130); file name of the locks "...\src\game\client\c_servervoice.cpp"
#include <string.h>

#include "client_voice_record.h"
#include "tier0_fastmutex.h"
#include "tier1/utlhashmap_insert.h"
#include "tier1/utlvector.h"

#define SERVER_VOICE_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_servervoice.cpp"

class CCLCMsg_VoiceData;
class CSVCMsg_VoiceData;

struct VoicePacket_t { // guess: name; the head of a recorded packet, the data follows (client.dll:0x8077c0, 0x8071d0)
    VoiceFormat_t m_Format; // +0x00
    int m_nTick;            // +0x18
    int m_nBytes;           // +0x1c
};
static_assert(sizeof(VoicePacket_t) == 0x20, "VoicePacket_t size");

struct SpeakerVoice_t { // guess: name
    float m_flLevel;
    float m_flTime; // the time of the last voice data
};

class C_ServerVoiceHandler : public IVoiceRecordListener {
public:
    int GetVoiceTransmitMode() override;                                                                                    // client.dll:0x807540
    bool OnVoiceRecorded(const VoiceFormat_t* pFormat, const void* pData, int nBytes, const VoiceLevel_t* pLevel) override; // client.dll:0x8075d0

    void OnServerVoice(const CSVCMsg_VoiceData& msg); // src: client.dll:0x807320; guess: name

    CUtlVector<uint8_t> m_Packets; // +0x08
    // volatile: the locking methods of CThreadFastMutex are volatile (tier0_fastmutex.h)
    volatile CThreadFastMutex m_Mutex; // +0x20
    // RULE-EXCEPTION: filler-member, 16 bytes no recorded function reads
    uint8_t m_Unknown30[0x10];
    bool m_bPacketsPending;                          // +0x40 guess: name
    CUtlHashMap<int, SpeakerVoice_t> m_SpeakerVoice; // +0x48 by entity index
};
static_assert(offsetof(C_ServerVoiceHandler, m_Mutex) == 0x20, "C_ServerVoiceHandler::m_Mutex");
static_assert(offsetof(C_ServerVoiceHandler, m_SpeakerVoice) == 0x48, "C_ServerVoiceHandler::m_SpeakerVoice");
static_assert(sizeof(C_ServerVoiceHandler) == 0xa0, "C_ServerVoiceHandler size");

extern ConVarRef voice_loopback; // src: client.dll:0x11690f8
