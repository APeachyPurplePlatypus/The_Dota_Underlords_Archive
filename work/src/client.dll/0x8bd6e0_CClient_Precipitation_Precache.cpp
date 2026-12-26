// src: RTTI (.?AVCClient_Precipitation@@ in client.dll); client.dll:0x8bd6e0 (CClient_Precipitation::Precache, 717 B)
//      str "particles/rain_storm_fx/rain_storm.vpcf", ..., "Attempted to find unknown particle system \"%s\"\n"
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/client_info_visibility_box.h"

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* pszPath);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

class IModelResourcePrecacher {
public:
    virtual void Slot0();
    virtual void PrecacheResource(const char* pszPath, void* pCallback); // slot 1 (+0x08)
    virtual void AddParticleSystem(const char* pszPath);                 // slot 2 (+0x10)
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsSkippingPrecache();                                   // slot 5 (+0x28)
};

struct CClientPrecipPrecacheContext {
    CEntityKeyValues* m_pKeyValues;            // +0x00
    void* m_pWorldContext;                     // +0x08
    IModelResourcePrecacher* m_pManifest;      // +0x10
};

struct CClientPrecipManifestOwner {
    void* m_pVTable;                           // +0x00
    IModelResourcePrecacher* m_pManifest;      // +0x08
};
extern CClientPrecipManifestOwner* g_pClientPrecipManifestOwner; // src: client.dll:0x111b040

extern void ClientPrecipEntityInstancePrecache(CEntityInstance* pEnt, CClientPrecipPrecacheContext* pCtx); // src: client.dll:0xa68790
void PrecacheModelResource(const char* pszModelName, IModelResourcePrecacher* pPrecacher); // src: client.dll:0x261480

static inline void PrecacheParticleSystemChecked(const char* pszName, IModelResourcePrecacher* pManifest) {
    if (!pManifest) {
        pManifest = g_pClientPrecipManifestOwner->m_pManifest;
    }
    if (pManifest->IsSkippingPrecache()) {
        return;
    }
    if (!V_GetFileExtension(pszName) && !V_GetFileExtension(pszName)) {
        Warning("Attempted to find unknown particle system \"%s\"\n", pszName);
        return;
    }
    pManifest->AddParticleSystem(pszName);
}

class CClient_Precipitation : public C_BaseEntity {
public:
    void Precache(CClientPrecipPrecacheContext* pCtx); // src: client.dll:0x8bd6e0 (717 B)
};

static inline const char* GetEntityKVString(CEntityKeyValues* pKV, uint32_t nKeyHash, const char* pszDefault) {
    const CEntityKeyValues::KeyValueInfo_t& val = GetEntityKeyValue(pKV, nKeyHash);
    if (val.m_nType == 0x1e) {
        const char* psz = static_cast<const char*>(val.m_pValue);
        if (psz && psz[0] != '\0') {
            return psz;
        }
    }
    return pszDefault;
}

void CClient_Precipitation::Precache(CClientPrecipPrecacheContext* pCtx) {
    ClientPrecipEntityInstancePrecache(this, pCtx);
    const char* pszModel = GetEntityKVString(pCtx->m_pKeyValues, 0xc8bfbc06u, "");
    PrecacheModelResource(pszModel, pCtx->m_pManifest);

    pCtx->m_pManifest->AddParticleSystem("particles/rain_storm_fx/rain_storm.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_storm_fx/rain_storm_screen.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_storm_fx/rain_storm_outer.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_fx/rain.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_fx/rain_outer.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_fx/ash.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_fx/precipitation_ash.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_fx/ash_outer.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_fx/bugs_precipitation.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_fx/bugs_precipitation_outer.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_fx/smoke_precipitation.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_fx/smoke_precipitation_screen.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_fx/smoke_precipitation_outer.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_fx/xen_spore_precipitation.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_fx/xen_spore_precipitation_outer.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_fx/dust_motes_precipitation.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_fx/dust_motes_precipitation_outer.vpcf");
    pCtx->m_pManifest->AddParticleSystem("particles/rain_fx/flying_embers.vpcf");

    PrecacheParticleSystemChecked("particles/rain_fx/ground_fog.vpcf", pCtx->m_pManifest);
    PrecacheParticleSystemChecked("particles/rain_fx/ground_fog_none.vpcf", pCtx->m_pManifest);
}
