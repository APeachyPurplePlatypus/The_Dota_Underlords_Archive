#pragma once
// src: RTTI CColorCorrection; schema (work/schemas/server.dll.json: CColorCorrection 0x580, base CBaseEntity 0x440);
//      Source SDK (CS:GO) color_correction.cpp; think context token("ColorCorrectionFadeOutThink") = 0x6eff12db read
//      from server.dll .rdata 0xfb6ef4.
// Own declaration up to m_flCurWeight; networked members are networked variables (networkvar.h).
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_entities.h"
#include "networkvar.h"
#include "w165_string_token.h"

void FUN_003a5ac0(CBaseEntity* pEnt, float flNextThinkTime, CThinkContextToken context); // src: server.dll:0x3a5ac0 (SetNextThink core)

class CColorCorrection : public CBaseEntity {
public:
    typedef CColorCorrection ThisClass;

    void InputDisable(inputdata_t& inputdata); // server.dll:0x807f60

    void FadeOut();

    CNetworkVar(float, m_flFadeInDuration);  // +0x440
    CNetworkVar(float, m_flFadeOutDuration); // +0x444
    float m_flStartFadeInWeight;             // +0x448
    float m_flStartFadeOutWeight;            // +0x44c
    float m_flTimeStartFadeIn;               // +0x450
    float m_flTimeStartFadeOut;              // +0x454
    CNetworkVar(float, m_flMaxWeight);       // +0x458
    bool m_bStartDisabled;                   // +0x45c
    CNetworkVar(bool, m_bEnabled);           // +0x45d
    CNetworkVar(bool, m_bMaster);            // +0x45e
    CNetworkVar(bool, m_bClientSide);        // +0x45f
    CNetworkVar(bool, m_bExclusive);         // +0x460
    CNetworkVar(float, m_MinFalloff);        // +0x464
    CNetworkVar(float, m_MaxFalloff);        // +0x468
    CNetworkVar(float, m_flCurWeight);       // +0x46c
};
static_assert(offsetof(CColorCorrection, m_flStartFadeOutWeight) == 0x44c, "CColorCorrection::m_flStartFadeOutWeight");
static_assert(offsetof(CColorCorrection, m_bEnabled) == 0x45d, "CColorCorrection::m_bEnabled");
static_assert(offsetof(CColorCorrection, m_bClientSide) == 0x45f, "CColorCorrection::m_bClientSide");
static_assert(offsetof(CColorCorrection, m_flCurWeight) == 0x46c, "CColorCorrection::m_flCurWeight");
