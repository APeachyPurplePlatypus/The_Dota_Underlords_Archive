#pragma once
// src: RTTI (.?AVCEnvFade@@ in server.dll), schema CEnvFade; public Source SDK game/server/env_fade.cpp.
#include <stddef.h>
#include <stdint.h>
#include "server_entities.h"
#include "entity_io.h"
#include "network_color32.h"

// src: public Source SDK env_fade.cpp SF_FADE_*
enum { SF_FADE_IN = 0x0001, SF_FADE_MODULATE = 0x0002, SF_FADE_ONLYONE = 0x0004, SF_FADE_STAYOUT = 0x0008 };

class CEnvFade : public CLogicalEntity {
public:
    typedef CEnvFade ThisClass;

    CEnvFade();                             // server.dll:0x82e590
    void InputFade(inputdata_t& inputdata); // server.dll:0x82df60 (data description 0x82dca0)

    CNetworkColor32(m_fadeColor);   // +0x440
    float m_Duration;               // +0x444
    float m_HoldDuration;           // +0x448
    CEntityIOOutput m_OnBeginFade;  // +0x450
};
static_assert(offsetof(CEnvFade, m_fadeColor) == 0x440, "CEnvFade::m_fadeColor");
static_assert(offsetof(CEnvFade, m_Duration) == 0x444, "CEnvFade::m_Duration");
static_assert(offsetof(CEnvFade, m_HoldDuration) == 0x448, "CEnvFade::m_HoldDuration");
static_assert(offsetof(CEnvFade, m_OnBeginFade) == 0x450, "CEnvFade::m_OnBeginFade");
static_assert(sizeof(CEnvFade) == 0x478, "CEnvFade size");
