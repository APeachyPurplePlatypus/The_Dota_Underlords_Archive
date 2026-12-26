// src: RTTI (.?AVC_BaseModelEntity@@ in client.dll, vtable 0xe1f1c8;
//      .?AVC_EnvDeferredLight@@, vtable 0xe1a3c0; .?AVCDeferredLightBase@@, vtable 0xe1a310;
//      str "precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n" @ 0xe8d370)
// Schema provenance: work/schemas/client.dll.json C_BaseModelEntity (0x6e8), CDeferredLightBase (0x190), C_EnvDeferredLight (0x8a0)
// Reconstructed Source 2 C_BaseModelEntity (1 RVA) & C_EnvDeferredLight (3 RVAs) virtual methods:
//   C_BaseModelEntity: UpdateModelFadeScale (0x5ffa80, 85 B, slot 205).
//   C_EnvDeferredLight: GetLightOrigin (0x5c7550, 34 B, CDeferredLightBase slot 3), Precache (0x5c8110, 116 B, slot 5).
//   C_EnvDeferredLight::UpdateOnRemove (0x5c7580, 324 B, slot 10): link-time (/GL) with CRenderCallbackManager::Remove 0x2d2ee0.
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3 /fp:fast`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_beam.h" // IBeamGlowManager
#include "../../include/source2/client_render_callbacks.h"
#include "../../include/source2/interfaces/iscenesystem.h"
#define CLIENT_DLL
#include "../../include/source2/entity_spawner.h" // GetEntityRefEHandle
#include "../../include/source2/client_env_deferred_light.h"

extern "C" __declspec(dllimport) const char* V_GetFileExtension(const char* pszPath);
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

class IDeferredLightRenderSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void FlushDeferredState(); // slot 22 (+0xb0)
};
extern IDeferredLightRenderSystem* g_pDeferredLightRenderSystem; // src: client.dll:0x111bb40

class IResourcePrecacheManifest {
public:
    virtual void v00(); virtual void v01();
    virtual void AddMaterialResource(const char* pszPath); // slot 2 (+0x10)
};

struct CEntityPrecacheContext {
    void* m_pEntitySystem;                    // +0x00
    void* m_pWorldContext;                    // +0x08
    IResourcePrecacheManifest* m_pManifest;   // +0x10
};

struct CDefaultPrecacheOwner {
    void* m_pVTable;                          // +0x00
    IResourcePrecacheManifest* m_pManifest;   // +0x08
};
extern CDefaultPrecacheOwner* g_pDefaultPrecacheOwner; // src: client.dll:0x111b040

struct CLightEntityHelpers {
    static void CalcSceneNodeAbsOrigin(CGameSceneNode* pNode);              // src: client.dll:0x259a60
    static void EntityInstancePrecache(CEntityInstance* pEnt, void* pCtx);  // src: client.dll:0xa68790
    static void BaseModelUpdateRenderA(C_BaseModelEntity* pEnt);            // src: client.dll:0x5de1f0
    static void BaseModelUpdateRenderB(C_BaseModelEntity* pEnt);            // src: client.dll:0x602110
};

// client.dll:0x5ffa80 (85 B, C_BaseModelEntity slot 205)
void C_BaseModelEntity::UpdateModelFadeScale() {
    float flScale = GetFadeScaleVal();
    if (flScale != m_flFadeScale) {
        m_flFadeScale = flScale;
    }
    OnShadowEffectChanged();
    CLightEntityHelpers::BaseModelUpdateRenderA(this);
    CLightEntityHelpers::BaseModelUpdateRenderB(this);
    g_pDeferredLightRenderSystem->FlushDeferredState();
}

// client.dll:0x5c7550 (34 B, CDeferredLightBase slot 3 thunk)
const Vector& C_EnvDeferredLight::GetLightOrigin() {
    CGameSceneNode* pNode = m_pGameSceneNode;
    CLightEntityHelpers::CalcSceneNodeAbsOrigin(pNode);
    return pNode->m_vecAbsOrigin;
}

// client.dll:0x5c8110 (116 B, slot 5)
void C_EnvDeferredLight::Precache(CEntityPrecacheContext* pCtx) {
    CLightEntityHelpers::EntityInstancePrecache(this, pCtx);
    if (m_ProjectedTextureName[0] != '\0') {
        IResourcePrecacheManifest* pManifest = pCtx->m_pManifest;
        if (!pManifest) {
            pManifest = g_pDefaultPrecacheOwner->m_pManifest;
        }
        if (!V_GetFileExtension(m_ProjectedTextureName)) {
            Warning("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n", m_ProjectedTextureName);
        }
        pManifest->AddMaterialResource(m_ProjectedTextureName);
    }
}

// client.dll:0x5c7580 (324 B, slot 10)
void C_EnvDeferredLight::UpdateOnRemove() {
    CRenderComponent* pRender = GetRenderComponent(this);
    if (pRender && m_hRenderCallback) {
        UnregisterRenderCallback(pRender, m_hRenderCallback);
        m_hRenderCallback = nullptr;
    }
    DestroyLightSceneObject();
    if (m_bGlowRegistered) {
        uint32_t hEntity = GetEntityRefEHandle(this).m_Index;
        if (g_pBeamGlowManager) {
            g_pBeamGlowManager->UnregisterGlowObject(hEntity);
        }
    }
    Beam_BaseUpdateOnRemove(this);
}
