// src: RTTI .?AVCPlayerLocalData@@; str "audioparams_t", "CPostProcessingVolume", "CHandle", "CUtlVector";
//      schema CPlayerLocalData (sizeof 0x228, rva 0x1169ff0); server.dll:0x4440b0 (744 B, 3 chunks)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

class CSkyCamera;
class CPostProcessingVolume;

struct sky3dparams_t {
    virtual void SkySlot0(); // guess: slot 0 Schema_DynamicBinding
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);

    int32_t scale;      // +0x08
    Vector origin;      // +0x0c
    bool bClip3DSkyBoxNearToWorldFar; // +0x18
    float flClip3DSkyBoxNearToWorldFarOffset; // +0x1c
    fogparams_t fog;    // +0x20
    uint32_t m_nWorldGroupID; // +0x80
};
static_assert(sizeof(sky3dparams_t) == 0x88, "sky3dparams_t size");

struct CPlayerLocalNetworkPathIndex {
    CEntityInstance* m_pEntity;
    ChangeAccessorFieldPathIndex_t m_PathIndex;
};
static_assert(sizeof(CPlayerLocalNetworkPathIndex) == 0x10, "CPlayerLocalNetworkPathIndex size");

class CPlayerLocalData {
public:
    CPlayerLocalData();                                      // src: server.dll:0x8fcd90
    CPlayerLocalData& operator=(const CPlayerLocalData& src); // src: server.dll:0x445440
    virtual CSchemaClassBinding* Schema_DynamicBinding();    // slot 0
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);

    CPlayerLocalNetworkPathIndex m_NetworkVar_PathIndex; // +0x008
    uint8_t m_chAreaBits[32];               // +0x018
    uint8_t m_chAreaPortalBits[24];         // +0x038
    int32_t m_nStepside;                    // +0x050
    int32_t m_nOldButtons;                  // +0x054
    uint32_t m_iHideHUD;                    // +0x058
    float m_flFOVRate;                      // +0x05c
    Vector m_vecOverViewpoint;              // +0x060
    bool m_bDucked;                         // +0x06c
    bool m_bDucking;                        // +0x06d
    bool m_bInDuckJump;                     // +0x06e
    uint32_t m_nDuckTimeMsecs;              // +0x070
    uint32_t m_nDuckJumpTimeMsecs;          // +0x074
    uint32_t m_nJumpTimeMsecs;              // +0x078
    float m_flFallVelocity;                 // +0x07c
    CSkyCamera* m_pOldSkyCamera;            // +0x080
    QAngle m_vecPunchAngle;                 // +0x088
    QAngle m_vecPunchAngleVel;              // +0x094
    bool m_bDrawViewmodel;                  // +0x0a0
    bool m_bWearingSuit;                    // +0x0a1
    bool m_bPoisoned;                       // +0x0a2
    float m_flStepSize;                     // +0x0a4
    bool m_bAllowAutoMovement;              // +0x0a8
    bool m_bSlowMovement;                   // +0x0a9
    bool m_bAutoAimTarget;                  // +0x0aa
    sky3dparams_t m_skybox3d;               // +0x0b0
    audioparams_t m_audio;                  // +0x138
    CUtlVector<CHandle<CPostProcessingVolume>> m_PostProcessingVolumes; // +0x1b0
    fogparams_t m_fog;                      // +0x1c8

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pUint8 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_UINT8);
        SchemaClassFieldStorage<CPlayerLocalData>::s_Fields[1].m_pSchemaType =
            pScope->FindType_FixedArray(pUint8, 32, 1, 1);

        CSchemaType* pUint8Portal = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_UINT8);
        SchemaClassFieldStorage<CPlayerLocalData>::s_Fields[2].m_pSchemaType =
            pScope->FindType_FixedArray(pUint8Portal, 24, 1, 1);

        SchemaClassFieldStorage<CPlayerLocalData>::s_Fields[25].m_pSchemaType =
            pScope->FindType_DeclaredClass("audioparams_t");

        CSchemaType* pPPV = pScope->FindType_DeclaredClass("CPostProcessingVolume");
        CSchemaType* pHandle = pScope->FindType_AtomicT("CHandle", 4, 4, pPPV);
        SchemaClassFieldStorage<CPlayerLocalData>::s_Fields[26].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector",
                sizeof(CUtlVector<CHandle<CPostProcessingVolume>>),
                alignof(CUtlVector<CHandle<CPostProcessingVolume>>),
                sizeof(CHandle<CPostProcessingVolume>),
                pHandle,
                &CSchemaUtlVectorManipulator<CUtlVector<CHandle<CPostProcessingVolume>>, CHandle<CPostProcessingVolume>>::s_Manipulator);
    }
};
static_assert(offsetof(CPlayerLocalData, m_chAreaBits) == 0x18, "m_chAreaBits");
static_assert(offsetof(CPlayerLocalData, m_skybox3d) == 0xb0, "m_skybox3d");
static_assert(offsetof(CPlayerLocalData, m_audio) == 0x138, "m_audio");
static_assert(offsetof(CPlayerLocalData, m_PostProcessingVolumes) == 0x1b0, "m_PostProcessingVolumes");
static_assert(offsetof(CPlayerLocalData, m_fog) == 0x1c8, "m_fog");
static_assert(sizeof(CPlayerLocalData) == 0x228, "CPlayerLocalData size");

template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<CPlayerLocalData>(int, void*, const void*);
