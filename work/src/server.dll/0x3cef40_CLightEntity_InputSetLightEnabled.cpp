// src: RTTI (.?AVCLightEntity@@, .?AVCLightComponent@@); schema (work/schemas/server.dll.json: CLightEntity, CLightComponent);
//      str "SetLightEnabled" (input table, server.dll:0x3ce580); server twin of client.dll:0x28e300.
// Canonical recipe: game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src).
#define GAME_DLL
#include "source2/server_light_entity.h"
#undef CNetworkVar
#include "include/networkvar.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*); // src: imp:tier0.dll!V_stricmp_fast

bool VariantToInt(const CVariant* pValue, int32_t* pOut); // src: guess - server.dll:0x22dc00
bool VariantToBool(const CVariant* pValue, bool* pOut);   // src: guess - server.dll:0x22d930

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
    float m_flBrightness;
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
    float m_flLightStyleStartTime;
    float m_flLastLightStyleTime;
    bool m_bPvsModifyEntity;
};
static_assert(offsetof(CLightComponent, __m_pChainEntity) == 0x48, "CLightComponent::__m_pChainEntity");
static_assert(offsetof(CLightComponent, m_Color) == 0x75, "CLightComponent::m_Color");
static_assert(offsetof(CLightComponent, m_Pattern) == 0xd0, "CLightComponent::m_Pattern");
static_assert(offsetof(CLightComponent, m_bEnabled) == 0x128, "CLightComponent::m_bEnabled");
static_assert(sizeof(CLightComponent) == 0x198, "CLightComponent size");

inline int32_t InputValueInt(const CVariant& value)
{
    int32_t nValue = 0;
    VariantToInt(&value, &nValue);
    return nValue;
}

// server.dll:0x3cef40 (370 B)
void CLightEntity::InputSetLightEnabled(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value)
{
    CLightComponent* pLight = m_CLightComponent;
    if (value.m_type == FIELD_CSTRING) {
        const char* pszValue = value.m_pszString;
        if (V_stricmp_fast(pszValue, "false") != 0 && V_stricmp_fast(pszValue, "0") != 0)
            pLight->m_bEnabled = true;
        else
            pLight->m_bEnabled = false;
    } else if (value.m_type == FIELD_INT32) {
        pLight->m_bEnabled = InputValueInt(value) != 0;
    } else if (value.m_type == FIELD_BOOLEAN) {
        bool bValue = false;
        VariantToBool(&value, &bValue);
        pLight->m_bEnabled = bValue;
    }
}
