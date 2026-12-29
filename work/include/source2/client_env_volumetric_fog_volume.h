#pragma once
// src: schema (work/schemas/client.dll.json: C_EnvVolumetricFogVolume sizeof 0x508 [7 fields])
//      RTTI (.?AVC_EnvVolumetricFogVolume@@ in client.dll:0x289a80, 0x289d30)
// Canonical Source 2 C_EnvVolumetricFogVolume header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class IVolumetricFogSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void AddFogVolume(uint32_t hEnt, const Vector& vMins, const Vector& vMaxs, const Vector& vScale,
                              float flStrength, float flFalloffExponent, bool bSphericalFalloff); // slot 6 (+0x30) guess: name (client.dll:0x289cff)
    virtual void RemoveFogVolume(uint32_t hEnt); // slot 7 (+0x38)
};

class IVolumetricFogSceneWorld {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42();
    virtual IVolumetricFogSystem* GetFogSystem(int32_t nIndex); // slot 43 (+0x158)
};

class IVolumetricFogRendererMgr {
public:
    virtual IVolumetricFogSceneWorld* GetActiveSceneWorld(); // slot 0 (+0x00)
};

extern IVolumetricFogRendererMgr* g_pVolFogRendererMgr; // src: client.dll:0x118dae0
extern void VolFog_EntityPreSpawn(CEntityInstance* pEnt, CEntityKeyValues* pKV); // src: client.dll:0xa69540
extern void VolFog_BasePostDataUpdate(C_BaseEntity* pEnt, DataUpdateType_t updateType); // src: client.dll:0x7c6d60
extern void VolFog_BaseUpdateOnRemove(C_BaseEntity* pEnt);                       // src: client.dll:0x7c56c0

class C_EnvVolumetricFogVolume : public C_BaseEntity {
public:
    // inline constructor: schema class ops client.dll:0x289db0 (store order)
    C_EnvVolumetricFogVolume() {
        m_vBoxMins.x = m_vBoxMins.y = m_vBoxMins.z = 0.0f;
        m_vBoxMaxs.x = m_vBoxMaxs.y = m_vBoxMaxs.z = 0.0f;
        m_bStartDisabled = false;
        m_flStrength = 0.0f;
        m_nFalloffShape = 0;
        m_flFalloffExponent = 0.0f;
        m_bActive = true;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    bool m_bActive;                 // +0x04d8 (schema span 4 B)
    uint8_t m_nActiveAlign[3];      // +0x04d9..+0x04dc
    Vector m_vBoxMins;              // +0x04dc
    Vector m_vBoxMaxs;              // +0x04e8
    bool m_bStartDisabled;          // +0x04f4 (schema span 4 B)
    uint8_t m_nStartAlign[3];       // +0x04f5..+0x04f8
    float m_flStrength;             // +0x04f8
    int32_t m_nFalloffShape;        // +0x04fc
    float m_flFalloffExponent;      // +0x0500 (schema span 8 B)
    uint32_t m_nTailAlign;          // +0x0504

    void OnPreSpawn(CEntityKeyValues* pKV); // src: client.dll:0x289a80
    void PostDataUpdate(DataUpdateType_t updateType); // slot 8, src: client.dll:0x289b70
    void UpdateOnRemove();                  // src: client.dll:0x289d30
    void InputDisable(struct inputdata_t& inputdata); // src: client.dll:0x289ad0 (data description 0x2895e0, "Disable")
};
static_assert(offsetof(C_EnvVolumetricFogVolume, m_bActive) == 0x4d8, "C_EnvVolumetricFogVolume::m_bActive");
static_assert(offsetof(C_EnvVolumetricFogVolume, m_vBoxMins) == 0x4dc, "C_EnvVolumetricFogVolume::m_vBoxMins");
static_assert(offsetof(C_EnvVolumetricFogVolume, m_bStartDisabled) == 0x4f4, "C_EnvVolumetricFogVolume::m_bStartDisabled");
static_assert(offsetof(C_EnvVolumetricFogVolume, m_flFalloffExponent) == 0x500, "C_EnvVolumetricFogVolume::m_flFalloffExponent");
static_assert(sizeof(C_EnvVolumetricFogVolume) == 0x508, "C_EnvVolumetricFogVolume size");
