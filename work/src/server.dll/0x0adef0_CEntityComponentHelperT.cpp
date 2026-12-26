// src: RTTI - server.dll CEntityComponentHelperT<CLightComponent, CEntityComponentHelperReferenced<CLightComponent>>, slot 4.
// src: schema - server.dll CLightComponent. Storage and scene state names inferred from
// the constructor and the client counterpart in 0x252ff0_CEntityComponentHelperT.cpp.
#define SOURCE2_NO_GLOBAL_NEW
#include <intrin.h>
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/client_entities.h"
#include "source2/tier0/dbg.h"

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
    CLightComponent(); // src: server.dll 0xa91e0
    static datamap_t m_DataMap; // src: server.dll 0x113c238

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
    bool m_bEnabled;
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
    float m_flLastLightStyleTime; // src: guess - constructor sets -FLT_MAX at +0x18c
    bool m_bPvsModifyEntity;
};
static_assert(offsetof(CLightComponent, m_Color) == 0x75, "server CLightComponent layout");
static_assert(offsetof(CLightComponent, m_Pattern) == 0xd0, "server CLightComponent layout");
static_assert(offsetof(CLightComponent, m_bPvsModifyEntity) == 0x190, "server CLightComponent layout");
static_assert(sizeof(CLightComponent) == 0x198, "server CLightComponent layout");

template<class T>
class CEntityComponentHelperReferenced {
public:
    virtual ~CEntityComponentHelperReferenced() = default;
};

template<class T, class Base>
class CEntityComponentHelperT : public Base {
public:
    virtual bool CreateComponent(void* pEntity, T** ppComponent);
};

// src: guess - CreateComponent allocates, constructs and checks the component's datamap.
template<>
bool CEntityComponentHelperT<CLightComponent, CEntityComponentHelperReferenced<CLightComponent>>::CreateComponent(
    void*, CLightComponent** ppComponent) {
    auto* pData = static_cast<CLightComponent*>(g_pMemAlloc->Alloc(sizeof(CLightComponent)));
    if (pData)
        memset(pData, 0, sizeof(CLightComponent));
    ::new (pData) CLightComponent;

    auto* pTemplateDataMap = &CLightComponent::m_DataMap;
    if (pData->GetDataDescMap() != pTemplateDataMap) {
        // src: str - inlined allocator assertion site at server.dll 0xc92590.
        static AssertSiteState_t state;
        static const AssertSiteInfo_t site = {
            &state, nullptr, "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\entity2\\entitycomponent.h",
            "CEntityComponent::CAllocator<class CLightComponent>::Allocate",
            "pData->GetDataDescMap() == pTemplateDataMap", "300", 0x14
        };
        if (AssertMsg_ConditionFailed(&site,
                "Entity component datadesc mismatch, template %s vs. virtual %s\n",
                pTemplateDataMap->dataClassName, pData->GetDataDescMap()->dataClassName))
            __debugbreak();
    }
    *ppComponent = pData;
    return true;
}
