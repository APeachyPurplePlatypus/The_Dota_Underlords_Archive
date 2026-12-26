// src: RTTI .?AVC_SkyCamera@@, .?AUNetworkVar_m_skyboxData@C_SkyCamera@@, .?AUsky3dparams_t@@,
//      .?AUNetworkVar_fog@sky3dparams_t@@ (client.dll:0x894580, 256 B);
//      schema work/schemas/client.dll.json (C_SkyCamera sizeof 0x570, sky3dparams_t sizeof 0x88, fogparams_t sizeof 0x60);
//      reuses work/include/source2/client_entities.h read-only (zero filler arrays).
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"

// src: public Source SDK networkvar.h CNetworkVectorBase (NetworkVarConstruct zeroes m_Value,
//      then Init(0, 0, 0) sets components via write-on-change SetX/SetY/SetZ).
class CNetworkVectorXYZ {
public:
    CNetworkVectorXYZ() {
        m_Value.Zero();
        Init(0.0f, 0.0f, 0.0f);
    }

    void SetX(float val) {
        if (m_Value.x != val) {
            m_Value.x = val;
        }
    }
    void SetY(float val) {
        if (m_Value.y != val) {
            m_Value.y = val;
        }
    }
    void SetZ(float val) {
        if (m_Value.z != val) {
            m_Value.z = val;
        }
    }
    void Init(float ix = 0.0f, float iy = 0.0f, float iz = 0.0f) {
        SetX(ix);
        SetY(iy);
        SetZ(iz);
    }

    Vector m_Value;
};
static_assert(sizeof(CNetworkVectorXYZ) == 0x0c, "CNetworkVectorXYZ size");

// src: RTTI .?AUsky3dparams_t@@ (vtable client.dll:0xd74338, 4 slots); schema sizeof 0x88
struct sky3dparams_t {
    typedef sky3dparams_t ThisClass;
    virtual CSchemaClassBinding* Schema_DynamicBinding();                                                             // slot 0
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1
    virtual void NetworkStateChangedChained();                                                                        // slot 2 (shared empty stub)
    virtual void* GetOuterEntity();                                                                                   // slot 3 (subtracts member offset on outer wrapper)

    // src: RTTI .?AUNetworkVar_fog@sky3dparams_t@@ (vtable client.dll:0xd74388, 3 slots)
    struct NetworkVar_fog : public fogparams_t {
        void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx) override;
    };

    CNetworkVar(int16_t, scale);                           // +0x08
    CNetworkVectorXYZ origin;                              // +0x0c
    CNetworkVar(bool, bClip3DSkyBoxNearToWorldFar);        // +0x18
    CNetworkVar(float, flClip3DSkyBoxNearToWorldFarOffset);// +0x1c
    NetworkVar_fog fog;                                    // +0x20
    CNetworkVar(uint32_t, m_nWorldGroupID);                // +0x80
    uint32_t m_nSkyAlign84;                                // +0x84
};
static_assert(offsetof(sky3dparams_t, origin) == 0x0c, "sky3dparams_t::origin");
static_assert(offsetof(sky3dparams_t, fog) == 0x20, "sky3dparams_t::fog");
static_assert(offsetof(sky3dparams_t, m_nWorldGroupID) == 0x80, "sky3dparams_t::m_nWorldGroupID");
static_assert(sizeof(sky3dparams_t) == 0x88, "sky3dparams_t size");

class C_SkyCamera;
extern C_SkyCamera* g_pClientSkyCameras; // src: client.dll:0x118ee88

// src: RTTI .?AVC_SkyCamera@@ (vtable client.dll:0xe94df8); schema sizeof 0x570
class C_SkyCamera : public C_BaseEntity {
public:
    C_SkyCamera(); // src: client.dll:0x894580 (256 B)

    // src: RTTI .?AUNetworkVar_m_skyboxData@C_SkyCamera@@ (vtable client.dll:0xe954e8, 4 slots)
    struct NetworkVar_m_skyboxData : public sky3dparams_t {
        void* GetOuterEntity() override;
    };

    NetworkVar_m_skyboxData m_skyboxData;  // +0x4d8
    uint32_t m_skyboxSlotToken;            // +0x560
    bool m_bUseAngles;                     // +0x564
    C_SkyCamera* m_pNext;                  // +0x568
};
static_assert(offsetof(C_SkyCamera, m_skyboxData) == 0x4d8, "C_SkyCamera::m_skyboxData");
static_assert(offsetof(C_SkyCamera, m_skyboxSlotToken) == 0x560, "C_SkyCamera::m_skyboxSlotToken");
static_assert(offsetof(C_SkyCamera, m_bUseAngles) == 0x564, "C_SkyCamera::m_bUseAngles");
static_assert(offsetof(C_SkyCamera, m_pNext) == 0x568, "C_SkyCamera::m_pNext");
static_assert(sizeof(C_SkyCamera) == 0x570, "C_SkyCamera size");

static inline void SetFogNetFloat(uint32_t& rawField, float flVal) {
    float& flDst = reinterpret_cast<float&>(rawField);
    if (flDst != flVal) {
        flDst = flVal;
    }
}

// client.dll:0x894580 (256 B)
C_SkyCamera::C_SkyCamera()
    : m_skyboxSlotToken(0)
{
    m_pNext = g_pClientSkyCameras;
    g_pClientSkyCameras = this;
    SetFogNetFloat(m_skyboxData.fog.maxdensity, 1.0f);
    SetFogNetFloat(m_skyboxData.fog.HDRColorScale, 1.0f);
    m_skyboxData.m_nWorldGroupID = 0u;
}
