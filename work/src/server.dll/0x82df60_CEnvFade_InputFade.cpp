// src: public Source SDK game/server/env_fade.cpp CEnvFade::InputFade.
#define GAME_DLL
#include "source2/server_env_fade.h"
#include "include/screen_fade.h"

// server.dll:0x82df60 (342 B)
void CEnvFade::InputFade(inputdata_t& inputdata) {
    int fadeFlags = (m_spawnflags & SF_FADE_IN) ? FFADE_IN : FFADE_OUT;
    if (m_spawnflags & SF_FADE_MODULATE)
        fadeFlags |= FFADE_MODULATE;
    if (m_spawnflags & SF_FADE_STAYOUT)
        fadeFlags |= FFADE_STAYOUT;

    if (m_spawnflags & SF_FADE_ONLYONE) {
        if (static_cast<CBaseEntity*>(inputdata.pActivator)->IsNetClient())
            UTIL_ScreenFade(static_cast<CBaseEntity*>(inputdata.pActivator), m_fadeColor.m_Value, m_Duration, m_HoldDuration, fadeFlags);
    } else {
        UTIL_ScreenFadeAll(m_fadeColor.m_Value, m_Duration, m_HoldDuration, fadeFlags | FFADE_PURGE);
    }
    m_OnBeginFade.FireOutput(inputdata.pActivator, this);
}
