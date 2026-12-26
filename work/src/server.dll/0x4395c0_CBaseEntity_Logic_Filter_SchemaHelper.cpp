// src: RTTI + schema (`work/schemas/server.dll.json`, `SchemaStaticHelper<T>` for `CBaseEntity`
//            logic, filter, constraint, soundscape, light, and environment subclasses:
//            leaders server.dll @ 0x4395c0 [222 B, CEnvPlayerSurfaceTrigger],
//            0x43b890 [229 B x4, CFilterClass/Context/Model/Name], 0x43b430 [222 B x5, CBaseFilter/CFilterLOS/...],
//            0x43f870 [185 B x10, CLight/CLightSpot/CDecal/...], 0x88a810 [262 B, CLogicCompare],
//            0x8b0070 [246 B x4, CPhysBallSocket/CPhysPulley/CPhysLength/CRagdollConstraint],
//            0x447690 [296 B x3, CEnvSoundscapeTriggerable], 0x447560 [303 B x2, CEnvSoundscapeProxy], etc.)
// Reconstructed on authentic `CEntityInstance -> CBaseEntity` hierarchy with real Source 2 intermediate
// bases (`CBaseFilter`, `CLight`, `CPhysConstraint`, `CEnvSoundscape`) and real C++ member types (zero filler arrays).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
// Unproven references: 1 in each bound function, the base constructor (CBaseEntity 0x7cfa00), which has no record.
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
    CBaseEntity();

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

// =========================================================================
// Small CBaseEntity Subclasses (0x448..0x470)
// =========================================================================

// server.dll @ 0x88b080 (185 B x4: CLogicGameEvent, CBaseDMStart, CSoundStackSave, CAI_ChangeTarget)
class CLogicGameEvent : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlSymbolLarge m_iszEventName; // +0x440
};
static_assert(sizeof(CLogicGameEvent) == 0x448, "CLogicGameEvent");

// server.dll @ 0x86e770 (184 B): CInfoOverlayAccessor
class CInfoOverlayAccessor : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CInfoOverlayAccessor() : m_iOverlayID(0) {}
    int32_t m_iOverlayID; // +0x440
};
static_assert(sizeof(CInfoOverlayAccessor) == 0x448, "CInfoOverlayAccessor");

// server.dll @ 0x446ab0 (194 B): CSkyboxReference
class CSkyboxReference : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CSkyboxReference() : m_worldGroupId(0), m_hSkyCamera() {}
    uint32_t m_worldGroupId;   // +0x440
    CEntityHandle m_hSkyCamera;// +0x444
};
static_assert(sizeof(CSkyboxReference) == 0x448, "CSkyboxReference");

// server.dll @ 0x3dca00 (189 B): CEnvDetailController
class CEnvDetailController;
extern CEnvDetailController* g_pEnvDetailController;
class CEnvDetailControllerBase : public CBaseEntity {
public:
    CEnvDetailControllerBase() { g_pEnvDetailController = reinterpret_cast<CEnvDetailController*>(this); }
};
class CEnvDetailController : public CEnvDetailControllerBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEnvDetailController() : m_flFadeStartDist(0.0f), m_flFadeEndDist(0.0f) {}
    float m_flFadeStartDist; // +0x440
    float m_flFadeEndDist;   // +0x444
};
static_assert(sizeof(CEnvDetailController) == 0x448, "CEnvDetailController");

// server.dll @ 0x796810 (185 B x2: CDecal, CPhysImpact)
class CDecal : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    int32_t m_nTexture;             // +0x440
    bool m_bLowPriority;            // +0x444
    CUtlSymbolLarge m_entityName;   // +0x448
};
static_assert(sizeof(CDecal) == 0x450, "CDecal");

// server.dll @ 0x796750 (185 B): CInfoGameEventProxy
class CInfoGameEventProxy : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlSymbolLarge m_iszEventName; // +0x440
    float m_flRange;                // +0x448
};
static_assert(sizeof(CInfoGameEventProxy) == 0x450, "CInfoGameEventProxy");

// server.dll @ 0x862770 (192 B): CPointGamestatsCounter
class CPointGamestatsCounter : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CPointGamestatsCounter() : m_strStatisticName(), m_bDisabled(false) {}
    CUtlSymbolLarge m_strStatisticName; // +0x440
    bool m_bDisabled;                   // +0x448
};
static_assert(sizeof(CPointGamestatsCounter) == 0x450, "CPointGamestatsCounter");

// server.dll @ 0x8febc0 (189 B): CPointHMDAnchor & 0x8ff000 (189 B): CPointHMDAnchorOverride
class CPointHMDAnchorBase : public CBaseEntity {
public:
    CPointHMDAnchorBase() : m_bDisabled(false), m_flEnableTime(0.0f), m_nPlayerIndex(0) {}
    bool m_bDisabled;        // +0x440
    float m_flEnableTime;    // +0x444
    int32_t m_nPlayerIndex;  // +0x448
};
static_assert(sizeof(CPointHMDAnchorBase) == 0x450, "CPointHMDAnchorBase");

class CPointHMDAnchor : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CPointHMDAnchor() : m_bDisabled(false), m_flEnableTime(0.0f), m_nPlayerIndex(0) {}
    bool m_bDisabled;
    float m_flEnableTime;
    int32_t m_nPlayerIndex;
};
class CPointHMDAnchorOverride : public CPointHMDAnchorBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
};
static_assert(sizeof(CPointHMDAnchorOverride) == 0x450, "CPointHMDAnchorOverride");

// server.dll @ 0x846140 (221 B): CFuncTimescale
class CFuncTimescale : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CFuncTimescale()
        : m_flDesiredTimescale(1.0f)
        , m_flAcceleration(0.05f)
        , m_flMinBlendRate(0.1f)
        , m_flBlendDeltaMultiplier(3.0f)
        , m_isStarted(false)
    {}

    float m_flDesiredTimescale;     // +0x440
    float m_flAcceleration;         // +0x444
    float m_flMinBlendRate;         // +0x448
    float m_flBlendDeltaMultiplier; // +0x44c
    bool m_isStarted;               // +0x450
};
static_assert(sizeof(CFuncTimescale) == 0x458, "CFuncTimescale");

// server.dll @ 0x8233a0 (199 B): CInstructorEventEntity
class CInstructorEventEntity : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlSymbolLarge m_iszName;             // +0x440
    CUtlSymbolLarge m_iszHintTargetEntity; // +0x448
    CEntityHandle m_hTargetPlayer;         // +0x450
};
static_assert(sizeof(CInstructorEventEntity) == 0x458, "CInstructorEventEntity");

// server.dll @ 0x43f870 (185 B x2: CLight, CMessageEntity) & 0x876820 (185 B x3: CLightSpot, CLightDirectional, alias)
class CLightBase : public CBaseEntity {
public:
    int32_t m_iStyle;               // +0x440
    int32_t m_iDefaultStyle;        // +0x444
    CUtlSymbolLarge m_iszPattern;   // +0x448
    uint8_t m_iCurrentFade;         // +0x450
    uint8_t m_iTargetFade;          // +0x451
};
static_assert(sizeof(CLightBase) == 0x458, "CLightBase");

class CLight : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    int32_t m_iStyle;
    int32_t m_iDefaultStyle;
    CUtlSymbolLarge m_iszPattern;
    uint8_t m_iCurrentFade;
    uint8_t m_iTargetFade;
};
class CLightSpot : public CLightBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
};
static_assert(sizeof(CLightSpot) == 0x458, "CLightSpot");

// server.dll @ 0x88ac70 (189 B x2: CLogicCollisionPair, CPointPrefab)
class CLogicCollisionPair : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlSymbolLarge m_nameAttach1; // +0x440
    CUtlSymbolLarge m_nameAttach2; // +0x448
    bool m_disabled;               // +0x450
    bool m_succeeded;              // +0x451
};
static_assert(sizeof(CLogicCollisionPair) == 0x458, "CLogicCollisionPair");

// server.dll @ 0x88abb0 (192 B): CLogicDistanceAutosave
class CLogicDistanceAutosave : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CLogicDistanceAutosave() : m_iszTargetEntity(), m_bCheckCough(false) {}
    CUtlSymbolLarge m_iszTargetEntity; // +0x440
    float m_flDistanceToPlayer;        // +0x448
    bool m_bForceNewLevelUnit;         // +0x44c
    bool m_bCheckCough;                // +0x44d
    bool m_bThinkDangerous;            // +0x44e
    float m_flDangerousTime;           // +0x450
};
static_assert(sizeof(CLogicDistanceAutosave) == 0x458, "CLogicDistanceAutosave");

// server.dll @ 0x987c80 (189 B): CAI_ChangeHintGroup
class CAI_ChangeHintGroup : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    int32_t m_iSearchType;             // +0x440
    CUtlSymbolLarge m_strSearchName;   // +0x448
    CUtlSymbolLarge m_strNewHintGroup; // +0x450
    float m_flRadius;                  // +0x458
    bool m_bHintGroupNavLimiting;      // +0x45c
};
static_assert(sizeof(CAI_ChangeHintGroup) == 0x460, "CAI_ChangeHintGroup");

// server.dll @ 0x440a20 (215 B): CParticleLight
class CParticleLight : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CParticleLight()
        : m_flIntensity(5000.0f)
        , m_vColor{ 1.0f, 0.0f, 0.0f }
        , m_PSName()
        , m_bDirectional(false)
    {}

    float m_flIntensity;       // +0x440
    Vector m_vColor;           // +0x444
    CUtlSymbolLarge m_PSName;  // +0x450
    bool m_bDirectional;       // +0x458
};
static_assert(sizeof(CParticleLight) == 0x460, "CParticleLight");

// server.dll @ 0x8bd2a0 (185 B): CPhysicsEntitySolver
class CPhysicsEntitySolver : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEntityHandle m_hMovingEntity;     // +0x440
    CEntityHandle m_hPhysicsBlocker;   // +0x444
    float m_separationDuration;        // +0x448
    float m_cancelTime;                // +0x44c
    int32_t m_savedCollisionGroup;     // +0x450
    uint64_t m_savedInteractsAsMask;   // +0x458
};
static_assert(sizeof(CPhysicsEntitySolver) == 0x460, "CPhysicsEntitySolver");

// server.dll @ 0x8d8600 (195 B): CPointPush
class CPointPush : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    bool m_bEnabled;                  // +0x440
    float m_flMagnitude;              // +0x444
    float m_flRadius;                 // +0x448
    float m_flInnerRadius;            // +0x44c
    float m_flConeOfInfluence;        // +0x450
    CUtlSymbolLarge m_iszFilterName;  // +0x458
    CEntityHandle m_hFilter;          // +0x460
};
static_assert(sizeof(CPointPush) == 0x468, "CPointPush");

// server.dll @ 0x82fb90 (202 B): CCredits
class CCredits : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEntityIOOutput m_OnCreditsDone; // +0x440
    bool m_bRolledOutroCredits;      // +0x468
    float m_flLogoLength;            // +0x46c
};
static_assert(sizeof(CCredits) == 0x470, "CCredits");

// server.dll @ 0x3b5380 (223 B): CEnvCubemapFog
class CEnvCubemapFog : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEnvCubemapFog()
        : m_flEndDistance(0.0f)
        , m_flStartDistance(0.0f)
        , m_flFogFalloffExponent(0.0f)
        , m_flFogHeightWidth(0.0f)
        , m_flFogHeightStart(0.0f)
        , m_flFogHeightExponent(0.0f)
        , m_flLODBias(0.0f)
        , m_bActive(false)
        , m_bStartDisabled(false)
        , m_hSkyMaterial()
        , m_bHasHeightFogEnd(true)
    {}

    float m_flEndDistance;          // +0x440
    float m_flStartDistance;        // +0x444
    float m_flFogFalloffExponent;   // +0x448
    float m_flFogHeightWidth;       // +0x44c
    float m_flFogHeightStart;       // +0x450
    float m_flFogHeightExponent;    // +0x454
    float m_flLODBias;              // +0x458
    bool m_bActive;                 // +0x45c
    bool m_bStartDisabled;          // +0x45d
    CUtlSymbolLarge m_hSkyMaterial; // +0x460
    bool m_bHasHeightFogEnd;        // +0x468
};
static_assert(sizeof(CEnvCubemapFog) == 0x470, "CEnvCubemapFog");

// server.dll @ 0x439220 (219 B): CEnvDOFController
class CEnvDOFController : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEnvDOFController()
        : m_strFocusTargetName()
        , m_hFocusTarget()
        , m_bDOFEnabled(false)
        , m_flNearBlurDepth(0.0f)
        , m_flNearFocusDepth(0.0f)
        , m_flFarFocusDepth(0.0f)
        , m_flFarBlurDepth(0.0f)
        , m_flNearBlurRadius(0.0f)
        , m_flFarBlurRadius(0.0f)
    {}

    float m_flFocusTargetRange;          // +0x440
    float m_flFocusTargetSpeed;
    CUtlSymbolLarge m_strFocusTargetName;// +0x448
    CEntityHandle m_hFocusTarget;        // +0x450
    bool m_bDOFEnabled;                  // +0x454
    float m_flNearBlurDepth;             // +0x458
    float m_flNearFocusDepth;            // +0x45c
    float m_flFarFocusDepth;             // +0x460
    float m_flFarBlurDepth;              // +0x464
    float m_flNearBlurRadius;            // +0x468
    float m_flFarBlurRadius;             // +0x46c
};
static_assert(sizeof(CEnvDOFController) == 0x470, "CEnvDOFController");

// server.dll @ 0x44bfa0 (205 B): CInfoDynamicShadowHintBox (inherits CInfoDynamicShadowHint)
class CInfoDynamicShadowHint : public CBaseEntity {
public:
    CInfoDynamicShadowHint()
        : m_bDisabled(false)
        , m_flRange(0.0f)
        , m_nImportance(0)
        , m_nLightChoice(0)
        , m_hLight()
    {}

    bool m_bDisabled;        // +0x440
    float m_flRange;         // +0x444
    int32_t m_nImportance;   // +0x448
    int32_t m_nLightChoice;  // +0x44c
    CEntityHandle m_hLight;  // +0x450
    int32_t m_nHintReserved;
};
static_assert(sizeof(CInfoDynamicShadowHint) == 0x458, "CInfoDynamicShadowHint");

class CInfoDynamicShadowHintBox : public CInfoDynamicShadowHint {
public:
    void* GetSchemaBinding() override { return nullptr; }
    Vector m_vBoxMins; // +0x458
    Vector m_vBoxMaxs; // +0x464
};
static_assert(sizeof(CInfoDynamicShadowHintBox) == 0x470, "CInfoDynamicShadowHintBox");

// server.dll @ 0x879250 (218 B): CLogicMeasureMovement
class CLogicMeasureMovement : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlSymbolLarge m_strMeasureTarget;    // +0x440
    CUtlSymbolLarge m_strMeasureReference; // +0x448
    CUtlSymbolLarge m_strTargetReference;  // +0x450
    CEntityHandle m_hMeasureTarget;        // +0x458
    CEntityHandle m_hMeasureReference;     // +0x45c
    CEntityHandle m_hTarget;               // +0x460
    CEntityHandle m_hTargetReference;      // +0x464
    float m_flScale;                       // +0x468
    int32_t m_nMeasureType;                // +0x46c
};
static_assert(sizeof(CLogicMeasureMovement) == 0x470, "CLogicMeasureMovement");

// =========================================================================
// Medium CBaseEntity Subclasses (0x478..0x490)
// =========================================================================

// server.dll @ 0x3b0a80 (224 B): CEnvClock
class CEnvClock : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEnvClock()
        : m_iszHourHandName()
        , m_iszMinuteHandName()
        , m_iszSecondHandName()
        , m_hHourHand()
        , m_hMinuteHand()
        , m_hSecondHand()
        , m_flCurrentHour(0.0f)
        , m_flCurrentMinute(0.0f)
    {}

    CUtlSymbolLarge m_iszHourHandName;   // +0x440
    CUtlSymbolLarge m_iszMinuteHandName; // +0x448
    CUtlSymbolLarge m_iszSecondHandName; // +0x450
    int32_t m_nTimeZone;                 // +0x458
    bool m_bUseLocalTime;                // +0x45c
    CEntityHandle m_hHourHand;           // +0x460
    CEntityHandle m_hMinuteHand;         // +0x464
    CEntityHandle m_hSecondHand;         // +0x468
    float m_flCurrentHour;               // +0x46c
    float m_flCurrentMinute;             // +0x470
};
static_assert(sizeof(CEnvClock) == 0x478, "CEnvClock");

// server.dll @ 0x835670 (232 B): CEnvSpark
class CEnvSpark : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEnvSpark() : m_OnSpark() {
        m_nMagnitude = 1;
        m_nTrailLength = 1;
        m_nType = 1;
    }

    float m_flDelay;            // +0x440
    int32_t m_nMagnitude;       // +0x444
    int32_t m_nTrailLength;     // +0x448
    int32_t m_nType;            // +0x44c
    CEntityIOOutput m_OnSpark;  // +0x450
};
static_assert(sizeof(CEnvSpark) == 0x478, "CEnvSpark");

// server.dll @ 0x876ff0 (209 B): CLogicAchievement
class CLogicAchievement : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CLogicAchievement() : m_OnFired() {
        m_iszAchievementEventID.m_pString = nullptr;
    }

    bool m_bDisabled;                         // +0x440
    CUtlSymbolLargeRaw m_iszAchievementEventID; // +0x448
    CEntityIOOutput m_OnFired;                // +0x450
};
static_assert(sizeof(CLogicAchievement) == 0x478, "CLogicAchievement");

// server.dll @ 0x889800 (220 B): CLogicLineToEntity
class CLogicLineToEntity : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEntityOutputTemplate<Vector> m_Line; // +0x440
    CUtlSymbolLarge m_SourceName;        // +0x468
    CEntityHandle m_StartEntity;         // +0x470
    CEntityHandle m_EndEntity;           // +0x474
};
static_assert(sizeof(CLogicLineToEntity) == 0x478, "CLogicLineToEntity");

// server.dll @ 0x8d8520 (215 B): CPhysConvert
class CPhysConvert : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CPhysConvert() : m_OnConvert(), m_swapModel(), m_flMassOverride(0.0f) {}

    CEntityIOOutput m_OnConvert; // +0x440
    CUtlSymbolLarge m_swapModel; // +0x468
    float m_flMassOverride;      // +0x470
};
static_assert(sizeof(CPhysConvert) == 0x478, "CPhysConvert");

// server.dll @ 0x889da0 (209 B): CEnvGlobal
class CEnvGlobal : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEntityOutputTemplate<int> m_outCounter; // +0x440
    CUtlSymbolLarge m_globalstate;             // +0x468
    int32_t m_triggermode;                     // +0x470
    int32_t m_initialstate;                    // +0x474
    int32_t m_counter;                         // +0x478
};
static_assert(sizeof(CEnvGlobal) == 0x480, "CEnvGlobal");

// server.dll @ 0x8232c0 (210 B): CEnvInstructorVRHint
class CEnvInstructorVRHint : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlSymbolLarge m_iszName;             // +0x440
    CUtlSymbolLarge m_iszHintTargetEntity; // +0x448
    int32_t m_iTimeout;                    // +0x450
    CUtlSymbolLarge m_iszCaption;          // +0x458
    CUtlSymbolLarge m_iszStartSound;       // +0x460
    int32_t m_iLayoutFileType;             // +0x468
    int32_t m_iAttachType;                 // +0x46c
    CUtlSymbolLarge m_iszCustomLayoutFile; // +0x470
    float m_flHeightOffset;                // +0x478
};
static_assert(sizeof(CEnvInstructorVRHint) == 0x480, "CEnvInstructorVRHint");

// server.dll @ 0x3cdfc0 (235 B): CInfoWorldLayer
class CInfoWorldLayer : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CInfoWorldLayer()
        : m_pOutputOnEntitiesSpawned()
        , m_worldName()
        , m_layerName()
        , m_bWorldLayerVisible(false)
        , m_bEntitiesSpawned(false)
        , m_bCreateAsChildSpawnGroup(false)
        , m_hLayerSpawnGroup(0)
    {}

    CEntityIOOutput m_pOutputOnEntitiesSpawned; // +0x440
    CUtlSymbolLarge m_worldName;                // +0x468
    CUtlSymbolLarge m_layerName;                // +0x470
    bool m_bWorldLayerVisible;                  // +0x478
    bool m_bEntitiesSpawned;                    // +0x479
    bool m_bCreateAsChildSpawnGroup;            // +0x47a
    uint32_t m_hLayerSpawnGroup;                // +0x47c
};
static_assert(sizeof(CInfoWorldLayer) == 0x480, "CInfoWorldLayer");

// server.dll @ 0x43a240 (216 B): CMessage
class CMessage : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlSymbolLarge m_iszMessage;   // +0x440
    float m_MessageVolume;          // +0x448
    int32_t m_MessageAttenuation;   // +0x44c
    float m_Radius;                 // +0x450
    CUtlSymbolLarge m_sNoise;       // +0x458
    CEntityIOOutput m_OnShowMessage;// +0x460
};
static_assert(sizeof(CMessage) == 0x488, "CMessage");

// server.dll @ 0x914920 (212 B): CPointVelocitySensor
class CPointVelocitySensor : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEntityHandle m_hTargetEntity;          // +0x440
    Vector m_vecAxis;                       // +0x444
    bool m_bEnabled;                        // +0x450
    float m_fPrevVelocity;                  // +0x454
    float m_flAvgInterval;                  // +0x458
    CEntityOutputTemplate<float> m_Velocity;// +0x460
};
static_assert(sizeof(CPointVelocitySensor) == 0x488, "CPointVelocitySensor");

// server.dll @ 0x94d2b0 (226 B): CSoundOpvarSetEntity
class CSoundOpvarSetEntity : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CSoundOpvarSetEntity()
        : m_nGUID(0)
        , m_nGUIDForce(-1)
        , m_iszStackName()
        , m_iszOperatorName()
        , m_iszOpvarName()
        , m_iszOpvarString()
        , m_iszSourceEntity()
    {}

    uint32_t m_nGUID;                   // +0x440
    int32_t m_nGUIDForce;               // +0x444
    CUtlSymbolLarge m_iszStackName;     // +0x448
    CUtlSymbolLarge m_iszOperatorName;  // +0x450
    CUtlSymbolLarge m_iszOpvarName;     // +0x458
    int32_t m_nOpvarType;               // +0x460
    int32_t m_nOpvarIndex;              // +0x464
    float m_flOpvarValue;               // +0x468
    float m_flOpvarPad;
    CUtlSymbolLarge m_iszOpvarString;   // +0x470
    bool m_bSetOnSpawn;                 // +0x478
    CUtlSymbolLarge m_iszSourceEntity;  // +0x480
};
static_assert(sizeof(CSoundOpvarSetEntity) == 0x488, "CSoundOpvarSetEntity");

// server.dll @ 0x442490 (209 B): CPhysExplosion
class CPhysExplosion : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    bool m_bExplodeOnSpawn;             // +0x440
    float m_damage;                     // +0x444
    float m_radius;                     // +0x448
    CUtlSymbolLarge m_targetEntityName; // +0x450
    float m_flInnerRadius;              // +0x458
    float m_flPushScale;                // +0x45c
    bool m_bConvertToDebrisWhenPossible;// +0x460
    CEntityIOOutput m_OnPushedPlayer;   // +0x468
};
static_assert(sizeof(CPhysExplosion) == 0x490, "CPhysExplosion");

// server.dll @ 0x8ffdb0 (222 B): CPointPlayerMoveConstraint
class CPointPlayerMoveConstraint : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    float m_flRadius;                             // +0x440
    float m_flConstraintWidth;                    // +0x444
    float m_flSpeedFactor;                        // +0x448
    float m_flRadiusSquared;                      // +0x44c
    CUtlVectorRaw<CHandleRaw> m_hConstrainedPlayers; // +0x450
    CEntityIOOutput m_OnConstraintBroken;         // +0x468
};
static_assert(sizeof(CPointPlayerMoveConstraint) == 0x490, "CPointPlayerMoveConstraint");

// =========================================================================
// CBaseFilter Hierarchy (0x498..0x4b8, 12 subclasses!)
// =========================================================================

// server.dll @ 0x43b430 (222 B): CBaseFilter
class CBaseFilterBase : public CBaseEntity {
public:
    bool m_bNegated;         // +0x440
    CEntityIOOutput m_OnPass;// +0x448
    CEntityIOOutput m_OnFail;// +0x470
};
static_assert(sizeof(CBaseFilterBase) == 0x498, "CBaseFilterBase");

class CBaseFilter : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    bool m_bNegated;
    CEntityIOOutput m_OnPass;
    CEntityIOOutput m_OnFail;
};
static_assert(sizeof(CBaseFilter) == 0x498, "CBaseFilter");

// server.dll @ 0x43b7b0 (222 B): CFilterLOS
class CFilterLOS : public CBaseFilterBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
};
static_assert(sizeof(CFilterLOS) == 0x498, "CFilterLOS");

// server.dll @ 0x43b890 (229 B x4: CFilterClass, CFilterContext, CFilterModel, CFilterName)
class CFilterClass : public CBaseFilterBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlSymbolLarge m_iFilterClass; // +0x498
};
static_assert(sizeof(CFilterClass) == 0x4a0, "CFilterClass");

// server.dll @ 0x83a5f0 (222 B x3: CFilterMassGreater, FilterDamageType, FilterTeam)
class CFilterMassGreater : public CBaseFilterBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
    float m_fFilterMass; // +0x498
};
static_assert(sizeof(CFilterMassGreater) == 0x4a0, "CFilterMassGreater");

// server.dll @ 0x43b6c0 (228 B): CFilterProximity
class CFilterProximity : public CBaseFilterBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CFilterProximity() : m_flRadius(0.0f) {}
    float m_flRadius; // +0x498
};
static_assert(sizeof(CFilterProximity) == 0x4a0, "CFilterProximity");

// server.dll @ 0x83a7b0 (222 B): FilterHealth
class FilterHealth : public CBaseFilterBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
    bool m_bAdrenalineActive; // +0x498
    int32_t m_iHealthMin;     // +0x49c
    int32_t m_iHealthMax;     // +0x4a0
};
static_assert(sizeof(FilterHealth) == 0x4a8, "FilterHealth");

// server.dll @ 0x83a950 (236 B): CFilterEnemy
class CFilterEnemy : public CBaseFilterBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlSymbolLarge m_iszEnemyName;   // +0x498
    float m_flRadius;                 // +0x4a0
    float m_flOuterRadius;            // +0x4a4
    int32_t m_nMaxSquadmatesPerEnemy; // +0x4a8
    CUtlSymbolLarge m_iszPlayerName;  // +0x4b0
};
static_assert(sizeof(CFilterEnemy) == 0x4b8, "CFilterEnemy");

// =========================================================================
// CPhysConstraint Hierarchy (0x498..0x4c8, 5 subclasses!)
// =========================================================================

class CPhysConstraint : public CBaseEntity {
public:
    CPhysConstraint() : m_breakSound(), m_OnBreak() {
        m_nameAttach1.m_pString = nullptr;
        m_nameAttach2.m_pString = nullptr;
        m_forceLimit = 0.0f;
        m_torqueLimit = 0.0f;
        m_teleportTick = -1;
        m_minTeleportDistance = 0.0f;
    }

    uint64_t m_pConstraint;
    CUtlSymbolLargeRaw m_nameAttach1; // +0x448
    CUtlSymbolLargeRaw m_nameAttach2; // +0x450
    CUtlSymbolLarge m_breakSound;     // +0x458
    float m_forceLimit;               // +0x460
    float m_torqueLimit;              // +0x464
    int32_t m_teleportTick;           // +0x468
    float m_minTeleportDistance;      // +0x46c
    CEntityIOOutput m_OnBreak;        // +0x470
};
static_assert(offsetof(CPhysConstraint, m_OnBreak) == 0x470, "CPhysConstraint::m_OnBreak");
static_assert(sizeof(CPhysConstraint) == 0x498, "CPhysConstraint");

// server.dll @ 0x8b0070 (246 B): CPhysBallSocket
class CPhysBallSocket : public CPhysConstraint {
public:
    void* GetSchemaBinding() override { return nullptr; }
    float m_flFriction; // +0x498
};
static_assert(sizeof(CPhysBallSocket) == 0x4a0, "CPhysBallSocket");

// server.dll @ 0x8b0420 (269 B): CPhysFixed
class CPhysFixed : public CPhysConstraint {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CPhysFixed()
        : m_flLinearFrequency(0.0f)
        , m_flLinearDampingRatio(0.0f)
        , m_flAngularFrequency(0.0f)
        , m_flAngularDampingRatio(0.0f)
        , m_bEnableLinearConstraint(true)
        , m_bEnableAngularConstraint(true)
    {}

    float m_flLinearFrequency;       // +0x498
    float m_flLinearDampingRatio;    // +0x49c
    float m_flAngularFrequency;      // +0x4a0
    float m_flAngularDampingRatio;   // +0x4a4
    bool m_bEnableLinearConstraint;  // +0x4a8
    bool m_bEnableAngularConstraint; // +0x4a9
};
static_assert(sizeof(CPhysFixed) == 0x4b0, "CPhysFixed");

// server.dll @ 0x8b07b0 (246 B): CRagdollConstraint
class CRagdollConstraint : public CPhysConstraint {
public:
    void* GetSchemaBinding() override { return nullptr; }
    float m_xmin;          // +0x498
    float m_xmax;          // +0x49c
    float m_ymin;          // +0x4a0
    float m_ymax;          // +0x4a4
    float m_zmin;          // +0x4a8
    float m_zmax;          // +0x4ac
    float m_xfriction;     // +0x4b0
    float m_yfriction;     // +0x4b4
    float m_zfriction;     // +0x4b8
};
static_assert(sizeof(CRagdollConstraint) == 0x4c0, "CRagdollConstraint");

// server.dll @ 0x8b0530 (246 B x2: CPhysPulley, CPhysLength)
class CPhysPulley : public CPhysConstraint {
public:
    void* GetSchemaBinding() override { return nullptr; }
    Vector m_position2;  // +0x498
    Vector m_offset[2];  // +0x4a4
    float m_addLength;   // +0x4bc
    float m_gearRatio;   // +0x4c0
};
static_assert(sizeof(CPhysPulley) == 0x4c8, "CPhysPulley");

// =========================================================================
// CEnvSoundscape Hierarchy (0x4c8..0x4d0, 5 subclasses!)
// =========================================================================

class CEnvSoundscape : public CBaseEntity {
public:
    CEnvSoundscape()
        : m_OnPlay()
        , m_positionNames()
        , m_hProxySoundscape()
    {
        m_soundscapeName.m_pString = nullptr;
        m_soundscapeIndex = -1;
        m_soundscapeEntityListId = -1;
        m_bDisabled = false;
    }

    CEntityIOOutput m_OnPlay;               // +0x440
    float m_flRadius;                       // +0x468
    CUtlSymbolLargeRaw m_soundscapeName;    // +0x470
    int32_t m_soundscapeIndex;              // +0x478
    int32_t m_soundscapeEntityListId;       // +0x47c
    CUtlSymbolLarge m_positionNames[8];     // +0x480
    CEntityHandle m_hProxySoundscape;       // +0x4c0
    bool m_bDisabled;                       // +0x4c4
};
static_assert(offsetof(CEnvSoundscape, m_hProxySoundscape) == 0x4c0, "m_hProxySoundscape");
static_assert(sizeof(CEnvSoundscape) == 0x4c8, "CEnvSoundscape");

// server.dll @ 0x447690 (296 B x3: CEnvSoundscapeTriggerable, Alias_snd_soundscape, TriggerableAlias)
class CEnvSoundscapeTriggerable : public CEnvSoundscape {
public:
    void* GetSchemaBinding() override { return nullptr; }
};
static_assert(sizeof(CEnvSoundscapeTriggerable) == 0x4c8, "CEnvSoundscapeTriggerable");

// server.dll @ 0x447560 (303 B): CEnvSoundscapeProxy & 0x960200 (303 B): Alias
class CEnvSoundscapeProxyBase : public CEnvSoundscape {
public:
    CUtlSymbolLarge m_MainSoundscapeName; // +0x4c8
};
class CEnvSoundscapeProxy : public CEnvSoundscape {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlSymbolLarge m_MainSoundscapeName;
};
class CEnvSoundscapeProxyAlias : public CEnvSoundscapeProxyBase {
public:
    void* GetSchemaBinding() override { return nullptr; }
};
static_assert(sizeof(CEnvSoundscapeProxy) == 0x4d0, "CEnvSoundscapeProxy");

// =========================================================================
// Larger Logic / Math / Environment Subclasses (0x498..0x540)
// =========================================================================

// server.dll @ 0x43fcb0 (222 B): CLogicRelay
class CLogicRelay : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEntityIOOutput m_OnTrigger; // +0x440
    CEntityIOOutput m_OnSpawn;   // +0x468
    bool m_bDisabled;            // +0x490
    bool m_bWaitForRefire;       // +0x491
    bool m_bTriggerOnce;         // +0x492
    bool m_bFastRetrigger;       // +0x493
};
static_assert(sizeof(CLogicRelay) == 0x498, "CLogicRelay");

// server.dll @ 0x4395c0 (222 B): CEnvPlayerSurfaceTrigger
class CEnvPlayerSurfaceTrigger : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    int32_t m_iTargetGameMaterial;                // +0x440
    int32_t m_iCurrentGameMaterial;               // +0x444
    bool m_bDisabled;                             // +0x448
    CEntityIOOutput m_OnSurfaceChangedToTarget;   // +0x450
    CEntityIOOutput m_OnSurfaceChangedFromTarget; // +0x478
};
static_assert(sizeof(CEnvPlayerSurfaceTrigger) == 0x4a0, "CEnvPlayerSurfaceTrigger");

// server.dll @ 0x43fa80 (242 B): CLogicBranch
class CLogicBranch : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    bool m_bInValue;                        // +0x440
    CUtlVectorRaw<CHandleRaw> m_Listeners;  // +0x448
    CEntityIOOutput m_OnTrue;               // +0x460
    CEntityIOOutput m_OnFalse;              // +0x488
};
static_assert(sizeof(CLogicBranch) == 0x4b0, "CLogicBranch");

// server.dll @ 0x8231c0 (253 B): CEnvInstructorHint
class CEnvInstructorHint : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEnvInstructorHint()
        : m_iszName()
        , m_iszReplace_Key()
        , m_iszHintTargetEntity()
        , m_iszIcon_Onscreen()
        , m_iszIcon_Offscreen()
        , m_iszCaption()
        , m_iszActivatorCaption()
        , m_Color{ 0, 0, 0, 0 }
        , m_iszBinding()
    {
        m_iPulseOption = 2;
        m_iDisplayLimit = 0;
    }

    CUtlSymbolLarge m_iszName;             // +0x440
    CUtlSymbolLarge m_iszReplace_Key;      // +0x448
    CUtlSymbolLarge m_iszHintTargetEntity; // +0x450
    int32_t m_iTimeout;                    // +0x458
    int32_t m_iDisplayLimit;               // +0x45c
    CUtlSymbolLarge m_iszIcon_Onscreen;    // +0x460
    CUtlSymbolLarge m_iszIcon_Offscreen;   // +0x468
    CUtlSymbolLarge m_iszCaption;          // +0x470
    CUtlSymbolLarge m_iszActivatorCaption; // +0x478
    uint8_t m_Color[4];                    // +0x480
    float m_fIconOffset;                   // +0x484
    float m_fRange;                        // +0x488
    uint8_t m_iPulseOptionByte;            // +0x48c
    uint8_t m_iAlphaOption;                // +0x48d
    uint8_t m_iShakeOption;                // +0x48e
    bool m_bStatic;                        // +0x48f
    bool m_bNoOffscreen;                   // +0x490
    bool m_bForceCaption;                  // +0x491
    uint16_t m_nHintPad;
    int32_t m_iPulseOption;                // +0x494
    bool m_bSuppressRest;                  // +0x498
    CUtlSymbolLarge m_iszBinding;          // +0x4a0
    bool m_bAllowNoDrawTarget;             // +0x4a8
    bool m_bAutoStart;                     // +0x4a9
    bool m_bLocalPlayerOnly;               // +0x4aa
};
static_assert(sizeof(CEnvInstructorHint) == 0x4b0, "CEnvInstructorHint");

// server.dll @ 0x810e40 (242 B): CCommentaryAuto
class CCommentaryAuto : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEntityIOOutput m_OnCommentaryNewGame;          // +0x440
    CEntityIOOutput m_OnCommentaryMidGame;          // +0x468
    CEntityIOOutput m_OnCommentaryMultiplayerSpawn; // +0x490
};
static_assert(sizeof(CCommentaryAuto) == 0x4b8, "CCommentaryAuto");

// server.dll @ 0x828bc0 (258 B): CEnvScreenOverlay
class CEnvScreenOverlay : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEnvScreenOverlay()
        : m_iszOverlayNames()
        , m_flStartTime(0.0f)
        , m_iDesiredOverlay(0)
        , m_bIsActive(false)
    {}

    CUtlSymbolLarge m_iszOverlayNames[10]; // +0x440
    float m_flOverlayTimes[10];            // +0x490
    float m_flStartTime;                   // +0x4b8
    int32_t m_iDesiredOverlay;             // +0x4bc
    bool m_bIsActive;                      // +0x4c0
};
static_assert(sizeof(CEnvScreenOverlay) == 0x4c8, "CEnvScreenOverlay");

// server.dll @ 0x449e20 (247 B): CTriggerCamera
class CTriggerCamera : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CTriggerCamera()
        : m_hPlayer()
        , m_hTarget()
        , m_sPath()
        , m_iszAttachmentName()
        , m_OnEndFollow()
    {
        m_flFOV = 90.0f;
        m_flFOVRate = 1.0f;
    }

    CEntityHandle m_hPlayer;              // +0x440
    CEntityHandle m_hTarget;              // +0x444
    void* m_pPath;                        // +0x448
    CUtlSymbolLarge m_sPath;              // +0x450
    float m_flWait;                       // +0x458
    float m_flReturnTime;                 // +0x45c
    float m_flStopTime;                   // +0x460
    float m_moveDistance;                 // +0x464
    float m_targetSpeed;                  // +0x468
    float m_initialSpeed;                 // +0x46c
    float m_acceleration;                 // +0x470
    float m_deceleration;                 // +0x474
    int32_t m_state;                      // +0x478
    int32_t m_nActive;                    // +0x47c
    float m_flStartTime;                  // +0x480
    float m_flDuration;                   // +0x484
    float m_flFOV;                        // +0x488
    float m_flFOVRate;                    // +0x48c
    CUtlSymbolLarge m_iszAttachmentName;  // +0x490
    bool m_bSnapToGoal;                   // +0x498
    float m_flLerpTime;                   // +0x49c
    int32_t m_nCameraMode;                // +0x4a0
    CEntityIOOutput m_OnEndFollow;        // +0x4a8
};
static_assert(offsetof(CTriggerCamera, m_OnEndFollow) == 0x4a8, "m_OnEndFollow");
static_assert(sizeof(CTriggerCamera) == 0x4d0, "CTriggerCamera");

// server.dll @ 0x889600 (242 B): CTimerEntity
class CTimerEntity : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEntityIOOutput m_OnTimer;     // +0x440
    CEntityIOOutput m_OnTimerHigh; // +0x468
    CEntityIOOutput m_OnTimerLow;  // +0x490
    int32_t m_iDisabled;           // +0x4b8
    float m_flInitialDelay;        // +0x4bc
    float m_flRefireTime;          // +0x4c0
    bool m_bUpDownState;           // +0x4c4
    int32_t m_iUseRandomTime;      // +0x4c8
    bool m_bPauseAfterFiring;      // +0x4cc
    float m_flLowerRandomBound;    // +0x4d0
    float m_flUpperRandomBound;    // +0x4d4
};
static_assert(sizeof(CTimerEntity) == 0x4d8, "CTimerEntity");

// server.dll @ 0x81f640 (240 B): CEnvEntityMaker
class CEnvEntityMaker : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    Vector m_vecEntityMins;           // +0x440
    Vector m_vecEntityMaxs;           // +0x44c
    CEntityHandle m_hCurrentInstance; // +0x458
    CEntityHandle m_hCurrentBlocker;  // +0x45c
    Vector m_vecBlockerOrigin;        // +0x460
    QAngle m_angPostSpawnDirection;   // +0x46c
    float m_flPostSpawnDirectionVariance; // +0x478
    float m_flPostSpawnSpeed;         // +0x47c
    bool m_bPostSpawnUseAngles;       // +0x480
    CUtlSymbolLarge m_iszTemplate;    // +0x488
    CEntityIOOutput m_pOutputOnSpawned; // +0x490
    CEntityIOOutput m_pOutputOnFailedSpawn; // +0x4b8
};
static_assert(sizeof(CEnvEntityMaker) == 0x4e0, "CEnvEntityMaker");

// server.dll @ 0x88a810 (262 B): CLogicCompare
class CLogicCompare : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    float m_flInValue;                            // +0x440
    float m_flCompareValue;                       // +0x444
    CEntityOutputTemplate<float> m_OnLessThan;    // +0x448
    CEntityOutputTemplate<float> m_OnEqualTo;     // +0x470
    CEntityOutputTemplate<float> m_OnNotEqualTo;  // +0x498
    CEntityOutputTemplate<float> m_OnGreaterThan; // +0x4c0
};
static_assert(sizeof(CLogicCompare) == 0x4e8, "CLogicCompare");

// server.dll @ 0x87d240 (283 B): CLogicPlayerProxy
class CLogicPlayerProxy : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEntityIOOutput m_PlayerHasAmmo;                    // +0x440
    CEntityIOOutput m_PlayerHasNoAmmo;                  // +0x468
    CEntityIOOutput m_PlayerDied;                       // +0x490
    CEntityOutputTemplate<float> m_RequestedPlayerHealth; // +0x4b8
    CEntityHandle m_hPlayer;                            // +0x4e0
};
static_assert(sizeof(CLogicPlayerProxy) == 0x4e8, "CLogicPlayerProxy");

// server.dll @ 0x889960 (293 B): CMathRemap
class CMathRemap : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    float m_flInMin;                         // +0x440
    float m_flInMax;                         // +0x444
    float m_flOut1;                          // +0x448
    float m_flOut2;                          // +0x44c
    float m_flOldInValue;                    // +0x450
    bool m_bEnabled;                         // +0x454
    CEntityOutputTemplate<float> m_OutValue; // +0x458
    CEntityIOOutput m_OnRoseAboveMin;        // +0x480
    CEntityIOOutput m_OnRoseAboveMax;        // +0x4a8
    CEntityIOOutput m_OnFellBelowMin;        // +0x4d0
    CEntityIOOutput m_OnFellBelowMax;        // +0x4f8
};
static_assert(sizeof(CMathRemap) == 0x520, "CMathRemap");

// server.dll @ 0x88a110 (313 B): CMathCounter
class CMathCounter : public CBaseEntity {
public:
    void* GetSchemaBinding() override { return nullptr; }
    float m_flMin;                                // +0x440
    float m_flMax;                                // +0x444
    bool m_bHitMin;                               // +0x448
    bool m_bHitMax;                               // +0x449
    bool m_bDisabled;                             // +0x44a
    CEntityOutputTemplate<float> m_OutValue;      // +0x450
    CEntityOutputTemplate<float> m_OnGetValue;    // +0x478
    CEntityIOOutput m_OnHitMin;                   // +0x4a0
    CEntityIOOutput m_OnHitMax;                   // +0x4c8
    CEntityIOOutput m_OnChangedFromMin;           // +0x4f0
    CEntityIOOutput m_OnChangedFromMax;           // +0x518
};
static_assert(sizeof(CMathCounter) == 0x540, "CMathCounter");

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

template void* SchemaStaticHelper<CLogicGameEvent>(int, void*);
template void* SchemaStaticHelper<CInfoOverlayAccessor>(int, void*);
template void* SchemaStaticHelper<CSkyboxReference>(int, void*);
template void* SchemaStaticHelper<CEnvDetailController>(int, void*);
template void* SchemaStaticHelper<CDecal>(int, void*);
template void* SchemaStaticHelper<CInfoGameEventProxy>(int, void*);
template void* SchemaStaticHelper<CPointGamestatsCounter>(int, void*);
template void* SchemaStaticHelper<CPointHMDAnchor>(int, void*);
template void* SchemaStaticHelper<CPointHMDAnchorOverride>(int, void*);
template void* SchemaStaticHelper<CFuncTimescale>(int, void*);
template void* SchemaStaticHelper<CInstructorEventEntity>(int, void*);
template void* SchemaStaticHelper<CLight>(int, void*);
template void* SchemaStaticHelper<CLightSpot>(int, void*);
template void* SchemaStaticHelper<CLogicCollisionPair>(int, void*);
template void* SchemaStaticHelper<CLogicDistanceAutosave>(int, void*);
template void* SchemaStaticHelper<CAI_ChangeHintGroup>(int, void*);
template void* SchemaStaticHelper<CParticleLight>(int, void*);
template void* SchemaStaticHelper<CPhysicsEntitySolver>(int, void*);
template void* SchemaStaticHelper<CPointPush>(int, void*);
template void* SchemaStaticHelper<CCredits>(int, void*);
template void* SchemaStaticHelper<CEnvCubemapFog>(int, void*);
template void* SchemaStaticHelper<CEnvDOFController>(int, void*);
template void* SchemaStaticHelper<CInfoDynamicShadowHintBox>(int, void*);
template void* SchemaStaticHelper<CLogicMeasureMovement>(int, void*);
template void* SchemaStaticHelper<CEnvClock>(int, void*);
template void* SchemaStaticHelper<CEnvSpark>(int, void*);
template void* SchemaStaticHelper<CLogicAchievement>(int, void*);
template void* SchemaStaticHelper<CLogicLineToEntity>(int, void*);
template void* SchemaStaticHelper<CPhysConvert>(int, void*);
template void* SchemaStaticHelper<CEnvGlobal>(int, void*);
template void* SchemaStaticHelper<CEnvInstructorVRHint>(int, void*);
template void* SchemaStaticHelper<CInfoWorldLayer>(int, void*);
template void* SchemaStaticHelper<CMessage>(int, void*);
template void* SchemaStaticHelper<CPointVelocitySensor>(int, void*);
template void* SchemaStaticHelper<CSoundOpvarSetEntity>(int, void*);
template void* SchemaStaticHelper<CPhysExplosion>(int, void*);
template void* SchemaStaticHelper<CPointPlayerMoveConstraint>(int, void*);
template void* SchemaStaticHelper<CBaseFilter>(int, void*);
template void* SchemaStaticHelper<CFilterLOS>(int, void*);
template void* SchemaStaticHelper<CFilterClass>(int, void*);
template void* SchemaStaticHelper<CFilterMassGreater>(int, void*);
template void* SchemaStaticHelper<CFilterProximity>(int, void*);
template void* SchemaStaticHelper<FilterHealth>(int, void*);
template void* SchemaStaticHelper<CFilterEnemy>(int, void*);
template void* SchemaStaticHelper<CPhysBallSocket>(int, void*);
template void* SchemaStaticHelper<CPhysFixed>(int, void*);
template void* SchemaStaticHelper<CRagdollConstraint>(int, void*);
template void* SchemaStaticHelper<CPhysPulley>(int, void*);
template void* SchemaStaticHelper<CEnvSoundscapeTriggerable>(int, void*);
template void* SchemaStaticHelper<CEnvSoundscapeProxy>(int, void*);
template void* SchemaStaticHelper<CEnvSoundscapeProxyAlias>(int, void*);
template void* SchemaStaticHelper<CLogicRelay>(int, void*);
template void* SchemaStaticHelper<CEnvPlayerSurfaceTrigger>(int, void*);
template void* SchemaStaticHelper<CLogicBranch>(int, void*);
template void* SchemaStaticHelper<CEnvInstructorHint>(int, void*);
template void* SchemaStaticHelper<CCommentaryAuto>(int, void*);
template void* SchemaStaticHelper<CEnvScreenOverlay>(int, void*);
template void* SchemaStaticHelper<CTriggerCamera>(int, void*);
template void* SchemaStaticHelper<CTimerEntity>(int, void*);
template void* SchemaStaticHelper<CEnvEntityMaker>(int, void*);
template void* SchemaStaticHelper<CLogicCompare>(int, void*);
template void* SchemaStaticHelper<CLogicPlayerProxy>(int, void*);
template void* SchemaStaticHelper<CMathRemap>(int, void*);
template void* SchemaStaticHelper<CMathCounter>(int, void*);
