#pragma once
// src: RTTI CEnvMicrophone; schema (work/schemas/server.dll.json: CEnvMicrophone 0x600, base CPointEntity 0x440);
//      Source SDK envmicrophone.cpp. Own declaration up to m_flSmoothFactor with Spawn declared (the shared
//      server_env_microphone.h is frozen; include/CEnvMicrophone.h belongs to another worker).
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

void FUN_00b38390(CEntityKeyValues* pKV, uint32_t nKeyHash); // src: server.dll:0xb38390 (removes a key from the spawn key values)

// Spawnflags (Source SDK envmicrophone.h)
#define SF_MICROPHONE_SOUND_COMBAT 0x01
#define SF_MICROPHONE_SOUND_WORLD 0x02
#define SF_MICROPHONE_SOUND_PLAYER 0x04
#define SF_MICROPHONE_SOUND_BULLET_IMPACT 0x08
#define SF_MICROPHONE_SOUND_EXPLOSION 0x20

// Sound types (Source SDK soundent.h)
#define SOUND_COMBAT 0x00000001
#define SOUND_WORLD 0x00000002
#define SOUND_PLAYER 0x00000004
#define SOUND_BULLET_IMPACT 0x00000010
#define SOUND_CONTEXT_EXPLOSION 0x02000000

// src: Source SDK mathlib.h clamp template (lower bound first, arguments by const reference)
template <class T>
inline T clamp(T const& val, T const& minVal, T const& maxVal) {
    if (val < minVal)
        return minVal;
    else if (val > maxVal)
        return maxVal;
    else
        return val;
}

class CEnvMicrophone : public CPointEntity {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x830670

    bool m_bDisabled;             // +0x440
    CBaseHandle m_hMeasureTarget; // +0x444
    int32_t m_nSoundMask;         // +0x448
    float m_flSensitivity;        // +0x44c
    float m_flSmoothFactor;       // +0x450
};
static_assert(offsetof(CEnvMicrophone, m_nSoundMask) == 0x448, "CEnvMicrophone::m_nSoundMask");
static_assert(offsetof(CEnvMicrophone, m_flSmoothFactor) == 0x450, "CEnvMicrophone::m_flSmoothFactor");
