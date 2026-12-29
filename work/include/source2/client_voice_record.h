#pragma once
// Voice data on the client: the record listener that c_peer2peer.cpp and c_servervoicehandler.cpp implement, and the sound
// service calls that play the data. src: client.dll:0x7fc810, 0x7fc870, 0x7fcb90, 0x807320, 0x807540, 0x8075d0
#include <stddef.h>
#include <stdint.h>

#include "tier1/configvalue.h"
#include "tier1/convar.h"

struct VoiceFormat_t { // guess: name; argument 4 of slot 23 of ISoundService
    int m_nFormat;                        // +0x00 VoiceDataFormat_t
    uint32_t m_nSampleRate;               // +0x04
    uint32_t m_nSectionNumber;            // +0x08
    int m_nSequenceBytes;                 // +0x0c
    const char* m_pszDebugName = nullptr; // +0x10 "ServerVoice" at client.dll:0x8073f5
};
static_assert(sizeof(VoiceFormat_t) == 0x18, "VoiceFormat_t size");

struct VoiceLevel_t { // guess: name; argument 5 of slot 1 of the record listener, last argument of slot 23 of ISoundService
    float m_flLevel;       // +0x00
    float m_flUnknown04;   // +0x04
    float m_flUnknown08;   // +0x08
    bool m_bAboveThreshold; // +0x0c guess: name; without it the open microphone sends nothing
    bool m_bUnknown0d;     // +0x0d
    bool m_bMuted;         // +0x0e guess: name; with it the open microphone sends nothing
};

// src: RTTI .?AVC_ServerVoiceHandler@@ (vtable client.dll:0xe79130), .?AVC_ServerPeerGroup@@ (vtable 0xe7d4d8 at +0x50)
class IVoiceRecordListener { // guess: names
public:
    virtual int GetVoiceTransmitMode() = 0; // slot 0: client.dll:0x807540, 0x7fc810
    virtual bool OnVoiceRecorded(const VoiceFormat_t* pFormat, const void* pData, int nBytes, const VoiceLevel_t* pLevel) = 0; // slot 1: client.dll:0x8075d0, 0x7fc870
};

class ISoundService { // src: tier2 interface table entry -> client.dll:0x111bf50
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0; virtual void Slot4() = 0;
    virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0; virtual void Slot8() = 0; virtual void Slot9() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0;
    virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0;
    // slot 23 (+0xb8): client.dll:0x7fcda2, 0x807434; guess: name
    virtual void ProcessVoiceData(uint64_t steamID, int nEntIndex, const VoiceFormat_t* pFormat, const void* pData, uint32_t nBytes,
                                  bool bUnknown, VoiceLevel_t* pLevel) = 0;
    virtual void Slot24() = 0;
    virtual void AddVoiceRecordListener(IVoiceRecordListener* pListener) = 0;    // slot 25 (+0xc8): client.dll:0x7fdb51; guess: name
    virtual void RemoveVoiceRecordListener(IVoiceRecordListener* pListener) = 0; // slot 26 (+0xd0): client.dll:0x7fdca9; guess: name
};
extern ISoundService* g_pSoundService; // src: client.dll:0x111bf50

enum EVoiceRecordMode { VOICE_RECORD_NONE = 0, VOICE_RECORD_OPEN_MIC = 1, VOICE_RECORD_PUSH_TO_TALK = 2 }; // guess: names

struct VoiceRecordButton_t { // guess: name; cleared by client.dll:0x43c20, set by +voicerecord (client.dll:0x7fba30)
    int m_nUnknown00[4];
    bool m_bUnknown10;
    bool m_bUnknown11;
    bool m_bPressed; // +0x12
};
static_assert(sizeof(VoiceRecordButton_t) == 0x14, "VoiceRecordButton_t size");
extern VoiceRecordButton_t g_VoiceRecordButton[4]; // src: client.dll:0x10b97c0; guess: name

extern ConVar cl_voiceenabled;         // src: client.dll:0x1167ee0
extern CConfigValue<int> voice_vox;    // src: client.dll:0x11580d8
extern ConVar mic_listen_while_nonfocused; // src: client.dll:0x1169070
