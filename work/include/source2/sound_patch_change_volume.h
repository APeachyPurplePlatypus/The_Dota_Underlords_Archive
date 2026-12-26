#pragma once
// CSoundPatch::ChangeVolume as CSoundControllerImp::Play and SoundChangeVolume expand it.
// src: public Source SDK 2013 game/shared/soundenvelope.cpp; str (the invalid sound event warning) at server.dll:0xf753c0.
#include <math.h>

#include "server_sound_patch.h"

extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity);

extern int g_nSoundControllerLogChannel; // guess: name; src: server.dll:0x1278cd8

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
    if (m_guid == 0) {
        if (LoggingSystem_IsChannelEnabled(g_nSoundControllerLogChannel, LS_WARNING)) {
            LoggingSystem_Log(g_nSoundControllerLogChannel, LS_WARNING, "Trying to change volume on invalid sound event %s\n",
                              m_iszSoundScriptName ? m_iszSoundScriptName : "");
        }
        return;
    }
    flTargetVolume = fpmin(fpmax(flTargetVolume, 0.0f), 1.0f);
    if (deltaTime == 0) {
        m_volume.SetValue(flTargetVolume);
    } else {
        m_volume.SetTarget(flTargetVolume, deltaTime);
    }
}
