#pragma once
// src: RTTI (.?AVCMultiLightProxy@@ in server.dll); schema (work/schemas/server.dll.json: CMultiLightProxy sizeof 0x480,
//      8 fields, base CLogicalEntity 0x440); datadesc server.dll:0x3cfa00 (str "InputSetLightsBrightnessMultiplier" /
//      "SetLightsBrightnessMultiplier" -> 0x3d0c20, "ApproachBrightnessThink").
// Own declaration on include/w166_base_entity_netvars.h (for CBaseEntity::SetContextThink); the shared
// server_multi_light_proxy.h declares only Spawn and sits on server_entities.h.
#define SOURCE2_NO_GLOBAL_NEW
#include "w166_base_entity_netvars.h"
#include "w165_string_token.h"
#include "w176_entity_io.h"

class CMultiLightProxy : public CLogicalEntity {
public:
    void InputSetLightsBrightnessMultiplier(inputdata_t& inputdata); // server.dll:0x3d0c20
    void ApproachBrightnessThink();                                  // server.dll:0x3d0e80

    CUtlSymbolLarge m_iszLightNameFilter;     // +0x440
    CUtlSymbolLarge m_iszLightClassFilter;    // +0x448
    float m_flLightRadiusFilter;              // +0x450
    float m_flBrightnessDelta;                // +0x454
    bool m_bPerformScreenFade;                // +0x458
    float m_flTargetBrightnessMultiplier;     // +0x45c
    float m_flCurrentBrightnessMultiplier;    // +0x460
    CUtlVectorRaw m_vecLights;                // +0x468..+0x480 (CUtlVector<CHandle<CLight>>)
};
static_assert(offsetof(CMultiLightProxy, m_flTargetBrightnessMultiplier) == 0x45c, "CMultiLightProxy::m_flTargetBrightnessMultiplier");
static_assert(offsetof(CMultiLightProxy, m_vecLights) == 0x468, "CMultiLightProxy::m_vecLights");
static_assert(sizeof(CMultiLightProxy) == 0x480, "CMultiLightProxy size");
