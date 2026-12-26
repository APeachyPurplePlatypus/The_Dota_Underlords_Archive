// src: RTTI + schema (`work/schemas/server.dll.json`, `SchemaStaticHelper<T>` for `CDAC_Ability`
//            and `CDAC_Item` subclasses:
//            leaders server.dll @ 0x2363e0 [325 B x9, CDAC_Item_ChainMail],
//            0x254590 [261 B x10, CDAC_Item_ManaSponge], 0x183b50 [295 B x4, CDAC_Ability_Lich_ChainFrost],
//            0x181080 [279 B, CDAC_Ability_Morphling_Waveform], 0x180e30 [319 B, CDAC_Ability_DragonKnight_BreatheFire],
//            0x3622d0 [194 B, CDAC_Ability_Anessix_Passive], 0x276cf0 [255 B, CDAC_MangoTree_MangoThrow], etc.)
// Reconstructed on authentic `CEntityInstance -> CBaseEntity -> CDAC_Ability -> CDAC_Item` hierarchy
// from `work/schemas/server.dll.json` with real C++ member types (zero filler arrays).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
// Unproven references: 1 in each bound function, the base constructor (CDAC_Ability 0xc9360), which has no record.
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
class CAbilityData;
class CDAC_Buff;

class Vector {
public:
    float x;
    float y;
    float z;
};
static_assert(sizeof(Vector) == 12, "Vector");

struct CHandleRaw {
    uint32_t m_Index;
};

struct CEntityHandle {
    uint32_t m_Index;
    CEntityHandle() : m_Index(0xFFFFFFFFu) {}
};
static_assert(sizeof(CEntityHandle) == 4, "CEntityHandle");

struct CUtlSymbolLarge {
    const char* m_pString;
};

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

    CUtlSymbolLarge m_iszPrivateVScripts;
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
    CUtlSymbolLarge m_iszResponseContext;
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
    CUtlSymbolLarge m_target;
    float m_flMoveDoneTime;
    CHandleRaw m_hDamageFilter;
    CUtlSymbolLarge m_iszDamageFilterName;
    float m_flAnimTime;
    float m_flSimulationTime;
    float m_flCreateTime;
    bool m_bClientSideRagdoll;
    uint8_t m_ubInterpolationFrame;
    uint8_t m_PreStasisMoveType;
    uint8_t m_iTeamNum;
    CUtlSymbolLarge m_iGlobalname;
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

class CDAC_Ability : public CBaseEntity {
public:
    CDAC_Ability();

    int32_t m_iAbilityIndex;
    bool m_bHidden;
    bool m_bActivated;
    bool m_bToggleState;
    bool m_bRefCountsModifiers;
    int32_t m_iModifierRefCount;
    bool m_bIsEnabled;
    uint8_t m_bEnabledFlags;
    uint16_t m_nAbilityStateFlags;
    float m_fCooldown;
    int32_t m_iCastRange;
    float m_flCooldownLength;
    int32_t m_iManaCost;
    float m_flOverrideCastPoint;
    bool m_bAutoCastState;
    uint8_t m_bAutoCastPending;
    uint16_t m_nCastFlags;
    float m_flCastStartTime;
    bool m_bInIndefiniteCooldown;
    bool m_bFrozenCooldown;
    uint16_t m_nCooldownFlags;
    int32_t m_nCastTimes;
    bool m_bIsStolen;
    uint8_t m_bStolenFlags;
    uint16_t m_nStolenSource;
    CAbilityData* m_pAbilityData;
    bool m_bInAbilityPhase;
    bool m_bChanneling;
    uint16_t m_nPhaseFlags;
    float m_flChannelStartTime;
    int32_t m_iLevel;
    int32_t m_nOverrideManaCost;
    CUtlVectorStorage<int32_t> m_vecBaseManaCost;
    CUtlVectorStorage<float> m_vecBaseCooldown;
    CUtlVectorStorage<int32_t> m_vecBaseCastRange;
    CUtlVectorStorage<float> m_vecBaseCastPoint;
    CUtlVectorStorage<void*> m_vecActiveModifiers;
    CHandleRaw m_hCastTarget;
    Vector m_vCastPosition;
    CDAC_Buff* m_pIntrinsicBuff;
    CUtlVectorStorage<void*> m_vecCastListeners;
};
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability");

// server.dll @ 0x0b68d0 (221 B): CDAC_Item
class CDAC_Item : public CDAC_Ability {
public:
    CDAC_Item()
        : m_nItemState(0)
        , m_vecItemSpecial0()
        , m_vecItemSpecial1()
    {}

    int32_t m_nItemState;                      // +0x538
    int32_t m_nTeamNumber;                     // +0x53c (schema)
    CUtlVectorRaw<int32_t> m_vecItemSpecial0;  // +0x540
    CUtlVectorRaw<int32_t> m_vecItemSpecial1;  // +0x558
    uint64_t m_nItemMetadata;                  // +0x570
};
static_assert(offsetof(CDAC_Item, m_nTeamNumber) == 0x53c, "CDAC_Item::m_nTeamNumber");
static_assert(sizeof(CDAC_Item) == 0x578, "CDAC_Item");

// Leaf class for CDAC_Item itself (with virtual override so its vtable is emitted after CDAC_Ability)
class CDAC_Item_Leaf : public CDAC_Ability {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CDAC_Item_Leaf()
        : m_nItemState(0)
        , m_vecItemSpecial0()
        , m_vecItemSpecial1()
    {}

    int32_t m_nItemState;
    int32_t m_nTeamNumber;
    CUtlVectorRaw<int32_t> m_vecItemSpecial0;
    CUtlVectorRaw<int32_t> m_vecItemSpecial1;
    uint64_t m_nItemMetadata;
};
static_assert(sizeof(CDAC_Item_Leaf) == 0x578, "CDAC_Item_Leaf");

// server.dll @ 0x3622d0 (194 B): CDAC_Ability_Anessix_Passive
class CDAC_Ability_Anessix_Passive : public CDAC_Ability {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CDAC_Ability_Anessix_Passive() : m_hCompanion(), m_nDeaths(0) {}

    CEntityHandle m_hCompanion; // +0x538 (schema)
    int32_t m_nDeaths;          // +0x53c (schema)
};
static_assert(sizeof(CDAC_Ability_Anessix_Passive) == 0x540, "CDAC_Ability_Anessix_Passive");

// server.dll @ 0x389bb0 (184 B): CDAC_Ability_Enno_AirBrawl
class CDAC_Ability_Enno_AirBrawl : public CDAC_Ability {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CDAC_Ability_Enno_AirBrawl() : nSearchFlags(0x00C00000u) {}

    uint32_t nSearchFlags; // +0x538 (schema)
    uint32_t m_nAirBrawlState;
};
static_assert(sizeof(CDAC_Ability_Enno_AirBrawl) == 0x540, "CDAC_Ability_Enno_AirBrawl");

// server.dll @ 0x17f1a0 (201 B): CDAC_Ability_TemplarAssassin_Meld
class CDAC_Ability_TemplarAssassin_Meld : public CDAC_Ability {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CDAC_Ability_TemplarAssassin_Meld() : m_vecBonusDamage(), m_bLeaped(false) {}

    CUtlVectorRaw<int32_t> m_vecBonusDamage; // +0x538
    bool m_bLeaped;                          // +0x550 (schema)
};
static_assert(offsetof(CDAC_Ability_TemplarAssassin_Meld, m_bLeaped) == 0x550, "m_bLeaped");
static_assert(sizeof(CDAC_Ability_TemplarAssassin_Meld) == 0x558, "CDAC_Ability_TemplarAssassin_Meld");

// server.dll @ 0x187970 (205 B): CDAC_ArcWarden_TempestDouble
class CDAC_ArcWarden_TempestDouble : public CDAC_Ability {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CDAC_ArcWarden_TempestDouble() : m_vecDuration(), m_hClone() {}

    CUtlVectorRaw<int32_t> m_vecDuration; // +0x538
    CEntityHandle m_hClone;               // +0x550 (schema)
};
static_assert(offsetof(CDAC_ArcWarden_TempestDouble, m_hClone) == 0x550, "m_hClone");
static_assert(sizeof(CDAC_ArcWarden_TempestDouble) == 0x558, "CDAC_ArcWarden_TempestDouble");

// server.dll @ 0x276cf0 (255 B): CDAC_MangoTree_MangoThrow
class CDAC_MangoTree_MangoThrow : public CDAC_Ability {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CDAC_MangoTree_MangoThrow()
        : m_vecSpecial0()
        , m_vecSpecial1()
        , m_vecSpecial2()
        , min_travel_time(0.5f)
        , max_travel_time(2.0f)
    {}

    CUtlVectorRaw<int32_t> m_vecSpecial0; // +0x538
    CUtlVectorRaw<int32_t> m_vecSpecial1; // +0x550
    CUtlVectorRaw<int32_t> m_vecSpecial2; // +0x568
    float min_travel_time;                // +0x580 (schema)
    float max_travel_time;                // +0x584 (schema)
};
static_assert(offsetof(CDAC_MangoTree_MangoThrow, min_travel_time) == 0x580, "min_travel_time");
static_assert(sizeof(CDAC_MangoTree_MangoThrow) == 0x588, "CDAC_MangoTree_MangoThrow");

// server.dll @ 0x257830 (253 B): CDAC_Item_TestSwarm
class CDAC_Item_TestSwarm : public CDAC_Item {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CDAC_Item_TestSwarm() : m_nUnitID(0), m_bHasStarted(false), m_vecSwarmCount() {}

    int32_t m_nUnitID;                    // +0x578 (schema)
    bool m_bHasStarted;                   // +0x57c (schema)
    CUtlVectorRaw<int32_t> m_vecSwarmCount; // +0x580
};
static_assert(offsetof(CDAC_Item_TestSwarm, m_nUnitID) == 0x578, "m_nUnitID");
static_assert(sizeof(CDAC_Item_TestSwarm) == 0x598, "CDAC_Item_TestSwarm");

// server.dll @ 0x1835d0 (261 B): CDAC_Ability_Luna_MoonGlaive
class CDAC_Ability_Luna_MoonGlaive : public CDAC_Ability {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CDAC_Ability_Luna_MoonGlaive()
        : m_vecBounces()
        , m_vecRange()
        , m_vecDamageReduction()
        , m_vecExtra()
    {
        m_iAttackIndex = 0;
    }

    int32_t m_iAttackIndex;                     // +0x538 (schema)
    int32_t m_nBounceState;
    CUtlVectorRaw<int32_t> m_vecBounces;        // +0x540
    CUtlVectorRaw<int32_t> m_vecRange;          // +0x558
    CUtlVectorRaw<int32_t> m_vecDamageReduction;// +0x570
    CUtlVectorRaw<int32_t> m_vecExtra;          // +0x588
};
static_assert(offsetof(CDAC_Ability_Luna_MoonGlaive, m_iAttackIndex) == 0x538, "m_iAttackIndex");
static_assert(sizeof(CDAC_Ability_Luna_MoonGlaive) == 0x5a0, "CDAC_Ability_Luna_MoonGlaive");

// server.dll @ 0x254590 (261 B x10: CDAC_Item_ManaSponge, CDAC_Item_BlightStone, CDAC_Item_TranquilBoots, etc.)
class CDAC_Item_ManaSponge : public CDAC_Item {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlVectorRaw<int32_t> m_vecSpecial0; // +0x578
    CUtlVectorRaw<int32_t> m_vecSpecial1; // +0x590
};
static_assert(sizeof(CDAC_Item_ManaSponge) == 0x5a8, "CDAC_Item_ManaSponge");

// server.dll @ 0x181080 (279 B): CDAC_Ability_Morphling_Waveform
class CDAC_Ability_Morphling_Waveform : public CDAC_Ability {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CDAC_Ability_Morphling_Waveform()
        : m_nProjectileID(-1)
        , m_hHitHero()
        , m_vecSpecial0()
        , m_vecSpecial1()
        , m_vecSpecial2()
        , m_vecSpecial3()
    {}

    int32_t m_nProjectileID;              // +0x538 (schema)
    Vector m_vProjectileLocation;         // +0x53c (schema)
    CEntityHandle m_hHitHero;             // +0x548 (schema)
    int32_t m_nWaveformFlags;
    CUtlVectorRaw<int32_t> m_vecSpecial0; // +0x550
    CUtlVectorRaw<int32_t> m_vecSpecial1; // +0x568
    CUtlVectorRaw<int32_t> m_vecSpecial2; // +0x580
    CUtlVectorRaw<int32_t> m_vecSpecial3; // +0x598
};
static_assert(offsetof(CDAC_Ability_Morphling_Waveform, m_hHitHero) == 0x548, "m_hHitHero");
static_assert(sizeof(CDAC_Ability_Morphling_Waveform) == 0x5b0, "CDAC_Ability_Morphling_Waveform");

// server.dll @ 0x255920 (267 B): CDAC_Item_Black_King_BarOLD
class CDAC_Item_Black_King_BarOLD : public CDAC_Item {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CDAC_Item_Black_King_BarOLD()
        : m_vecSpecial0()
        , m_vecSpecial1()
        , m_bManaTriggerHit(false)
    {}

    CUtlVectorRaw<int32_t> m_vecSpecial0; // +0x578
    CUtlVectorRaw<int32_t> m_vecSpecial1; // +0x590
    bool m_bManaTriggerHit;               // +0x5a8 (schema)
};
static_assert(offsetof(CDAC_Item_Black_King_BarOLD, m_bManaTriggerHit) == 0x5a8, "m_bManaTriggerHit");
static_assert(sizeof(CDAC_Item_Black_King_BarOLD) == 0x5b0, "CDAC_Item_Black_King_BarOLD");

// server.dll @ 0x189750 (289 B): CDAC_Ability_Wisp_Tether
class CDAC_Ability_Wisp_Tether : public CDAC_Ability {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CEntityHandle m_hTarget;              // +0x538 (schema)
    int32_t m_nTetherState;
    CUtlVectorRaw<int32_t> m_vecSpecial0; // +0x540
    CUtlVectorRaw<int32_t> m_vecSpecial1; // +0x558
    CUtlVectorRaw<int32_t> m_vecSpecial2; // +0x570
    CUtlVectorRaw<int32_t> m_vecSpecial3; // +0x588
    CUtlVectorRaw<int32_t> m_vecSpecial4; // +0x5a0
};
static_assert(offsetof(CDAC_Ability_Wisp_Tether, m_hTarget) == 0x538, "m_hTarget");
static_assert(sizeof(CDAC_Ability_Wisp_Tether) == 0x5b8, "CDAC_Ability_Wisp_Tether");

// server.dll @ 0x183b50 (295 B x4: CDAC_Ability_Lich_ChainFrost, CDAC_Ability_NaturesProphet_WrathOfNature, etc.)
class CDAC_Ability_Lich_ChainFrost : public CDAC_Ability {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CDAC_Ability_Lich_ChainFrost()
        : m_SoundEventGuid(0)
        , m_hBounceTarget()
        , m_vecSpecial0()
        , m_vecSpecial1()
        , m_vecSpecial2()
        , m_vecSpecial3()
        , m_vecSpecial4()
    {}

    uint32_t m_SoundEventGuid;            // +0x538 (schema)
    CEntityHandle m_hBounceTarget;        // +0x53c
    CUtlVectorRaw<int32_t> m_vecSpecial0; // +0x540
    CUtlVectorRaw<int32_t> m_vecSpecial1; // +0x558
    CUtlVectorRaw<int32_t> m_vecSpecial2; // +0x570
    CUtlVectorRaw<int32_t> m_vecSpecial3; // +0x588
    CUtlVectorRaw<int32_t> m_vecSpecial4; // +0x5a0
    int32_t m_iBounces;                   // +0x5b8 (schema)
    int32_t m_nProjectileIndex;
};
static_assert(offsetof(CDAC_Ability_Lich_ChainFrost, m_iBounces) == 0x5b8, "m_iBounces");
static_assert(sizeof(CDAC_Ability_Lich_ChainFrost) == 0x5c0, "CDAC_Ability_Lich_ChainFrost");

// server.dll @ 0x18beb0 (289 B): CDAC_Ability_Windrunner_Shackleshot
class CDAC_Ability_Windrunner_Shackleshot : public CDAC_Ability {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlVectorRaw<int32_t> m_vecSpecial0; // +0x538
    CUtlVectorRaw<int32_t> m_vecSpecial1; // +0x550
    CUtlVectorRaw<int32_t> m_vecSpecial2; // +0x568
    CUtlVectorRaw<int32_t> m_vecSpecial3; // +0x580
    CUtlVectorRaw<int32_t> m_vecSpecial4; // +0x598
    Vector m_vArrowStartPos;              // +0x5b0 (schema)
    CEntityHandle m_hTarget;              // +0x5bc (schema)
};
static_assert(offsetof(CDAC_Ability_Windrunner_Shackleshot, m_hTarget) == 0x5bc, "m_hTarget");
static_assert(sizeof(CDAC_Ability_Windrunner_Shackleshot) == 0x5c0, "CDAC_Ability_Windrunner_Shackleshot");

// server.dll @ 0x18a250 (299 B): CDAC_Ability_Storm_Spirit_Ball_Lightning
class CDAC_Ability_Storm_Spirit_Ball_Lightning : public CDAC_Ability {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CDAC_Ability_Storm_Spirit_Ball_Lightning()
        : m_nProjectileID(-1)
        , m_hHitHero()
        , m_vecSpecial0()
        , m_vecSpecial1()
        , m_vecSpecial2()
        , m_vecSpecial3()
        , m_vecSpecial4()
    {}

    int32_t m_nProjectileID;              // +0x538 (schema)
    Vector m_vProjectileLocation;         // +0x53c (schema)
    CEntityHandle m_hHitHero;             // +0x548 (schema)
    int32_t m_nBallFlags;
    uint64_t m_flTravelDistance;
    CUtlVectorRaw<int32_t> m_vecSpecial0; // +0x558
    CUtlVectorRaw<int32_t> m_vecSpecial1; // +0x570
    CUtlVectorRaw<int32_t> m_vecSpecial2; // +0x588
    CUtlVectorRaw<int32_t> m_vecSpecial3; // +0x5a0
    CUtlVectorRaw<int32_t> m_vecSpecial4; // +0x5b8
};
static_assert(sizeof(CDAC_Ability_Storm_Spirit_Ball_Lightning) == 0x5d0, "CDAC_Ability_Storm_Spirit_Ball_Lightning");

// server.dll @ 0x3170f0 (299 B): CDAC_Ability_Spectre_3star
class CDAC_Ability_Spectre_3star : public CDAC_Ability {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlVectorRaw<int32_t> m_vecSpecial0; // +0x538
    CUtlVectorRaw<int32_t> m_vecSpecial1; // +0x550
    CUtlVectorRaw<int32_t> m_vecSpecial2; // +0x568
    CUtlVectorRaw<int32_t> m_vecSpecial3; // +0x580
    CUtlVectorRaw<int32_t> m_vecSpecial4; // +0x598
    CUtlVectorRaw<int32_t> m_vecSpecial5; // +0x5b0
    Vector m_vStartPos;                   // +0x5c8 (schema)
    float m_flElapsed;
};
static_assert(offsetof(CDAC_Ability_Spectre_3star, m_vStartPos) == 0x5c8, "m_vStartPos");
static_assert(sizeof(CDAC_Ability_Spectre_3star) == 0x5d8, "CDAC_Ability_Spectre_3star");

// server.dll @ 0x180e30 (319 B): CDAC_Ability_DragonKnight_BreatheFire
class CDAC_Ability_DragonKnight_BreatheFire : public CDAC_Ability {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlVectorRaw<int32_t> m_vecSpecial0; // +0x538
    CUtlVectorRaw<int32_t> m_vecSpecial1; // +0x550
    CUtlVectorRaw<int32_t> m_vecSpecial2; // +0x568
    CUtlVectorRaw<int32_t> m_vecSpecial3; // +0x580
    CUtlVectorRaw<int32_t> m_vecSpecial4; // +0x598
    CUtlVectorRaw<int32_t> m_vecSpecial5; // +0x5b0
    CUtlVectorRaw<int32_t> m_vecSpecial6; // +0x5c8
    Vector m_vStartPos;                   // +0x5e0 (schema)
    float m_flElapsed;
};
static_assert(offsetof(CDAC_Ability_DragonKnight_BreatheFire, m_vStartPos) == 0x5e0, "m_vStartPos");
static_assert(sizeof(CDAC_Ability_DragonKnight_BreatheFire) == 0x5f0, "CDAC_Ability_DragonKnight_BreatheFire");

// server.dll @ 0x2363e0 (325 B x9: CDAC_Item_ChainMail, CDAC_Item_AssaultCuirass, CDAC_Item_Satanic, etc.)
class CDAC_Item_ChainMail : public CDAC_Item {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlVectorRaw<int32_t> m_vecSpecial0; // +0x578
    CUtlVectorRaw<int32_t> m_vecSpecial1; // +0x590
    CUtlVectorRaw<int32_t> m_vecSpecial2; // +0x5a8
    CUtlVectorRaw<int32_t> m_vecSpecial3; // +0x5c0
    CUtlVectorRaw<int32_t> m_vecSpecial4; // +0x5d8
};
static_assert(sizeof(CDAC_Item_ChainMail) == 0x5f0, "CDAC_Item_ChainMail");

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

template void* SchemaStaticHelper<CDAC_Item_Leaf>(int, void*);
template void* SchemaStaticHelper<CDAC_Ability_Anessix_Passive>(int, void*);
template void* SchemaStaticHelper<CDAC_Ability_Enno_AirBrawl>(int, void*);
template void* SchemaStaticHelper<CDAC_Ability_TemplarAssassin_Meld>(int, void*);
template void* SchemaStaticHelper<CDAC_ArcWarden_TempestDouble>(int, void*);
template void* SchemaStaticHelper<CDAC_MangoTree_MangoThrow>(int, void*);
template void* SchemaStaticHelper<CDAC_Item_TestSwarm>(int, void*);
template void* SchemaStaticHelper<CDAC_Ability_Luna_MoonGlaive>(int, void*);
template void* SchemaStaticHelper<CDAC_Item_ManaSponge>(int, void*);
template void* SchemaStaticHelper<CDAC_Ability_Morphling_Waveform>(int, void*);
template void* SchemaStaticHelper<CDAC_Item_Black_King_BarOLD>(int, void*);
template void* SchemaStaticHelper<CDAC_Ability_Wisp_Tether>(int, void*);
template void* SchemaStaticHelper<CDAC_Ability_Lich_ChainFrost>(int, void*);
template void* SchemaStaticHelper<CDAC_Ability_Windrunner_Shackleshot>(int, void*);
template void* SchemaStaticHelper<CDAC_Ability_Storm_Spirit_Ball_Lightning>(int, void*);
template void* SchemaStaticHelper<CDAC_Ability_Spectre_3star>(int, void*);
template void* SchemaStaticHelper<CDAC_Ability_DragonKnight_BreatheFire>(int, void*);
template void* SchemaStaticHelper<CDAC_Item_ChainMail>(int, void*);
