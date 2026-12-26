#pragma once
// src: public Source SDK (dota branch) game/shared/shareddefs.h EmitSound_t, game/shared/SoundEmitterSystem.cpp; offsets from the
//      constructor expanded in server.dll:0x952e70. Include server_entities.h first.
#include "source2/entityindex.h"
#include "source2/snd_op_event_guid.h"

// src: public Source SDK recipientfilter.h; expanded in server.dll:0x952e70, which narrows nothing by the sound name
inline CPASAttenuationFilter::CPASAttenuationFilter(CBaseEntity* entity, const char* lookupSound)
    : CPASFilter(entity->GetSoundEmissionOrigin()) {}

struct EmitSound_t {
    EmitSound_t()
        : m_nChannel(0), m_pSoundName(nullptr), m_flVolume(1.0f), m_SoundLevel(0), m_nFlags(0), m_nPitch(100), m_pOrigin(nullptr),
          m_flSoundTime(0.0f), m_pflSoundDuration(nullptr), m_bEmitCloseCaption(true), m_bWarnOnMissingCloseCaption(false),
          m_bWarnOnDirectWaveReference(false), m_nSpeakerEntity(-1), m_nUnknown40(0), m_pUnknown48(nullptr), m_pUnknown50(nullptr),
          m_nSoundEventGuid(0), m_nGender(0) {}

    int m_nChannel;                         // +0x00
    const char* m_pSoundName;               // +0x08
    float m_flVolume;                       // +0x10
    int m_SoundLevel;                       // +0x14
    int m_nFlags;                           // +0x18
    int m_nPitch;                           // +0x1c
    const Vector* m_pOrigin;                // +0x20
    float m_flSoundTime;                    // +0x28
    float* m_pflSoundDuration;              // +0x30
    bool m_bEmitCloseCaption;               // +0x38
    bool m_bWarnOnMissingCloseCaption;      // +0x39
    bool m_bWarnOnDirectWaveReference;      // +0x3a
    int m_nSpeakerEntity;                   // +0x3c
    // The public SDK has m_UtlVecSoundOrigin and m_hSoundScriptHandle here. server.dll:0x952e70 clears these members but frees
    // nothing at the end, so there is no vector; guess: types
    int m_nUnknown40;                       // +0x40
    void* m_pUnknown48;                     // +0x48
    void* m_pUnknown50;                     // +0x50
    int m_nSoundEventGuid;                  // +0x58 server.dll:0x952180 takes it instead of a new event; guess: name
    uint8_t m_nGender;                      // +0x5c a gender_t for IHostUtils::MapGenderToToken, 0 for none
};
static_assert(offsetof(EmitSound_t, m_flSoundTime) == 0x28, "EmitSound_t::m_flSoundTime");
static_assert(offsetof(EmitSound_t, m_nSpeakerEntity) == 0x3c, "EmitSound_t::m_nSpeakerEntity");

class CSoundEmitterSystem { // public Source SDK SoundEmitterSystem.cpp
public:
    SndOpEventGuid_t EmitSound(IRecipientFilter& filter, CEntityIndex iEntIndex, const EmitSound_t& ep); // src: server.dll:0x952180
};
extern CSoundEmitterSystem g_SoundEmitterSystem;
