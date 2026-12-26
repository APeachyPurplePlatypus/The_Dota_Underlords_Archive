// src: RTTI (.?AVCEnvLightProbeVolume@@, .?AVCBaseLightProbeVolume@@, .?AVCBaseEntity@@);
//      schema (work/schemas/server.dll.json: CEnvLightProbeVolume sizeof 0x1460);
//      server.dll:0x3b7410 (349 B) CEnvLightProbeVolume::CEnvLightProbeVolume
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"
#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#endif
#include "source2/itoolobject.h"
#include "source2/resource_name_info.h"
#include "source2/resource_strong_handle.h"
#include "source2/tier1/utlhashtable.h"
#include "source2/tier1/utloctree.h"
#include "source2/networkvar.h"

extern int32_t g_nLightProbeVolumeInstances; // src: guess - server.dll:0x12a79a0 (incremented in CBaseLightProbeVolume ctor)

inline Vector MakeZeroVector() {
    Vector v;
    v.Zero();
    return v;
}

struct AmbientCube_t {
    enum { SIDE_COUNT = 6 };
    Vector m_vColors[SIDE_COUNT];
};
static_assert(sizeof(AmbientCube_t) == 0x48, "AmbientCube_t size");

struct CCornerAmbientCubeTable : public CUtlHashtable<int, AmbientCube_t> {
    explicit CCornerAmbientCubeTable(int nMinimumSize = 32)
        : CUtlHashtable<int, AmbientCube_t>((++g_nLightProbeVolumeInstances, nMinimumSize)) {}
};

struct CLightProbeOwnerHandle {
    void* m_pValue;
    CLightProbeOwnerHandle() : m_pValue(nullptr) {}
};

struct CLightGroupList {
    uint64_t m_nValue;
    CLightGroupList() : m_nValue(0) {}
};

struct EnvCubeMapArrayIndex_t {
    int32_t m_nIndex;
    EnvCubeMapArrayIndex_t() : m_nIndex(-1) {}
};

class CBaseLightProbeVolume : public IToolObject {
public:
    CBaseLightProbeVolume()
        : m_pOwnerObject()
        , m_hLightProbeTexture()
        , m_hLightProbeDirectLightIndicesTexture()
        , m_hLightProbeDirectLightScalarsTexture()
        , m_LightGroups()
        , m_nEnvCubeMapArrayIndex()
        , m_Octree()
        , m_CornerAmbientCubes(32) {
        m_bHasLinearColor = false;
        m_nBrightnessFlags = 0;
        m_vLinearColor.x = 1.0f;
        m_vLinearColor.y = 1.0f;
        m_vLinearColor.z = 1.0f;
        m_nEnvCubeMapArrayIndex.m_nIndex = -1;
    }

    CLightProbeOwnerHandle m_pOwnerObject;                                                 // +0x008 (src: guess)
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeTexture;                   // +0x010
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeDirectLightIndicesTexture; // +0x018
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeDirectLightScalarsTexture; // +0x020
    Vector m_vBoxMins;                                                                     // +0x028
    Vector m_vBoxMaxs;                                                                     // +0x034
    CLightGroupList m_LightGroups;                                                         // +0x040
    bool m_bMoveable;                                                                      // +0x048
    int32_t m_nHandshake;                                                                  // +0x04c
    int32_t m_nIndoorOutdoorLevel;                                                         // +0x050
    int32_t m_nHmdBrightnessLevel;                                                         // +0x054
    bool m_bStartDisabled;                                                                 // +0x058
    bool m_bHasLinearColor;                                                                // +0x059 (src: guess)
    int32_t m_nBrightnessFlags;                                                            // +0x05c (src: guess)
    Vector m_vLinearColor;                                                                 // +0x060
    EnvCubeMapArrayIndex_t m_nEnvCubeMapArrayIndex;                                        // +0x06c
    CUtlOctree m_Octree;                                                                   // +0x070
    CCornerAmbientCubeTable m_CornerAmbientCubes;                                          // +0xfa0
};
static_assert(offsetof(CBaseLightProbeVolume, m_bStartDisabled) == 0x58, "CBaseLightProbeVolume::m_bStartDisabled");
static_assert(offsetof(CBaseLightProbeVolume, m_bHasLinearColor) == 0x59, "CBaseLightProbeVolume::m_bHasLinearColor");
static_assert(offsetof(CBaseLightProbeVolume, m_vLinearColor) == 0x60, "CBaseLightProbeVolume::m_vLinearColor");
static_assert(offsetof(CBaseLightProbeVolume, m_CornerAmbientCubes) == 0xfa0, "CBaseLightProbeVolume::m_CornerAmbientCubes");
static_assert(sizeof(CBaseLightProbeVolume) == 0xfc0, "CBaseLightProbeVolume size");

class CEnvLightProbeVolume : public CBaseEntity, public CBaseLightProbeVolume {
public:
    typedef CEnvLightProbeVolume ThisClass;

    CEnvLightProbeVolume();

    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeTexture;                    // +0x1400
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeDirectLightIndicesTexture;  // +0x1408
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hLightProbeDirectLightScalarsTexture;  // +0x1410
    Vector m_vBoxMins;                                                                      // +0x1418
    Vector m_vBoxMaxs;                                                                      // +0x1424
    uint64_t m_LightGroups;                                                                 // +0x1430
    bool m_bMoveable;                                                                       // +0x1438
    int32_t m_nHandshake;                                                                   // +0x143c
    int32_t m_nIndoorOutdoorLevel;                                                          // +0x1440
    int32_t m_nHmdBrightnessLevel;                                                          // +0x1444
    bool m_bStartDisabled;                                                                  // +0x1448
    void* m_pSceneLightProbeObject;                                                         // +0x1450
    bool m_bDirty;                                                                          // +0x1458
    CNetworkVar(bool, m_bEnabled);                                                          // +0x1459
};
static_assert(offsetof(CEnvLightProbeVolume, m_hLightProbeTexture) == 0x1400, "m_hLightProbeTexture");
static_assert(offsetof(CEnvLightProbeVolume, m_vBoxMins) == 0x1418, "m_vBoxMins");
static_assert(offsetof(CEnvLightProbeVolume, m_vBoxMaxs) == 0x1424, "m_vBoxMaxs");
static_assert(offsetof(CEnvLightProbeVolume, m_LightGroups) == 0x1430, "m_LightGroups");
static_assert(offsetof(CEnvLightProbeVolume, m_bMoveable) == 0x1438, "m_bMoveable");
static_assert(offsetof(CEnvLightProbeVolume, m_bStartDisabled) == 0x1448, "m_bStartDisabled");
static_assert(offsetof(CEnvLightProbeVolume, m_pSceneLightProbeObject) == 0x1450, "m_pSceneLightProbeObject");
static_assert(offsetof(CEnvLightProbeVolume, m_bDirty) == 0x1458, "m_bDirty");
static_assert(offsetof(CEnvLightProbeVolume, m_bEnabled) == 0x1459, "m_bEnabled");
static_assert(sizeof(CEnvLightProbeVolume) == 0x1460, "CEnvLightProbeVolume size");

CEnvLightProbeVolume::CEnvLightProbeVolume()
    : m_hLightProbeTexture()
    , m_hLightProbeDirectLightIndicesTexture()
    , m_hLightProbeDirectLightScalarsTexture()
    , m_vBoxMins(MakeZeroVector())
    , m_vBoxMaxs(MakeZeroVector())
    , m_LightGroups(0)
    , m_bMoveable(false)
    , m_nHandshake(0)
    , m_nIndoorOutdoorLevel(0)
    , m_nHmdBrightnessLevel(0)
    , m_bStartDisabled(false)
    , m_pSceneLightProbeObject(nullptr)
    , m_bDirty(false)
    , m_bEnabled(true) {
}
