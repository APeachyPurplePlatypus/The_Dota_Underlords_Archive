#pragma once
// The voice data of a CMsgVoiceAudio (netmessages.proto) for the sound service.
#include "client_voice_record.h"
#include "netmessages.pb.h"

// src: expanded at client.dll:0x7fcd2b and 0x807353; guess: name
inline const char* GetVoiceAudio(const CMsgVoiceAudio& audio, VoiceFormat_t* pFormat, uint32_t* pnBytes) {
    const char* pData;
    if (audio.format() == VOICEDATA_FORMAT_STEAM) {
        pFormat->m_nFormat = 0;
        pData = audio.voice_data().data();
        *pnBytes = static_cast<uint32_t>(audio.voice_data().size());
    } else {
        pData = nullptr;
        *pnBytes = 0;
    }
    pFormat->m_nSampleRate = audio.sample_rate();
    pFormat->m_nSectionNumber = audio.section_number();
    pFormat->m_nSequenceBytes = audio.sequence_bytes();
    return pData;
}
