#pragma once
// src: RTTI (.?AVCEnvMicrophone@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvMicrophone 0x600 [17 fields], base CPointEntity 0x440);
//      reads server_entities.h read-only.
// Standalone Source 2 server CEnvMicrophone header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "entity_io.h"

class CSound;

namespace EnvMicrophoneDetail {

void BaseEntityActivate(CBaseEntity* pSelf); // src: server.dll:0x7d8a60

} // namespace EnvMicrophoneDetail

// ---- CEnvMicrophone (schema server.dll.json: sizeof 0x600, 17 fields, base CPointEntity 0x440) ----
class CEnvMicrophone : public CPointEntity {
public:
    void Think() override;                      // server.dll:0x831160 (753 B, chained)
    bool CanHearSound(CSound* pSound, float& flVolume); // server.dll:0x830ef0; public Source SDK envmicrophone.cpp
    void Activate();     // server.dll:0x830a60 (27 B)
    void Activate(int nActivateType); // server.dll:0x830820 (562 B, slot 9)
    void ActivateImpl(); // src: server.dll:0x830a80

    bool m_bDisabled;                // +0x440
    CBaseHandle m_hMeasureTarget;    // +0x444
    int32_t m_nSoundMask;            // +0x448
    float m_flSensitivity;           // +0x44c
    float m_flSmoothFactor;          // +0x450
    float m_flMaxRange;              // +0x454
    CUtlSymbolLarge m_iszSpeakerName;// +0x458
    CBaseHandle m_hSpeaker;          // +0x460
    bool m_bAvoidFeedback;           // +0x464
    int32_t m_iSpeakerDSPPreset;     // +0x468
    CUtlSymbolLarge m_iszListenFilter;// +0x470
    CBaseHandle m_hListenFilter;     // +0x478
    uint32_t m_nListenFilterAlign;   // +0x47c
    CEntityOutputTemplate<float> m_SoundLevel; // +0x480
    CEntityOutput m_OnRoutedSound;   // +0x4a8
    CEntityOutput m_OnHeardSound;    // +0x4d0
    char m_szLastSound[256];         // +0x4f8
    int32_t m_iLastRoutedFrame;      // +0x5f8
    int32_t m_nMicrophoneTailAlign;  // +0x5fc
};
static_assert(offsetof(CEnvMicrophone, m_bDisabled) == 0x440, "CEnvMicrophone::m_bDisabled");
static_assert(offsetof(CEnvMicrophone, m_iszSpeakerName) == 0x458, "CEnvMicrophone::m_iszSpeakerName");
static_assert(offsetof(CEnvMicrophone, m_SoundLevel) == 0x480, "CEnvMicrophone::m_SoundLevel");
static_assert(offsetof(CEnvMicrophone, m_szLastSound) == 0x4f8, "CEnvMicrophone::m_szLastSound");
static_assert(offsetof(CEnvMicrophone, m_iLastRoutedFrame) == 0x5f8, "CEnvMicrophone::m_iLastRoutedFrame");
static_assert(sizeof(CEnvMicrophone) == 0x600, "CEnvMicrophone size");
