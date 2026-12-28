// src: RTTI (.?AVCMultiLightProxy@@, .?AVCLightEntity@@, .?AVCLightComponent@@);
//      datadesc (server.dll:0x3cfa00: InputFlickerLights 0x3d0940, InputDisableLights 0x3d0ab0,
//      RestoreFlashlightThink 0x3d0cf0, ApproachBrightnessThink 0x3d0e80);
//      schema (work/schemas/server.dll.json: CMultiLightProxy 0x480, CLightEntity 0x640, CLightComponent 0x198);
//      imp (vstdlib.dll!RandomFloat).
// Canonical recipe: game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).
#define GAME_DLL
#include "source2/server_multi_light_proxy.h"
#include "source2/server_light_entity.h"
#include "source2/entity_io.h"
#include "source2/mathlib/approach.h"
#undef CNetworkVar
#include "include/networkvar.h"

extern "C" __declspec(dllimport) float RandomFloat(float flMinVal, float flMaxVal); // src: imp:vstdlib.dll!RandomFloat

struct CLightComponentStorage {
    int32_t m_nEntryCount;
    void* m_pBucketTable;
    void* m_pEntryMemory;
    void* m_pFreeList;
    void* m_pAllocContext;
    void* m_pChainHead;
    void* m_pChainTail;
};

// src: schema work/schemas/server.dll.json CLightComponent (0x198 B); matches 0x3cef40 / 0x3cf2e0.
class CLightComponent : public CEntityComponent {
public:
    typedef CLightComponent ThisClass;

    void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t) {
        CBaseEntity* pOwner = static_cast<CBaseEntity*>(__m_pChainEntity.m_pEntity);
        if (pOwner && (pOwner->m_pEntity->m_flags & 0x400u) == 0) {
            pOwner->NetworkStateChanged(nOffset, nArrayIndex, ChangeAccessorFieldPathIndex_t(__m_pChainEntity.m_PathIndex));
        }
    }

    CLightComponentStorage m_Storage;
    void* m_pOwnerEntity;
    CNetworkVarChainer __m_pChainEntity;
    void* m_pSceneLight;
    Vector m_vSceneLightPosition;
    bool m_bSceneLightDirty;
    uint8_t m_Color[4];
    float m_flBrightness;
    CNetworkVar(float, m_flBrightnessMult);
    float m_flRange;
    float m_flFalloff;
    float m_flAttenuation0;
    float m_flAttenuation1;
    float m_flAttenuation2;
    float m_flTheta;
    float m_flPhi;
    uint32_t m_lightCookie;
    int32_t m_nCascades;
    int32_t m_nCastShadows;
    int32_t m_nShadowWidth;
    int32_t m_nShadowHeight;
    uint32_t m_bRenderDiffuse;
    int32_t m_nRenderSpecular;
    uint32_t m_bRenderTransmissive;
    float m_flOrthoLightWidth;
    float m_flOrthoLightHeight;
    int64_t m_nStyle;
    CUtlString m_Pattern;
    float m_flShadowCascadeDistance0;
    float m_flShadowCascadeDistance1;
    float m_flShadowCascadeDistance2;
    float m_flShadowCascadeDistance3;
    int32_t m_nShadowCascadeResolution0;
    int32_t m_nShadowCascadeResolution1;
    int32_t m_nShadowCascadeResolution2;
    int32_t m_nShadowCascadeResolution3;
    int32_t m_nBakeLightIndex;
    float m_flBakeLightIndexScale;
    bool m_bUsesIndexedBakedLighting;
    bool m_bRenderToCubemaps;
    int32_t m_nPriority;
    uint64_t m_LightGroups;
    int32_t m_nDirectLight;
    int32_t m_nIndirectLight;
    float m_flFadeMinDist;
    float m_flFadeMaxDist;
    float m_flShadowFadeMinDist;
    float m_flShadowFadeMaxDist;
    CNetworkVar(bool, m_bEnabled);
    CNetworkVar(bool, m_bFlicker);
    Vector m_vPrecomputedBoundsMins;
    Vector m_vPrecomputedBoundsMaxs;
    float m_flPrecomputedMaxRange;
    Vector m_vPrecomputePosition;
    Vector m_vPrecomputeDirection;
    Vector m_vPrecomputeUp;
    int32_t m_nFogLightingMode;
    float m_flFogContributionStength;
    float m_flNearClipPlane;
    uint32_t m_SkyColor;
    float m_flSkyIntensity;
    bool m_bLowerHemisphereIsBlack;
    uint8_t m_SkyAmbientBounce[4];
    bool m_bMixedShadows;
    float m_flLightStyleStartTime;
    float m_flLastLightStyleTime;
    bool m_bPvsModifyEntity;
};
static_assert(offsetof(CLightComponent, __m_pChainEntity) == 0x48, "CLightComponent::__m_pChainEntity");
static_assert(offsetof(CLightComponent, m_flBrightnessMult) == 0x80, "CLightComponent::m_flBrightnessMult");
static_assert(offsetof(CLightComponent, m_bEnabled) == 0x128, "CLightComponent::m_bEnabled");
static_assert(offsetof(CLightComponent, m_bFlicker) == 0x129, "CLightComponent::m_bFlicker");
static_assert(sizeof(CLightComponent) == 0x198, "CLightComponent size");

// src: public Source 2 SDK CConcreteEntityList::LookupEntity / CEntityHandle::Get
inline CEntityIdentity* LookupEntityIdentity(uint32_t nHandle) {
    if (nHandle > 0xFFFFFFFDu) {
        return nullptr;
    }
    int nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
                     ? CBaseHandle::ENT_ENTRY_MASK
                     : static_cast<int>(nHandle & CBaseHandle::ENT_ENTRY_MASK);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nEntry / 512];
    CEntityIdentity* pIdentity = pChunk ? &pChunk[nEntry % 512] : nullptr;
    if (!pIdentity || pIdentity->m_EHandle != nHandle) {
        return nullptr;
    }
    return pIdentity;
}

inline CBaseEntity* LookupEntityInstance(uint32_t nHandle) {
    CEntityIdentity* pIdentity = LookupEntityIdentity(nHandle);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

// server.dll:0x3d0940 (354 B)
void CMultiLightProxy::InputFlickerLights(inputdata_t& inputdata) {
    for (int i = 0; i < m_vecLights.Count(); ++i) {
        if (LookupEntityIdentity(m_vecLights[i].m_Index)) {
            static_cast<CLightEntity*>(LookupEntityInstance(m_vecLights[i].m_Index))->m_CLightComponent->m_bFlicker = true;
        }
    }
    float flCurTime = (!gpGlobals) ? 0.0f : gpGlobals->GetCurTime();
    SetThink(static_cast<BASEPTR>(&CMultiLightProxy::RestoreFlashlightThink),
             flCurTime + InputValueFloat(inputdata.value),
             CUtlStringToken(0x335fc42cu), nullptr);
}

// server.dll:0x3d0ab0 (354 B)
void CMultiLightProxy::InputDisableLights(inputdata_t& inputdata) {
    for (int i = 0; i < m_vecLights.Count(); ++i) {
        if (LookupEntityIdentity(m_vecLights[i].m_Index)) {
            static_cast<CLightEntity*>(LookupEntityInstance(m_vecLights[i].m_Index))->m_CLightComponent->m_bEnabled = false;
        }
    }
    float flCurTime = (!gpGlobals) ? 0.0f : gpGlobals->GetCurTime();
    SetThink(static_cast<BASEPTR>(&CMultiLightProxy::RestoreFlashlightThink),
             flCurTime + InputValueFloat(inputdata.value),
             CUtlStringToken(0x335fc42cu), nullptr);
}

// server.dll:0x3d0cf0 (396 B)
void CMultiLightProxy::RestoreFlashlightThink() {
    for (int i = 0; i < m_vecLights.Count(); ++i) {
        if (LookupEntityIdentity(m_vecLights[i].m_Index)) {
            static_cast<CLightEntity*>(LookupEntityInstance(m_vecLights[i].m_Index))->m_CLightComponent->m_bEnabled = true;
            static_cast<CLightEntity*>(LookupEntityInstance(m_vecLights[i].m_Index))->m_CLightComponent->m_bFlicker = false;
        }
    }
}

// server.dll:0x3d0e80 (482 B)
void CMultiLightProxy::ApproachBrightnessThink() {
    double flStep = static_cast<double>(RandomFloat(-0.02f, 0.02f) + m_flBrightnessDelta);
    if (flStep < 0.01) {
        flStep = 0.01;
    }
    m_flCurrentBrightnessMultiplier = Approach(
        m_flTargetBrightnessMultiplier,
        m_flCurrentBrightnessMultiplier,
        static_cast<float>(flStep));

    for (int i = 0; i < m_vecLights.Count(); ++i) {
        if (LookupEntityIdentity(m_vecLights[i].m_Index)) {
            static_cast<CLightEntity*>(LookupEntityInstance(m_vecLights[i].m_Index))->m_CLightComponent->m_flBrightnessMult = m_flCurrentBrightnessMultiplier;
        }
    }

    if (m_flCurrentBrightnessMultiplier != m_flTargetBrightnessMultiplier) {
        float flCurTime = (!gpGlobals) ? 0.0f : gpGlobals->GetCurTime();
        SetThink(static_cast<BASEPTR>(&CMultiLightProxy::ApproachBrightnessThink),
                 static_cast<float>(static_cast<double>(flCurTime) + 0.05),
                 CUtlStringToken(0xb4436b99u), nullptr);
    }
}
