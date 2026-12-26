// src: RTTI (.?AVCLightEntity@@, .?AVCLightComponent@@); schema (work/schemas/server.dll.json: CLightEntity 0x640,
//      CLightComponent 0x198); str "SetCustomAppearance" (input table, server.dll:0x3ce580); server twin of client.dll:0x28e610.
//      server.dll:0x3cf4e0 (418 B) CLightEntity::InputSetCustomAppearance.
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#undef CNetworkVar
#include "include/networkvar.h"
#include "source2/variant.h"
#include "source2/tier1/utlstring.h"

extern char g_szInputVariantScratch[512]; // src: guess - server.dll:0x125e370

struct EntInputRecord_t {
    CEntityInstance* m_pActivator; // +0x00
    CEntityInstance* m_pCaller;    // +0x08
    void* m_pContext;              // +0x10
    const CVariant* m_pValue;      // +0x18
    int32_t m_nOutputID;           // +0x20
};
static_assert(sizeof(EntInputRecord_t) == 0x28, "EntInputRecord_t size");

struct CLightComponentStorage {
    int32_t m_nEntryCount;
    void* m_pBucketTable;
    void* m_pEntryMemory;
    void* m_pFreeList;
    void* m_pAllocContext;
    void* m_pChainHead;
    void* m_pChainTail;
};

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
    CNetworkVar(float, m_flBrightness);
    float m_flBrightnessMult;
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
    CNetworkVar(int32_t, m_nStyle);
    CNetworkVar(CUtlString, m_Pattern);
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
    bool m_bFlicker;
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
    CNetworkVar(float, m_flLightStyleStartTime);
    float m_flLastLightStyleTime;
    bool m_bPvsModifyEntity;
};
static_assert(offsetof(CLightComponent, __m_pChainEntity) == 0x48, "CLightComponent::__m_pChainEntity");
static_assert(offsetof(CLightComponent, m_flBrightness) == 0x7c, "CLightComponent::m_flBrightness");
static_assert(offsetof(CLightComponent, m_nStyle) == 0xc8, "CLightComponent::m_nStyle");
static_assert(offsetof(CLightComponent, m_Pattern) == 0xd0, "CLightComponent::m_Pattern");
static_assert(offsetof(CLightComponent, m_bEnabled) == 0x128, "CLightComponent::m_bEnabled");
static_assert(offsetof(CLightComponent, m_flLightStyleStartTime) == 0x188, "CLightComponent::m_flLightStyleStartTime");
static_assert(sizeof(CLightComponent) == 0x198, "CLightComponent size");

class CLightEntity : public CBaseModelEntity {
public:
    void InputSetCustomAppearance(EntInputRecord_t& input); // src: guess - server.dll:0x3cf4e0

    CLightComponent* m_CLightComponent; // src: schema +0x638
};
static_assert(offsetof(CLightEntity, m_CLightComponent) == 0x638, "CLightEntity::m_CLightComponent");
static_assert(sizeof(CLightEntity) == 0x640, "CLightEntity size");

inline const char* InputValueText(const CVariant& value)
{
    if (value.m_type == FIELD_CSTRING)
        return value.m_pszString;
    if (value.m_type == FIELD_STRING)
        return value.m_pszString ? value.m_pszString : "";
    value.ToString(g_szInputVariantScratch, sizeof(g_szInputVariantScratch));
    return g_szInputVariantScratch;
}

inline float GetCurTime()
{
    if (!gpGlobals)
        return 0.0f;
    return gpGlobals->GetCurTime();
}

// server.dll:0x3cf4e0 (418 B)
void CLightEntity::InputSetCustomAppearance(EntInputRecord_t& input)
{
    CLightComponent* pLight = m_CLightComponent;
    const char* pszPattern = InputValueText(*input.m_pValue);
    pLight->m_nStyle = 0;
    pLight->m_Pattern = pszPattern;
    pLight->m_flLightStyleStartTime = GetCurTime();
}
