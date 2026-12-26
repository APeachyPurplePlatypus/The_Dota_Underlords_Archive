// src: server.dll:0x9571a0, client.dll:0x8989c0; str "Trying to change pitch on invalid sound event %s\n";
//      public Source SDK 2013 game/shared/soundenvelope.cpp CSoundPatch::ChangePitch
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

void CSoundPatch::ChangePitch(float pitchTarget, float deltaTime) {
    if (m_guid == 0) {
        if (LoggingSystem_IsChannelEnabled(g_nSoundControllerLogChannel, LS_WARNING)) {
            LoggingSystem_Log(g_nSoundControllerLogChannel, LS_WARNING, "Trying to change pitch on invalid sound event %s\n",
                              m_iszSoundScriptName ? m_iszSoundScriptName : "");
        }
        return;
    }
    m_pitch.SetTarget(pitchTarget, deltaTime);
    if (deltaTime == 0) {
        m_pitch.SetValue(pitchTarget);
    } else {
        m_pitch.SetTarget(pitchTarget, deltaTime);
    }
}
