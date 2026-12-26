// src: RTTI + schema (`work/schemas/server.dll.json`, `SchemaStaticHelper<T>` for `CBaseModelEntity`,
//            `CBaseToggle`, and `CBaseTrigger` subclasses:
//            leaders server.dll @ 0x4400f0 [241 B x8, CMarkupVolumeTagged / CMarkupVolumeWithRef],
//            0x449930 [202 B x5, CTriggerMultiple / CTriggerOnce / CScriptTriggerMultiple],
//            0x44a470 [229 B, CChangeLevel], 0x44f480 [224 B, CFogVolume], 0x896dd0 [242 B, CTriggerBrush],
//            0x8664c0 [235 B, CGunTarget], 0x43c8e0 [181 B, CFuncOccluder], 0x845070 [182 B, CFunc_LOD], etc.)
// Reconstructed on authentic `CEntityInstance -> CBaseEntity -> CBaseModelEntity -> CBaseToggle -> CBaseTrigger`
// hierarchy from `work/schemas/server.dll.json` with real C++ member types (zero filler arrays).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
// Unproven references: 1 in each bound function, the base constructor (CBaseModelEntity 0x703570 or CBaseTrigger 0x96f050), which has no record.
// Open: the classes are copies made before the shared entity headers existed; GetSchemaBinding() only stands for the vtable slot.

#include <stddef.h>
#include <stdint.h>
#include <new>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

inline void* operator new(size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}

inline void operator delete(void* pMem) noexcept {}

class CEntityIdentity;
class CBodyComponent;
class CScriptComponent;
class CGameSceneNode;
class CCollisionProperty;
class CRenderComponent;

class Vector {
public:
    float x;
    float y;
    float z;
};
static_assert(sizeof(Vector) == 12, "Vector");

class QAngle {
public:
    float pitch;
    float yaw;
    float roll;
};
static_assert(sizeof(QAngle) == 12, "QAngle");

struct Color {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};
static_assert(sizeof(Color) == 4, "Color");

struct Vector4D {
    float x;
    float y;
    float z;
    float w;
};
static_assert(sizeof(Vector4D) == 16, "Vector4D");

struct CHandleRaw {
    uint32_t m_Index;
};

struct CEntityHandle {
    uint32_t m_Index;
    CEntityHandle() : m_Index(0xFFFFFFFFu) {}
};
static_assert(sizeof(CEntityHandle) == 4, "CEntityHandle");

struct CUtlSymbolLargeRaw {
    const char* m_pString;
};

struct CUtlSymbolLarge {
    const char* m_pString;
    CUtlSymbolLarge() : m_pString(nullptr) {}
};
static_assert(sizeof(CUtlSymbolLarge) == 8, "CUtlSymbolLarge");

struct CNetworkedQuantizedFloat {
    float m_Value;
    uint16_t m_nBitCount;
    uint16_t m_nFlags;
    float m_flMinValue;
    float m_flMaxValue;
    float m_flRange;
    uint32_t m_nEncodeFlags;
};
static_assert(sizeof(CNetworkedQuantizedFloat) == 0x18, "CNetworkedQuantizedFloat");

struct CNetworkVelocityVector {
    void* m_pVTable;
    void* m_pChainEntity;
    void* m_pChangeCallback;
    CNetworkedQuantizedFloat m_vecX;
    CNetworkedQuantizedFloat m_vecY;
    CNetworkedQuantizedFloat m_vecZ;
};
static_assert(sizeof(CNetworkVelocityVector) == 0x60, "CNetworkVelocityVector");

struct CEntityIOOutputData {
    void* m_pVTable;
    void* m_pActionList;
    void* m_pOwner;
    uint64_t m_ValueData;
    uint64_t m_ValueType;
};
static_assert(sizeof(CEntityIOOutputData) == 0x28, "CEntityIOOutputData");

class CEntityIOOutput {
public:
    virtual void FireOutput() {}
    CEntityIOOutput() {
        m_nType = 0;
        m_pValue = nullptr;
    }
    void* m_pActionList;
    void* m_pOwner;
    void* m_pValue;
    int32_t m_nType;
};
static_assert(sizeof(CEntityIOOutput) == 0x28, "CEntityIOOutput");

class CEntityIOOutputAbstract {
public:
    virtual void FireOutput() = 0;
    CEntityIOOutputAbstract() {
        m_nType = 0;
        m_pValue = nullptr;
    }
    void* m_pActionList;
    void* m_pOwner;
    void* m_pValue;
    int32_t m_nType;
};

template <typename T>
class CEntityOutputTemplate : public CEntityIOOutputAbstract {
public:
    void FireOutput() override {}
};
static_assert(sizeof(CEntityOutputTemplate<float>) == 0x28, "CEntityOutputTemplate");

struct CTransmitBitSet {
    uint64_t m_nBits0;
    uint64_t m_nBits1;
    uint64_t m_nBits2;
    uint64_t m_nBits3;
};
static_assert(sizeof(CTransmitBitSet) == 0x20, "CTransmitBitSet");

struct CNetworkTransmitComponent {
    void* m_pVTable;
    void* m_pEntity;
    CTransmitBitSet m_TransmitState;
    CTransmitBitSet m_TransmitAlways;
    CTransmitBitSet m_NonTransmitted;
    CTransmitBitSet m_TransmitCheck;
    CTransmitBitSet m_TransmitPVS;
    CTransmitBitSet m_TransmitOwned;
    CTransmitBitSet m_TransmitParent;
    CTransmitBitSet m_TransmitChild;
    uint32_t m_nTransmitPriority0;
    uint32_t m_nTransmitPriority1;
    uint32_t m_nTransmitPriority2;
    uint32_t m_nTransmitPriority3;
    uint32_t m_nTransmitEdict;
    uint32_t m_nTransmitFlags;
    uint32_t m_nLastTransmitTick;
    int32_t m_nTransmitStateOwnedCounter;
    uint32_t m_nTransmitGroup;
    uint32_t m_nTransmitCheckCount;
    uint32_t m_nTransmitLayer;
    uint32_t m_nTransmitStateMask;
};
static_assert(sizeof(CNetworkTransmitComponent) == 0x140, "CNetworkTransmitComponent");

template <typename T>
struct CUtlVectorRaw {
    int32_t m_Size;
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    CUtlVectorRaw()
        : m_Size(0)
        , m_pMemory(nullptr)
        , m_nAllocationCount(0)
        , m_nGrowSize(0)
    {}
};
static_assert(sizeof(CUtlVectorRaw<int32_t>) == 0x18, "CUtlVectorRaw");

template <typename T>
struct CUtlVectorStorage {
    int32_t m_Size;
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
};
static_assert(sizeof(CUtlVectorStorage<int32_t>) == 0x18, "CUtlVectorStorage");

// Authentic Source 2 VPhysicsCollisionAttribute_t (0x28 B, inside CCollisionProperty +0x10)
struct VPhysicsCollisionAttribute_t {
    uint64_t m_nInteractsAs;
    uint64_t m_nInteractsWith;
    uint64_t m_nInteractsExclude;
    uint32_t m_nEntityId;
    uint16_t m_nHierarchyId;
    uint8_t m_nCollisionGroup;
    uint8_t m_nCollisionFunctionMask;
    uint64_t m_nReserved;
};
static_assert(sizeof(VPhysicsCollisionAttribute_t) == 0x28, "VPhysicsCollisionAttribute_t");

// Authentic Source 2 CCollisionProperty (0xa8 B, work/schemas/server.dll.json)
struct CCollisionPropertyData {
    void* m_pVTable;
    void* m_pOuter;
    VPhysicsCollisionAttribute_t m_collisionAttribute; // +0x10
    Vector m_vecMins;                                  // +0x38
    Vector m_vecMaxs;                                  // +0x44
    uint16_t m_nReserved50;
    uint8_t m_usSolidFlags;                            // +0x52
    uint8_t m_nSolidType;                              // +0x53
    uint8_t m_triggerBloat;                            // +0x54
    uint8_t m_nSurroundType;                           // +0x55
    uint8_t m_CollisionGroup;                          // +0x56
    bool m_bHitboxEnabled;                             // +0x57
    float m_flRadius;                                  // +0x58
    Vector m_vecSpecifiedSurroundingMins;              // +0x5c
    Vector m_vecSpecifiedSurroundingMaxs;              // +0x68
    Vector m_vecSurroundingMaxs;                       // +0x74
    Vector m_vecSurroundingMins;                       // +0x80
    Vector m_vCapsuleCenter1;                          // +0x8c
    Vector m_vCapsuleCenter2;                          // +0x98
    float m_flCapsuleRadius;                           // +0xa4
};
static_assert(offsetof(CCollisionPropertyData, m_vecMins) == 0x38, "m_vecMins");
static_assert(offsetof(CCollisionPropertyData, m_flRadius) == 0x58, "m_flRadius");
static_assert(sizeof(CCollisionPropertyData) == 0xa8, "CCollisionPropertyData");

// Authentic Source 2 CGlowProperty (0x48 B, work/schemas/server.dll.json)
struct CGlowPropertyData {
    void* m_pVTable;
    Vector m_fGlowColor;          // +0x08
    int32_t m_iGlowTeam;          // +0x14
    int32_t m_nGlowState;
    int32_t m_nGlowContext;
    uint64_t m_pGlowCallback;
    uint64_t m_pGlowEntity;
    int32_t m_iGlowType;          // +0x30
    int32_t m_nGlowRange;         // +0x34
    int32_t m_nGlowRangeMin;      // +0x38
    Color m_glowColorOverride;    // +0x3c
    bool m_bFlashing;             // +0x40
    bool m_bGlowing;              // +0x41
    uint16_t m_nGlowFlags;
    uint32_t m_nGlowPad;
};
static_assert(offsetof(CGlowPropertyData, m_iGlowType) == 0x30, "m_iGlowType");
static_assert(offsetof(CGlowPropertyData, m_bGlowing) == 0x41, "m_bGlowing");
static_assert(sizeof(CGlowPropertyData) == 0x48, "CGlowPropertyData");

class CEntityInstance {
public:
    virtual void* GetSchemaBinding() { return nullptr; }
    virtual ~CEntityInstance();

    CUtlSymbolLargeRaw m_iszPrivateVScripts;
    CEntityIdentity* m_pEntity;
    void* m_pEntityComponentList;
    uint32_t m_worldGroupId;
    uint32_t m_nEntityFlags;
    void* m_pWorldGroup;
    CScriptComponent* m_CScriptComponent;
};
static_assert(sizeof(CEntityInstance) == 0x38, "CEntityInstance");

class CBaseEntity : public CEntityInstance {
public:
    CBodyComponent* m_CBodyComponent;
    CNetworkTransmitComponent m_NetworkTransmitComponent;
    CUtlVectorStorage<void*> m_aThinkFunctions;
    int32_t m_iCurrentThinkContext;
    int32_t m_nLastThinkTick;
    CGameSceneNode* m_pGameSceneNode;
    bool m_isSteadyState;
    uint8_t m_nSteadyStateFlags;
    uint16_t m_nSteadyStateSeq;
    uint32_t m_nSteadyStateTick;
    float m_lastNetworkChange;
    uint32_t m_nNetworkChangeSeq;
    void* m_pNetworkChangeList;
    CUtlVectorStorage<void*> m_ResponseContexts;
    CUtlSymbolLargeRaw m_iszResponseContext;
    CUtlVectorStorage<void*> m_vecEntityListeners;
    void* m_pResponseSystem;
    int32_t m_iHealth;
    int32_t m_iMaxHealth;
    uint8_t m_lifeState;
    uint8_t m_takedamage;
    bool m_bIsNPC;
    bool m_bIsDACNPC;
    uint8_t m_MoveCollide;
    uint8_t m_MoveType;
    uint8_t m_nWaterTouch;
    uint8_t m_nSlimeTouch;
    bool m_bRestoreInHierarchy;
    uint8_t m_bRestoreParent;
    uint16_t m_nHierarchyFlags;
    uint32_t m_nHierarchyDepth;
    CUtlSymbolLargeRaw m_target;
    float m_flMoveDoneTime;
    CHandleRaw m_hDamageFilter;
    CUtlSymbolLargeRaw m_iszDamageFilterName;
    float m_flAnimTime;
    float m_flSimulationTime;
    float m_flCreateTime;
    bool m_bClientSideRagdoll;
    uint8_t m_ubInterpolationFrame;
    uint8_t m_PreStasisMoveType;
    uint8_t m_iTeamNum;
    CUtlSymbolLargeRaw m_iGlobalname;
    int32_t m_iSentToClients;
    float m_flSpeed;
    uint32_t m_iHammerID;
    uint32_t m_spawnflags;
    int32_t m_nNextThinkTick;
    int32_t m_nSimulationTick;
    CEntityIOOutputData m_OnKilled;
    uint32_t m_fFlags;
    Vector m_vecAbsVelocity;
    CNetworkVelocityVector m_vecVelocity;
    void* m_pVelocityParent;
    Vector m_vecBaseVelocity;
    int32_t m_nPushEnumCount;
    CCollisionProperty* m_pCollision;
    CHandleRaw m_hEffectEntity;
    CHandleRaw m_hOwnerEntity;
    uint32_t m_fEffects;
    CHandleRaw m_hGroundEntity;
    float m_flFriction;
    float m_flElasticity;
    uint8_t m_Gender;
    uint8_t m_nWaterLevel;
    bool m_bSimulatedEveryTick;
    bool m_bAnimatedEveryTick;
    uint8_t m_nMinCPULevel;
    uint8_t m_nMaxCPULevel;
    uint8_t m_nMinGPULevel;
    uint8_t m_nMaxGPULevel;
    uint8_t m_iTextureFrameIndex;
    bool m_bSessionPersister;
    bool m_bDisableLowViolence;
    uint8_t m_nWaterType;
    uint32_t m_iEFlags;
    CUtlVectorStorage<void*> m_DamageModifiers;
    CUtlVectorStorage<void*> m_DamageModifierRefs;
    CEntityIOOutputData m_OnUser1;
    CEntityIOOutputData m_OnUser2;
    CEntityIOOutputData m_OnUser3;
    CEntityIOOutputData m_OnUser4;
    int32_t m_iInitialTeamNum;
    float m_flNavIgnoreUntilTime;
    Vector m_vecAngVelocity;
    float m_flGroundChangeTime;
    float m_flGravity;
    bool m_bNetworkQuantizeOriginAndAngles;
    bool m_bLagCompensate;
    uint16_t m_nLagCompensateFlags;
    float m_flOverriddenFriction;
    CHandleRaw m_pBlocker;
    float m_flLocalTime;
    float m_flVPhysicsUpdateLocalTime;
};
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity");

// Authentic Source 2 CBaseModelEntity (0x638 B, work/schemas/server.dll.json)
class CBaseModelEntity : public CBaseEntity {
public:
    CBaseModelEntity();

    CRenderComponent* m_CRenderComponent;     // +0x440
    uint8_t m_nRenderMode;                    // +0x448
    uint8_t m_nRenderFX;                      // +0x449
    bool m_bAllowFadeInView;                  // +0x44a
    Color m_clrRender;                        // +0x44b
    uint8_t m_nRenderFlags;
    uint32_t m_RenderAttributeIDs[4];         // +0x450
    Vector4D m_RenderAttributeValues[4];      // +0x460
    uint32_t m_LightGroup;                    // +0x4a0
    bool m_bRenderToCubemaps;                 // +0x4a4
    uint8_t m_nCubemapFlags;
    uint16_t m_nRenderAlign;
    CCollisionPropertyData m_Collision;       // +0x4a8
    CGlowPropertyData m_Glow;                 // +0x550
    float m_flGlowBackfaceMult;               // +0x598
    float m_fadeMinDist;                      // +0x59c
    float m_fadeMaxDist;                      // +0x5a0
    float m_flFadeScale;                      // +0x5a4
    float m_flShadowStrength;                 // +0x5a8
    int32_t m_nAddDecal;                      // +0x5ac
    Vector m_vDecalPosition;                  // +0x5b0
    Vector m_vDecalForwardAxis;               // +0x5bc
    float m_flDecalHealBloodRate;             // +0x5c8
    float m_flDecalHealHeightRate;            // +0x5cc
    CNetworkVelocityVector m_vecViewOffset;   // +0x5d0
    void* m_pViewOffsetParent;                // +0x630
};
static_assert(offsetof(CBaseModelEntity, m_Collision) == 0x4a8, "m_Collision");
static_assert(offsetof(CBaseModelEntity, m_Glow) == 0x550, "m_Glow");
static_assert(offsetof(CBaseModelEntity, m_vecViewOffset) == 0x5d0, "m_vecViewOffset");
static_assert(sizeof(CBaseModelEntity) == 0x638, "CBaseModelEntity");

// Authentic Source 2 CBaseToggle (0x6b8 B, work/schemas/server.dll.json)
class CBaseToggle : public CBaseModelEntity {
public:
    CBaseToggle()
        : m_bAlwaysFireBlockedOutputs(false)
        , m_hActivator()
        , m_sMaster()
    {}

    int32_t m_toggle_state;           // +0x638
    float m_flMoveDistance;           // +0x63c
    float m_flWait;                   // +0x640
    float m_flLip;                    // +0x644
    bool m_bAlwaysFireBlockedOutputs; // +0x648
    Vector m_vecPosition1;            // +0x64c
    Vector m_vecPosition2;            // +0x658
    QAngle m_vecMoveAng;              // +0x664
    QAngle m_vecAngle1;               // +0x670
    QAngle m_vecAngle2;               // +0x67c
    float m_flHeight;                 // +0x688
    CEntityHandle m_hActivator;       // +0x68c
    Vector m_vecFinalDest;            // +0x690
    QAngle m_vecFinalAngle;           // +0x69c
    int32_t m_movementType;           // +0x6a8
    int32_t m_nToggleReserved;
    CUtlSymbolLarge m_sMaster;        // +0x6b0
};
static_assert(offsetof(CBaseToggle, m_hActivator) == 0x68c, "m_hActivator");
static_assert(offsetof(CBaseToggle, m_sMaster) == 0x6b0, "m_sMaster");
static_assert(sizeof(CBaseToggle) == 0x6b8, "CBaseToggle");

// Authentic Source 2 CBaseTrigger (0x7e0 B, work/schemas/server.dll.json)
class CBaseTrigger : public CBaseModelEntity {
public:
    CBaseTrigger();

    int32_t m_toggle_state;
    float m_flMoveDistance;
    float m_flWait;
    float m_flLip;
    bool m_bAlwaysFireBlockedOutputs;
    Vector m_vecPosition1;
    Vector m_vecPosition2;
    QAngle m_vecMoveAng;
    QAngle m_vecAngle1;
    QAngle m_vecAngle2;
    float m_flHeight;
    CHandleRaw m_hActivator;
    Vector m_vecFinalDest;
    QAngle m_vecFinalAngle;
    int32_t m_movementType;
    int32_t m_nToggleReserved;
    CUtlSymbolLargeRaw m_sMaster;
    bool m_bDisabled;                               // +0x6b8
    CUtlSymbolLargeRaw m_iFilterName;               // +0x6c0
    CHandleRaw m_hFilter;                           // +0x6c8
    int32_t m_nFilterReserved;
    CEntityIOOutputData m_OnStartTouch;             // +0x6d0
    CEntityIOOutputData m_OnStartTouchAll;          // +0x6f8
    CEntityIOOutputData m_OnEndTouch;               // +0x720
    CEntityIOOutputData m_OnEndTouchAll;            // +0x748
    CEntityIOOutputData m_OnTouching;               // +0x770
    CEntityIOOutputData m_OnNotTouching;            // +0x798
    CUtlVectorStorage<CHandleRaw> m_hTouchingEntities; // +0x7c0
    bool m_bClientSidePredicted;                    // +0x7d8
};
static_assert(offsetof(CBaseTrigger, m_bDisabled) == 0x6b8, "m_bDisabled");
static_assert(offsetof(CBaseTrigger, m_OnStartTouch) == 0x6d0, "m_OnStartTouch");
static_assert(offsetof(CBaseTrigger, m_hTouchingEntities) == 0x7c0, "m_hTouchingEntities");
static_assert(sizeof(CBaseTrigger) == 0x7e0, "CBaseTrigger");

// =========================================================================
// CBaseModelEntity Subclasses
// =========================================================================

// server.dll @ 0x43c8e0 (181 B): CFuncOccluder
class CFuncOccluder : public CBaseModelEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CFuncOccluder() : m_bStartDisabled(false) {}

    bool m_bStartDisabled; // +0x638
};
static_assert(sizeof(CFuncOccluder) == 0x640, "CFuncOccluder");

// server.dll @ 0x845070 (182 B): CFunc_LOD
class CFunc_LOD : public CBaseModelEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CFunc_LOD() : m_nDisappearMinDist(0), m_nDisappearMaxDist(0) {}

    int32_t m_nDisappearMinDist; // +0x638
    int32_t m_nDisappearMaxDist; // +0x63c
};
static_assert(sizeof(CFunc_LOD) == 0x640, "CFunc_LOD");

// server.dll @ 0x440030 (181 B): CMarkupVolume
class CMarkupVolume : public CBaseModelEntity {
public:
    CMarkupVolume() : m_bEnabled(true) {}
    bool m_bEnabled; // +0x638
};
static_assert(sizeof(CMarkupVolume) == 0x640, "CMarkupVolume");

class CMarkupVolumeLeaf : public CBaseModelEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CMarkupVolumeLeaf() : m_bEnabled(true) {}
    bool m_bEnabled;
};
static_assert(sizeof(CMarkupVolumeLeaf) == 0x640, "CMarkupVolumeLeaf");

// server.dll @ 0x4400f0 (241 B): CMarkupVolumeTagged
class CMarkupVolumeTaggedBase : public CMarkupVolume {
public:
    CMarkupVolumeTaggedBase()
        : m_vecGroupNames()
        , m_vecTagNames()
        , m_bIsGroup(false)
        , m_bGroupByPrefab(false)
        , m_bGroupByVolume(false)
        , m_bGroupOtherGroups(false)
        , m_bIsInGroup(false)
    {}

    CUtlVectorRaw<CUtlSymbolLargeRaw> m_vecGroupNames; // +0x640
    CUtlVectorRaw<CUtlSymbolLargeRaw> m_vecTagNames;   // +0x658
    bool m_bIsGroup;                                   // +0x670
    bool m_bGroupByPrefab;                             // +0x671
    bool m_bGroupByVolume;                             // +0x672
    bool m_bGroupOtherGroups;                          // +0x673
    bool m_bIsInGroup;                                 // +0x674
};
static_assert(sizeof(CMarkupVolumeTaggedBase) == 0x678, "CMarkupVolumeTaggedBase");

class CMarkupVolumeTagged : public CMarkupVolume {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CMarkupVolumeTagged()
        : m_vecGroupNames()
        , m_vecTagNames()
        , m_bIsGroup(false)
        , m_bGroupByPrefab(false)
        , m_bGroupByVolume(false)
        , m_bIsInGroup(false)
    {}

    CUtlVectorRaw<CUtlSymbolLargeRaw> m_vecGroupNames;
    CUtlVectorRaw<CUtlSymbolLargeRaw> m_vecTagNames;
    bool m_bIsGroup;
    bool m_bGroupByPrefab;
    bool m_bGroupByVolume;
    bool m_bGroupOtherGroups;
    bool m_bIsInGroup;
};
static_assert(sizeof(CMarkupVolumeTagged) == 0x678, "CMarkupVolumeTagged");

// server.dll @ 0x88eab0 (241 B x4: CMarkupVolumeTagged_Group, _Nav, _NavHLVR, _NavL4D)
class CMarkupVolumeTagged_Group : public CMarkupVolume {
public:
    CMarkupVolumeTagged_Group()
        : m_vecGroupNames()
        , m_vecTagNames()
        , m_bIsGroup(false)
        , m_bGroupByPrefab(false)
        , m_bGroupByVolume(false)
        , m_bIsInGroup(false)
    {}

    CUtlVectorRaw<CUtlSymbolLargeRaw> m_vecGroupNames;
    CUtlVectorRaw<CUtlSymbolLargeRaw> m_vecTagNames;
    bool m_bIsGroup;
    bool m_bGroupByPrefab;
    bool m_bGroupByVolume;
    bool m_bGroupOtherGroups;
    bool m_bIsInGroup;
};
class CMarkupVolumeTagged_GroupLeaf : public CMarkupVolumeTagged_Group {
public:
    void* GetSchemaBinding() override { return nullptr; }
};
static_assert(sizeof(CMarkupVolumeTagged_GroupLeaf) == 0x678, "CMarkupVolumeTagged_GroupLeaf");

// server.dll @ 0x440440 (241 B x3: CMarkupVolumeWithRef, _AI_HLVR, _NavCitadel)
class CMarkupVolumeWithRef : public CMarkupVolumeTagged_Group {
public:
    void* GetSchemaBinding() override { return nullptr; }
    bool m_bUseRef;  // +0x678
    Vector m_vRefPos;// +0x67c
    float m_flRefDot;// +0x688
};
static_assert(offsetof(CMarkupVolumeWithRef, m_vRefPos) == 0x67c, "m_vRefPos");
static_assert(sizeof(CMarkupVolumeWithRef) == 0x690, "CMarkupVolumeWithRef");

// server.dll @ 0x44cfa0 (202 B): CFuncNavBlocker & 0xa03480 (202 B): CScriptNavBlocker
class CFuncNavBlockerBase : public CBaseModelEntity {
public:
    CFuncNavBlockerBase()
        : m_bDisabled(false)
        , m_nBlockedTeamNumber(-1)
        , m_iszNavBlockerName()
    {}

    bool m_bDisabled;                      // +0x638
    int32_t m_nBlockedTeamNumber;          // +0x63c
    CUtlSymbolLarge m_iszNavBlockerName;   // +0x640
};
static_assert(sizeof(CFuncNavBlockerBase) == 0x648, "CFuncNavBlockerBase");

class CFuncNavBlocker : public CBaseModelEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CFuncNavBlocker()
        : m_bDisabled(false)
        , m_nBlockedTeamNumber(-1)
        , m_iszNavBlockerName()
    {}

    bool m_bDisabled;
    int32_t m_nBlockedTeamNumber;
    CUtlSymbolLarge m_iszNavBlockerName;
};
static_assert(sizeof(CFuncNavBlocker) == 0x648, "CFuncNavBlocker");

class CScriptNavBlocker : public CFuncNavBlockerBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
    Vector m_vExtent; // +0x648
};
static_assert(sizeof(CScriptNavBlocker) == 0x658, "CScriptNavBlocker");

// server.dll @ 0x7fb4d0 (195 B x2: CFuncVPhysicsClip, CTriggerVolume)
class CFuncVPhysicsClip : public CBaseModelEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlSymbolLarge m_iFilterName; // +0x638
    CEntityHandle m_hFilter;       // +0x640
    bool m_bDisabled;              // +0x644
};
static_assert(sizeof(CFuncVPhysicsClip) == 0x648, "CFuncVPhysicsClip");

// server.dll @ 0x818610 (204 B): CDynamicLight
class CDynamicLight : public CBaseModelEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CDynamicLight()
        : m_Flags(0)
        , m_LightStyle(0)
        , m_Radius(0.0f)
        , m_Exponent(0)
        , m_InnerAngle(0.0f)
        , m_OuterAngle(0.0f)
        , m_SpotRadius(0.0f)
    {}

    uint8_t m_ActualFlags; // +0x638
    uint8_t m_Flags;       // +0x639
    uint8_t m_LightStyle;  // +0x63a
    bool m_On;             // +0x63b
    float m_Radius;        // +0x63c
    int32_t m_Exponent;    // +0x640
    float m_InnerAngle;    // +0x644
    float m_OuterAngle;    // +0x648
    float m_SpotRadius;    // +0x64c
};
static_assert(sizeof(CDynamicLight) == 0x650, "CDynamicLight");

// server.dll @ 0x7fb350 (184 B): CFuncConveyor
class CFuncConveyor : public CBaseModelEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CFuncConveyor() : m_flConveyorSpeed(0.0f) {}

    uint64_t m_nConveyorState;
    Vector m_vecMoveDir;     // +0x640
    float m_flConveyorSpeed; // +0x64c
};
static_assert(offsetof(CFuncConveyor, m_flConveyorSpeed) == 0x64c, "m_flConveyorSpeed");
static_assert(sizeof(CFuncConveyor) == 0x650, "CFuncConveyor");

// server.dll @ 0x7fb5a0 (189 B): CFuncInteractionLayerClip
class CFuncInteractionLayerClip : public CBaseModelEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    bool m_bDisabled;                    // +0x638
    CUtlSymbolLarge m_iszInteractsAs;    // +0x640
    CUtlSymbolLarge m_iszInteractsWith;  // +0x648
};
static_assert(sizeof(CFuncInteractionLayerClip) == 0x650, "CFuncInteractionLayerClip");

// server.dll @ 0x447a90 (182 B): CSpotlightEnd
class CSpotlightEnd : public CBaseModelEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CSpotlightEnd() : m_flLightScale(0.0f), m_Radius(0.0f) {}

    float m_flLightScale;   // +0x638
    float m_Radius;         // +0x63c
    Vector m_vSpotlightDir; // +0x640
    Vector m_vSpotlightOrg; // +0x64c
};
static_assert(sizeof(CSpotlightEnd) == 0x658, "CSpotlightEnd");

// server.dll @ 0x44f480 (224 B): CFogVolume
class CFogVolume : public CBaseModelEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CFogVolume()
        : m_fogName()
        , m_postProcessName()
        , m_colorCorrectionName()
        , m_hFogController()
        , m_hPostProcessController()
        , m_hColorCorrectionController()
        , m_bDisabled(false)
        , m_bInFogVolumesList(false)
    {}

    CUtlSymbolLarge m_fogName;                  // +0x638
    CUtlSymbolLarge m_postProcessName;          // +0x640
    CUtlSymbolLarge m_colorCorrectionName;      // +0x648
    CEntityHandle m_hFogController;             // +0x650
    CEntityHandle m_hPostProcessController;     // +0x654
    CEntityHandle m_hColorCorrectionController; // +0x658
    bool m_bDisabled;                           // +0x65c
    bool m_bInFogVolumesList;                   // +0x65d
};
static_assert(sizeof(CFogVolume) == 0x660, "CFogVolume");

// server.dll @ 0x837880 (223 B): CEnvExplosion
class CEnvExplosion : public CBaseModelEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEnvExplosion()
        : m_hInflictor()
        , m_iszCustomEffectName()
        , m_iszCustomSoundName()
        , m_iszParticleEffectName()
        , m_hEntityIgnore()
        , m_hAttackingEntity()
    {}

    int32_t m_iMagnitude;                    // +0x638
    int32_t m_iRadiusOverride;               // +0x63c
    float m_spriteScale;                     // +0x640
    float m_flDamageForce;                   // +0x644
    CEntityHandle m_hInflictor;              // +0x648
    int32_t m_iCustomDamageType;             // +0x64c
    int32_t m_nClassIgnore;                  // +0x650
    int32_t m_nClassIgnore2;                 // +0x654
    CUtlSymbolLarge m_iszCustomEffectName;   // +0x658
    CUtlSymbolLarge m_iszCustomSoundName;    // +0x660
    CUtlSymbolLarge m_iszParticleEffectName; // +0x668
    uint64_t m_nExplosionFlags;              // +0x670
    CUtlSymbolLarge m_hEntityIgnore;         // +0x678
    CEntityHandle m_hAttackingEntity;        // +0x680
};
static_assert(sizeof(CEnvExplosion) == 0x688, "CEnvExplosion");

// server.dll @ 0x43cc70 (198 B): CFuncRotating
class CFuncRotating : public CBaseModelEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CFuncRotating()
        : m_NoiseRunning()
        , m_flBlockDamage(0.0f)
        , m_hActivator()
    {}

    QAngle m_vecMoveAng;               // +0x638
    float m_flFanFriction;             // +0x644
    float m_flAttenuation;             // +0x648
    float m_flVolume;                  // +0x64c
    float m_flTargetSpeed;             // +0x650
    float m_flMaxSpeed;                // +0x654
    float m_flBlockDamageTime;         // +0x658
    int32_t m_nRotationAxis;           // +0x65c
    CUtlSymbolLarge m_NoiseRunning;    // +0x660
    bool m_bReversed;                  // +0x668
    bool m_bAccelDecel;                // +0x669
    uint16_t m_nRotateFlags;
    float m_flBlockDamage;             // +0x66c
    CEntityHandle m_hActivator;        // +0x670
    QAngle m_vecPrevLocalAngles;       // +0x674
    QAngle m_angStart;                 // +0x680
    bool m_bStopAtStartPos;            // +0x68c
    Vector m_vecClientOrigin;          // +0x690
    float m_flClientAngles;            // +0x69c
};
static_assert(sizeof(CFuncRotating) == 0x6a0, "CFuncRotating");

// server.dll @ 0x896dd0 (242 B): CTriggerBrush
class CTriggerBrush : public CBaseModelEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEntityIOOutput m_OnStartTouch; // +0x638
    CEntityIOOutput m_OnEndTouch;   // +0x660
    CEntityIOOutput m_OnUse;        // +0x688
    int32_t m_iInputFilter;         // +0x6b0
    int32_t m_iDontMessageParent;   // +0x6b4
};
static_assert(sizeof(CTriggerBrush) == 0x6b8, "CTriggerBrush");

// server.dll @ 0x8664c0 (235 B): CGunTarget (inherits CBaseToggle)
class CGunTargetBase : public CBaseModelEntity {
public:
    CGunTargetBase() : m_hActivator(), m_sMaster() {
        m_bAlwaysFireBlockedOutputs = false;
    }

    int32_t m_toggle_state;
    float m_flMoveDistance;
    float m_flWait;
    float m_flLip;
    bool m_bAlwaysFireBlockedOutputs;
    Vector m_vecPosition1;
    Vector m_vecPosition2;
    QAngle m_vecMoveAng;
    QAngle m_vecAngle1;
    QAngle m_vecAngle2;
    float m_flHeight;
    CEntityHandle m_hActivator;
    Vector m_vecFinalDest;
    QAngle m_vecFinalAngle;
    int32_t m_movementType;
    int32_t m_nToggleReserved;
    CUtlSymbolLarge m_sMaster;
};
static_assert(sizeof(CGunTargetBase) == 0x6b8, "CGunTargetBase");

class CGunTarget : public CGunTargetBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
    bool m_on;                   // +0x6b8
    CEntityHandle m_hTargetEnt;  // +0x6bc
    CEntityIOOutput m_OnDeath;   // +0x6c0
};
static_assert(sizeof(CGunTarget) == 0x6e8, "CGunTarget");

// =========================================================================
// CBaseTrigger Subclasses
// =========================================================================

// server.dll @ 0x3c0a10 (195 B): CTonemapTrigger
class CTonemapTrigger : public CBaseTrigger {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlSymbolLarge m_tonemapControllerName; // +0x7e0
    CEntityHandle m_hTonemapController;      // +0x7e8
};
static_assert(sizeof(CTonemapTrigger) == 0x7f0, "CTonemapTrigger");

// server.dll @ 0x44a600 (185 B): CTriggerTeleport
class CTriggerTeleport : public CBaseTrigger {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlSymbolLarge m_iLandmark; // +0x7e0
    bool m_bUseLandmarkAngles;   // +0x7e8
    bool m_bMirrorPlayer;        // +0x7e9
};
static_assert(sizeof(CTriggerTeleport) == 0x7f0, "CTriggerTeleport");

// server.dll @ 0x449930 (202 B x2: CTriggerMultiple, CTriggerRemove)
class CTriggerMultipleBase : public CBaseTrigger {
public:
    CEntityIOOutput m_OnTrigger; // +0x7e0
};
static_assert(sizeof(CTriggerMultipleBase) == 0x808, "CTriggerMultipleBase");

class CTriggerMultiple : public CBaseTrigger {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEntityIOOutput m_OnTrigger;
};
static_assert(sizeof(CTriggerMultiple) == 0x808, "CTriggerMultiple");

// server.dll @ 0x987240 (202 B): CTriggerOnce
class CTriggerOnce : public CTriggerMultipleBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
};
static_assert(sizeof(CTriggerOnce) == 0x808, "CTriggerOnce");

// server.dll @ 0x9870f0 (202 B x2: CScriptTriggerMultiple, CScriptTriggerOnce)
class CScriptTriggerMultiple : public CTriggerMultipleBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
    Vector m_vExtent; // +0x808
};
static_assert(sizeof(CScriptTriggerMultiple) == 0x818, "CScriptTriggerMultiple");

// server.dll @ 0x988280 (209 B): CTriggerActiveWeaponDetect
class CTriggerActiveWeaponDetect : public CBaseTrigger {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEntityIOOutput m_OnTouchedActiveWeapon; // +0x7e0
    CUtlSymbolLarge m_iszWeaponClassName;    // +0x808
};
static_assert(sizeof(CTriggerActiveWeaponDetect) == 0x810, "CTriggerActiveWeaponDetect");

// server.dll @ 0x9884b0 (202 B): CTriggerDetectBulletFire
class CTriggerDetectBulletFire : public CBaseTrigger {
public:
    void* GetSchemaBinding() override { return nullptr; }
    bool m_bPlayerFireOnly;                  // +0x7e0
    CEntityIOOutput m_OnDetectedBulletFire;  // +0x7e8
};
static_assert(sizeof(CTriggerDetectBulletFire) == 0x810, "CTriggerDetectBulletFire");

// server.dll @ 0x44a470 (229 B): CChangeLevel
class CChangeLevel : public CBaseTrigger {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CChangeLevel()
        : m_sMapName()
        , m_sLandmarkName()
        , m_OnChangeLevel()
        , m_bTouched(false)
        , m_bNoTouch(false)
        , m_bNewChapter(false)
    {}

    CUtlSymbolLarge m_sMapName;      // +0x7e0
    CUtlSymbolLarge m_sLandmarkName; // +0x7e8
    CEntityIOOutput m_OnChangeLevel; // +0x7f0
    bool m_bTouched;                 // +0x818
    bool m_bNoTouch;                 // +0x819
    bool m_bNewChapter;              // +0x81a
};
static_assert(sizeof(CChangeLevel) == 0x820, "CChangeLevel");

// server.dll @ 0x987d40 (219 B): CTriggerProximity
class CTriggerProximity : public CBaseTrigger {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEntityHandle m_hMeasureTarget;                         // +0x7e0
    CUtlSymbolLarge m_iszMeasureTarget;                     // +0x7e8
    float m_fRadius;                                        // +0x7f0
    int32_t m_nTouchers;                                    // +0x7f4
    CEntityOutputTemplate<float> m_NearestEntityDistance;   // +0x7f8
};
static_assert(sizeof(CTriggerProximity) == 0x820, "CTriggerProximity");

// server.dll @ 0x987f60 (229 B): CTriggerImpact
class CTriggerImpact : public CTriggerMultipleBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
    float m_flMagnitude;                         // +0x808
    float m_flNoise;                             // +0x80c
    float m_flViewkick;                          // +0x810
    float m_flImpactPad;
    CEntityOutputTemplate<Vector> m_pOutputForce; // +0x818
};
static_assert(sizeof(CTriggerImpact) == 0x840, "CTriggerImpact");

// server.dll @ 0x988600 (250 B): CTriggerDetectExplosion
class CTriggerDetectExplosionBase : public CBaseTrigger {
public:
    CTriggerDetectExplosionBase()
        : m_vecExplosions()
        , m_iszFilterClass()
        , m_iszFilterName()
        , m_pExplosionOwner(nullptr)
        , m_pLastInflictor(nullptr)
    {}

    CUtlVectorRaw<void*> m_vecExplosions; // +0x7e0
    CUtlSymbolLarge m_iszFilterClass;     // +0x7f8
    CUtlSymbolLarge m_iszFilterName;      // +0x800
    void* m_pExplosionOwner;              // +0x808
    void* m_pLastInflictor;               // +0x810
};
class CTriggerDetectExplosion : public CTriggerDetectExplosionBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEntityIOOutput m_OnDetectedExplosion; // +0x818
};
static_assert(sizeof(CTriggerDetectExplosion) == 0x840, "CTriggerDetectExplosion");

template <typename T>
void* SchemaStaticHelper(int action, void* pObject) {
    switch (action) {
        case 2:
            return new T;
        case 3:
            delete static_cast<T*>(pObject);
            return reinterpret_cast<void*>(1);
        case 4:
            return new (pObject) T;
        case 5:
            static_cast<T*>(pObject)->~T();
            return reinterpret_cast<void*>(1);
        case 6:
            return static_cast<T*>(pObject)->GetSchemaBinding();
        default:
            return nullptr;
    }
}

template void* SchemaStaticHelper<CFuncOccluder>(int, void*);
template void* SchemaStaticHelper<CFunc_LOD>(int, void*);
template void* SchemaStaticHelper<CMarkupVolumeLeaf>(int, void*);
template void* SchemaStaticHelper<CMarkupVolumeTagged>(int, void*);
template void* SchemaStaticHelper<CMarkupVolumeTagged_GroupLeaf>(int, void*);
template void* SchemaStaticHelper<CMarkupVolumeWithRef>(int, void*);
template void* SchemaStaticHelper<CFuncNavBlocker>(int, void*);
template void* SchemaStaticHelper<CScriptNavBlocker>(int, void*);
template void* SchemaStaticHelper<CFuncVPhysicsClip>(int, void*);
template void* SchemaStaticHelper<CDynamicLight>(int, void*);
template void* SchemaStaticHelper<CFuncConveyor>(int, void*);
template void* SchemaStaticHelper<CFuncInteractionLayerClip>(int, void*);
template void* SchemaStaticHelper<CSpotlightEnd>(int, void*);
template void* SchemaStaticHelper<CFogVolume>(int, void*);
template void* SchemaStaticHelper<CEnvExplosion>(int, void*);
template void* SchemaStaticHelper<CFuncRotating>(int, void*);
template void* SchemaStaticHelper<CTriggerBrush>(int, void*);
template void* SchemaStaticHelper<CGunTarget>(int, void*);
template void* SchemaStaticHelper<CTonemapTrigger>(int, void*);
template void* SchemaStaticHelper<CTriggerTeleport>(int, void*);
template void* SchemaStaticHelper<CTriggerMultiple>(int, void*);
template void* SchemaStaticHelper<CTriggerOnce>(int, void*);
template void* SchemaStaticHelper<CScriptTriggerMultiple>(int, void*);
template void* SchemaStaticHelper<CTriggerActiveWeaponDetect>(int, void*);
template void* SchemaStaticHelper<CTriggerDetectBulletFire>(int, void*);
template void* SchemaStaticHelper<CChangeLevel>(int, void*);
template void* SchemaStaticHelper<CTriggerProximity>(int, void*);
template void* SchemaStaticHelper<CTriggerImpact>(int, void*);
template void* SchemaStaticHelper<CTriggerDetectExplosion>(int, void*);
