#pragma once
// src: RTTI .?AVC_EnvDeferredLight@@ (vtable client.dll:0xe1a3c0), .?AVCDeferredLightBase@@ (vtable client.dll:0xe1a310);
//      schema work/schemas/client.dll.json; input names from the data description client.dll:0x5c6e50
#include "client_entities.h"
#include "client_networkvar.h"
#include "interfaces/iscenesystem.h"
#include "entity_io.h"

struct CEntityPrecacheContext;

// Schema: work/schemas/client.dll.json CDeferredLightBase (sizeof 0x190, aligned 16 at +0x6f0 in C_EnvDeferredLight)
class alignas(16) CDeferredLightBase {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual const Vector& GetLightOrigin(); // slot 3
    virtual int UpdateLightSceneObject(ISceneWorld* pSceneWorld); // slot 4: client.dll:0x5c6020 guess: name

    void DestroyLightSceneObject() { // guess: name
        if (m_pLightSceneObj) {
            g_pSceneSystem->DeleteSceneObject(m_pLightSceneObj);
        }
        m_pLightSceneObj = nullptr;
    }

    void* m_pChainEntity;                // +0x008
    CNetworkVarBase<uint32_t> m_LightColor; // +0x010
    CNetworkVarBase<float> m_flIntensity;   // +0x014
    float m_flLightSize;                 // +0x018
    float m_flSpotFoV;                   // +0x01c
    Vector m_vLightDirection;            // +0x020
    float m_flStartFalloff;              // +0x02c
    float m_flDistanceFalloff;           // +0x030
    CNetworkVarBase<int32_t> m_nFlags;      // +0x034
    char m_ProjectedTextureName[264];    // +0x038..+0x140 (schema span 264 B)
    // Disassembly-verified runtime fields (client.dll:0x5c5e10 CDeferredLightBase::CDeferredLightBase)
    CSceneObject* m_pLightSceneObj;      // +0x140 (+0x830 in C_EnvDeferredLight)
    void* m_pShadowSceneObj;             // +0x148
    void* m_pLightCluster;               // +0x150
    void* m_pRenderHandle;               // +0x158
    uint32_t m_nRenderDirtyFlags;        // +0x160
    void* m_hProjectedTex;               // +0x168 (+0x858 in C_EnvDeferredLight)
    float m_vLightColorLinear[4];        // +0x170..+0x180 (movups zero-init in 0x5c5e66)
    float m_vLightAttenuationParams[4];  // +0x180..+0x190 (movups zero-init in 0x5c5e84)
};
static_assert(offsetof(CDeferredLightBase, m_ProjectedTextureName) == 0x38, "CDeferredLightBase::m_ProjectedTextureName offset");
static_assert(offsetof(CDeferredLightBase, m_pLightSceneObj) == 0x140, "CDeferredLightBase::m_pLightSceneObj offset");
static_assert(offsetof(CDeferredLightBase, m_hProjectedTex) == 0x168, "CDeferredLightBase::m_hProjectedTex offset");
static_assert(sizeof(CDeferredLightBase) == 0x190, "CDeferredLightBase size");

class C_ModelPointEntityLight : public C_BaseModelEntity {};

// Schema: work/schemas/client.dll.json C_EnvDeferredLight (sizeof 0x8a0)
// InputSetLightIntensityOverTime ramp state (client.dll:0x5c6f81, 0x5c72f6)
class C_EnvDeferredLight : public C_ModelPointEntityLight, public CDeferredLightBase {
public:
    const Vector& GetLightOrigin() override;
    void Precache(CEntityPrecacheContext* pCtx);
    void SpawnFromKeyValues(CEntityKeyValues* pKV) override; // slot 7: client.dll:0x5c7ff0
    void UpdateOnRemove(); // slot 10
    void OnPostData();     // slot 9: client.dll:0x5c6860 (name as in client_env_sky.h)
    void OnDataChanged(int nUpdateType);          // slot 86 client.dll:0x5c73f0; also in slot 86 of C_EnvProjectedTexture
    void InputTurnOn(inputdata_t& inputdata);     // client.dll:0x5c76d0 (data description client.dll:0x5c6e50)
    void InputTurnOff(inputdata_t& inputdata);    // client.dll:0x5c77a0
    void InputSetLightColor(inputdata_t& inputdata);     // client.dll:0x5c7870
    void InputSetLightIntensity(inputdata_t& inputdata); // client.dll:0x5c7930
    static void IntensityLerpThink(C_EnvDeferredLight* pLight); // client.dll:0x5c7c10; its think context is the token of this name
    static int RenderCallback(C_EnvDeferredLight* pLight, void* pUnused, bool bVisible); // client.dll:0x5c7ee0 guess: name; registered in OnPostData

    float m_flStartIntensity;            // +0x880
    float m_flTargetIntensity;           // +0x884
    float m_flRampStartTime;             // +0x888
    float m_flRampDuration;              // +0x88c the think function divides the time since the start by it (client.dll:0x5c7c90)
    void* m_hRenderCallback;             // +0x890 (zero-init in 0x5c72f6) guess: name; UpdateOnRemove takes it from the render component
    uint64_t m_nRampFlags;               // +0x898
};
static_assert(offsetof(C_EnvDeferredLight, m_ProjectedTextureName) == 0x728, "C_EnvDeferredLight::m_ProjectedTextureName offset");
static_assert(offsetof(C_EnvDeferredLight, m_pLightSceneObj) == 0x830, "C_EnvDeferredLight::m_pLightSceneObj offset");
static_assert(offsetof(C_EnvDeferredLight, m_hProjectedTex) == 0x858, "C_EnvDeferredLight::m_hProjectedTex offset");
static_assert(sizeof(C_EnvDeferredLight) == 0x8a0, "C_EnvDeferredLight size");
