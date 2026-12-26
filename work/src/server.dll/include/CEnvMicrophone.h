#pragma once
// src: RTTI (.?AVCEnvMicrophone@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvMicrophone 0x600 [17 fields], base CPointEntity 0x440);
//      reads server_entities.h read-only.
// Own copy of work/include/source2/server_env_microphone.h with the input handlers added (shared header is frozen).

#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_entities.h"

namespace EnvMicrophoneDetail {

void BaseEntityActivate(CBaseEntity* pSelf); // src: server.dll:0x7d8a60

} // namespace EnvMicrophoneDetail

// ---- CEnvMicrophone (schema server.dll.json: sizeof 0x600, 17 fields, base CPointEntity 0x440) ----
class CEnvMicrophone : public CPointEntity {
public:
    void Activate();     // server.dll:0x830a60 (27 B)
    void ActivateImpl(); // src: server.dll:0x830a80
    void InputEnable();  // server.dll:0x830cf0 (118 B, chained)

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
    CEntityOutput m_SoundLevel;      // +0x480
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
