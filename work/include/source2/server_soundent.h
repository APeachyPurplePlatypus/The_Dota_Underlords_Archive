#pragma once
// src: RTTI .?AVCSoundEnt@@; schema (work/schemas/server.dll.json: CSoundEnt 0x1e50 [4 fields], base CPointEntity
//      0x440; CSound 0x34 [12 fields]); SDK soundent.h; schema class ops server.dll:0x447080 (op 0 registers
//      CSound[128], element size 0x34, align 4).

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

#define MAX_WORLD_SOUNDS_MP 128 // src: SDK soundent.h; element count passed to FindType_FixedArray (0x447080)

// src: public Source SDK soundent.h
#define SOUNDLIST_EMPTY -1
#define SOUND_NEVER_EXPIRE 0
enum {
    SOUND_PLAYER = 0x0004,
    SOUND_DANGER = 0x0008,
};
enum { SOUNDENT_CHANNEL_UNSPECIFIED = 0 };

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

class CSound {
public:
    void SetSoundOrigin(const Vector& vecOrigin) { m_vecOrigin = vecOrigin; } // public Source SDK soundent.h
    int SoundType() const { return m_iType; }                                 // public Source SDK soundent.h
    void SetDuration(float flDuration); // guess: name; expanded in server.dll:0x955770 and 0x956460

    CHandle<CBaseEntity> m_hOwner;  // +0x00
    CHandle<CBaseEntity> m_hTarget; // +0x04
    int32_t m_iVolume;              // +0x08
    float m_flOcclusionScale;       // +0x0c
    int32_t m_iType;                // +0x10
    int32_t m_iNextAudible;         // +0x14
    float m_flExpireTime;           // +0x18
    int16_t m_iNext;                // +0x1c
    bool m_bNoExpirationTime;       // +0x1e
    int32_t m_ownerChannelIndex;    // +0x20
    Vector m_vecOrigin;             // +0x24
    bool m_bHasOwner;               // +0x30
};
static_assert(offsetof(CSound, m_vecOrigin) == 0x24, "CSound::m_vecOrigin");
static_assert(sizeof(CSound) == 0x34, "CSound size");

class CSoundEnt : public CPointEntity {
public:
    CSoundEnt(); // server.dll:0x953760 (schema class ops 0x447080)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void OnRestore() override; // server.dll:0x9540f0; public Source SDK soundent.cpp

    // src: server.dll:0x955770; public Source SDK soundent.h (there without a result; CAISound keeps the index)
    static int InsertSound(int iType, const Vector& vecOrigin, int iVolume, float flDuration, CBaseEntity* pOwner = nullptr,
                           int soundChannelIndex = SOUNDENT_CHANNEL_UNSPECIFIED, CBaseEntity* pSoundTarget = nullptr);
    int IAllocSound();                                                // public Source SDK soundent.h, expanded in 0x955770
    int FindOrAllocateSound(CBaseEntity* pOwner, int soundChannelIndex); // public Source SDK soundent.h, expanded in 0x955770
    void FreeSound(int iSound, int iPrevious);                        // public Source SDK soundent.h, expanded in 0x9566f0
    int FindSoundOfOwner(CBaseEntity* pOwner); // guess: name; the walk expanded in 0x956460 and 0x9566f0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // guess: name (inlined into op 0 of the class ops)

    int32_t m_iFreeSound;                    // +0x440
    int32_t m_iActiveSound;                  // +0x444
    int32_t m_cLastActiveSounds;             // +0x448
    CSound m_SoundPool[MAX_WORLD_SOUNDS_MP]; // +0x44c
};
static_assert(offsetof(CSoundEnt, m_SoundPool) == 0x44c, "CSoundEnt::m_SoundPool");
static_assert(sizeof(CSoundEnt) == 0x1e50, "CSoundEnt size");
