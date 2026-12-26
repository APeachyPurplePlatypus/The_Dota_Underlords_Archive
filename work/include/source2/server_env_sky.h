#pragma once
// src: RTTI (.?AVCEnvSky@@ in server.dll); schema (work/schemas/server.dll.json: CEnvSky 0x680, base CBaseModelEntity 0x638);
//      str "env_sky" / "CEnvSky" / "Draws the 2D skybox", "Enable", "Disable" (entity class getter server.dll:0x3b7c70);
//      datadesc server.dll:0x3b8010 (m_DataMap server.dll:0x11537d0).
// Source 2 server CEnvSky entity header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "variant.h"

class CEntityInstance;
struct datamap_t;

class CEnvSky : public CBaseModelEntity {
public:
    CEnvSky(); // server.dll:0x3b84a0
    static datamap_t m_DataMap; // src: server.dll:0x11537d0 (CEnvSky data description map)

    // src: server.dll:0x3b8790 ("Enable") / 0x3b87d0 ("Disable") bound in server.dll:0x3b7c70 through invoker 0x3c67e0.
    // guess: method names (Input + input table name).
    void InputEnable(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value);
    void InputDisable(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value);

    void* m_hSkyMaterial;   // src: schema +0x638
    bool m_bStartDisabled;  // src: schema +0x640
    Color m_vTintColor;     // src: schema +0x641
    int32_t m_nFogType;     // src: schema +0x648
    float m_flFogMinStart;  // src: schema +0x64c
    float m_flFogMinEnd;    // src: schema +0x650
    float m_flFogMaxStart;  // src: schema +0x654
    float m_flFogMaxEnd;    // src: schema +0x658
    bool m_bEnabled;        // src: schema +0x65c
    uint8_t m_unknown660[0x10]; // +0x660 not in the schema, not set by the constructor
    void* m_pUnknown670;        // +0x670 zeroed by the constructor 0x3b84a0
    void* m_pUnknown678;        // +0x678 likewise
};
static_assert(sizeof(CEnvSky) == 0x680, "CEnvSky size");
static_assert(offsetof(CEnvSky, m_hSkyMaterial) == 0x638, "CEnvSky::m_hSkyMaterial");
static_assert(offsetof(CEnvSky, m_bStartDisabled) == 0x640, "CEnvSky::m_bStartDisabled");
static_assert(offsetof(CEnvSky, m_nFogType) == 0x648, "CEnvSky::m_nFogType");
static_assert(offsetof(CEnvSky, m_bEnabled) == 0x65c, "CEnvSky::m_bEnabled");
