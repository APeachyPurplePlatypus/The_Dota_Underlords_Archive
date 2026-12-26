#pragma once
// src: RTTI (.?AVC_EnvSky@@, .?AVC_BaseModelEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_EnvSky, sizeof 1840, 9 fields)
// Canonical Source 2 C_EnvSky header (reads client_entities.h, client_dac_worldparticles.h, client_dac_input.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_networkvar.h"
#include "client_dac_worldparticles.h"
#include "client_dac_input.h"

struct CEnvSkyDelegate {
    void* m_pObject;
    void (*m_pFunction)();
};
static_assert(sizeof(CEnvSkyDelegate) == 0x10, "CEnvSkyDelegate size");

struct CEnvSkyClassInfoView {
    uint8_t m_Opaque00[0x58];    // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque CEntityClassInfo before component table (+0x58)
    uint16_t* m_pComponentSlots; // +0x58
};

struct CEnvSkyEntityIdentityView {
    uint8_t* m_pComponentBase;          // +0x00
    CEnvSkyClassInfoView* m_pClassInfo; // +0x08
};

struct CEnvSkyRenderComponent {
    void* RegisterRenderCallback(CEnvSkyDelegate* pDelegate, int32_t nFlags); // src: client.dll:0x2527e0
};

extern int32_t g_nEnvSkyRenderComponentIdx; // src: client.dll:0x10a99c0

extern void EnvSky_EntityInstanceSpawn(CEntityInstance* pEnt, CEntityKeyValues* pKV); // src: client.dll:0xa69540
extern void EnvSky_OnRenderCallback();                                                // src: client.dll:0x2772c0

class C_EnvSky : public C_BaseModelEntity {
public:
    // inline constructor: schema class ops client.dll:0x277a90 (networked members zeroed by their constructors)
    C_EnvSky() {
        m_bEnabled = true;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void UpdateOnRemove() override; // client.dll:0x276e40

    CDacWpStrongHandle m_hSkyMaterial;          // +0x06e8 (1768)
    CNetworkVarBase<bool> m_bStartDisabled;     // +0x06f0 (1776)
    CNetworkColor32 m_vTintColor;               // +0x06f1..+0x06f5 (1777, unaligned Color)
    CNetworkVarBase<int32_t> m_nFogType;        // +0x06f8 (1784)
    CNetworkVarBase<float> m_flFogMinStart;     // +0x06fc (1788)
    CNetworkVarBase<float> m_flFogMinEnd;       // +0x0700 (1792)
    CNetworkVarBase<float> m_flFogMaxStart;     // +0x0704 (1796)
    CNetworkVarBase<float> m_flFogMaxEnd;       // +0x0708 (1800)
    CNetworkVarBase<bool> m_bEnabled;           // +0x070c (1804)
    bool m_bSkyObjectCreated = false;           // +0x070d guess: non-schema flag zeroed together with m_bEnabled = true (16-bit store of 1)
    uint8_t m_nAlign70E[2];                     // +0x070e
    QAngle m_angSky;                            // +0x0710 guess: name; the rotation given together with the sky (client.dll:0x27713e)
    uint32_t m_nAlign71C;                       // +0x071c
    void* m_hRenderCallback = nullptr;          // +0x0720
    class CSceneObject* m_pSkySceneObject = nullptr; // +0x0728 guess: name; destroyed by UpdateOnRemove (client.dll:0x276e40)

    ~C_EnvSky() override;               // src: client.dll:0x276cf0
    void OnPostData();                  // src: client.dll:0x276dc0
    void OnSpawn(CEntityKeyValues* pKV);// src: client.dll:0x276f90
    // guess: name; takes the whole sky from an owner that is not networked with it (caller client.dll:0x5d11ad)
    void SetSky(const CWeakHandle<struct InfoForResourceTypeIMaterial2>& hSkyMaterial, const QAngle& angSky, Color tintColor, // src: client.dll:0x276fe0
                int nFogType, float flFogMinStart, float flFogMinEnd, float flFogMaxStart, float flFogMaxEnd);
    void SkyStateChanged();             // client.dll:0x277250, the field change callback "SkyStateChanged" (0x277bd0)
};
static_assert(offsetof(C_EnvSky, m_hSkyMaterial) == 0x6e8, "C_EnvSky::m_hSkyMaterial");
static_assert(offsetof(C_EnvSky, m_bStartDisabled) == 0x6f0, "C_EnvSky::m_bStartDisabled");
static_assert(offsetof(C_EnvSky, m_nFogType) == 0x6f8, "C_EnvSky::m_nFogType");
static_assert(offsetof(C_EnvSky, m_bEnabled) == 0x70c, "C_EnvSky::m_bEnabled");
static_assert(offsetof(C_EnvSky, m_hRenderCallback) == 0x720, "C_EnvSky::m_hRenderCallback");
static_assert(sizeof(C_EnvSky) == 1840, "C_EnvSky size");
