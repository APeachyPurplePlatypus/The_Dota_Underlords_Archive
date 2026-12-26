#pragma once
// src: RTTI CFogController, fogparams_t (vtable server.dll:0xe244c8, slots 0..2 empty by default);
//      schema (work/schemas/server.dll.json: fogparams_t 0x60 [22 fields], CFogController 0x4a8, base CBaseEntity 0x440)
#include "source2/server_entities.h"

static_assert(offsetof(fogparams_t, dirPrimary) == 0x08, "fogparams_t::dirPrimary");
static_assert(offsetof(fogparams_t, colorPrimaryLerpTo) == 0x1c, "fogparams_t::colorPrimaryLerpTo");
static_assert(offsetof(fogparams_t, skyboxFogFactorLerpTo) == 0x40, "fogparams_t::skyboxFogFactorLerpTo");
static_assert(offsetof(fogparams_t, m_bFogPadding) == 0x5b, "fogparams_t::m_bFogPadding");
static_assert(sizeof(fogparams_t) == 0x60, "fogparams_t size");

class CFogController : public CBaseEntity {
public:
    void Spawn(const CEntityKeyValues* pKV) override; // vtable slot 7 (server.dll:0x3ca2b0)
    void InputStartFogTransition(inputdata_t& data);  // server.dll:0x3cafd0 (data description 0x0537a0)

    fogparams_t m_fog;           // +0x440
    bool m_bUseAngles;           // +0x4a0
    int32_t m_iChangedVariables; // +0x4a4
};
static_assert(offsetof(CFogController, m_fog) == 0x440, "CFogController::m_fog");
static_assert(offsetof(CFogController, m_iChangedVariables) == 0x4a4, "CFogController::m_iChangedVariables");
static_assert(sizeof(CFogController) == 0x4a8, "CFogController size");
