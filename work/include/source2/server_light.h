#pragma once
// src: RTTI .?AVCLight@@; schema (work/schemas/server.dll.json: CLight 0x458, base CPointEntity 0x440); public Source SDK
//      game/server/lights.h.
#include "server_entities.h"

struct inputdata_t; // variant.h

enum { SF_LIGHT_START_OFF = 1 }; // public Source SDK lights.h

class CLight : public CPointEntity {
public:
    void Use(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value) override; // slot 114, server.dll:0x875ed0 (196 B)
    void InputFadeToPattern(inputdata_t& inputdata); // server.dll:0x876210 (data description 0x875560)
    void FadeThink();                                // server.dll:0x876390 (data description 0x875560)

    int32_t m_iStyle;             // +0x440
    int32_t m_iDefaultStyle;      // +0x444
    CUtlSymbolLarge m_iszPattern; // +0x448
    uint8_t m_iCurrentFade;       // +0x450
    uint8_t m_iTargetFade;        // +0x451
};
static_assert(offsetof(CLight, m_iszPattern) == 0x448, "CLight::m_iszPattern");
static_assert(sizeof(CLight) == 0x458, "CLight size");
