// src: RTTI .?AVCSoundControllerImp@@ (vtable server.dll:0xf7c340 slot 12 -> 0x9596c0, twin client.dll:0x89b070);
//      str "Trying to change volume on invalid sound event %s\n";
//      public Source SDK 2013 game/shared/soundenvelope.cpp CSoundControllerImp::SoundFadeOut.
// Canonical recipe: game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).
#include <math.h>

#include "source2/server_sound_patch.h"

extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity);

extern int g_nSoundControllerLogChannel; // src: guess - server.dll:0x1278cd8 / client.dll:0x1152108

// src: Source SDK tier0/basetypes.h
template <class T> inline T MAX(T a, T b) { return a > b ? a : b; }

inline void CSoundEnvelope::SetValue(float value) {
    if (m_target != value) {
        m_forceupdate = true;
    }
    m_current = m_target = value;
    m_rate = 0;
}

inline void CSoundEnvelope::SetTarget(float target, float deltaTime) {
    float deltaValue = target - m_current;
    if (deltaValue && deltaTime > 0) {
        m_target = target;
        m_rate = MAX(fabs(deltaValue / deltaTime), 0.1);
    } else {
        if (target != m_current) {
            m_forceupdate = true;
        }
        SetValue(target);
    }
}

inline void CSoundPatch::ChangeVolume(float flTargetVolume, float deltaTime) {
    flTargetVolume = fpmin(fpmax(flTargetVolume, 0.0f), 1.0f);
    if (deltaTime == 0) {
        m_volume.SetValue(flTargetVolume);
    } else {
        m_volume.SetTarget(flTargetVolume, deltaTime);
    }
}

// server.dll:0x9596c0 (329 B), twin client.dll:0x89b070 (329 B)
void CSoundControllerImp::SoundFadeOut(CSoundPatch* pSound, float range, bool destroyOnFadeout) {
    if (destroyOnFadeout && range == 0.0f) {
        SoundDestroy(pSound);
        return;
    }
    if (pSound->m_guid == 0) {
        if (LoggingSystem_IsChannelEnabled(g_nSoundControllerLogChannel, LS_WARNING)) {
            LoggingSystem_Log(g_nSoundControllerLogChannel, LS_WARNING,
                              "Trying to change volume on invalid sound event %s\n",
                              pSound->m_iszSoundScriptName ? pSound->m_iszSoundScriptName : "");
        }
    } else {
        pSound->ChangeVolume(0.0f, range);
    }
    if (!destroyOnFadeout) {
        ISoundTimeSource* pTime = &g_SoundTimeSource;
        pSound->m_shutdownTime = pTime->GetCurrentTime() + range;
    } else {
        CommandAdd(pSound, range, SOUNDCTRL_DESTROY, 0.0f, 0.0f);
    }
}
