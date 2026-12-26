// src: RTTI + schema (`work/schemas/server.dll.json`, `CDAC_Item_*` out-of-line default constructors
//            with 6..11 `CUtlVector` special-value members:
//            leaders server.dll @ 0x223990 [201 B x9, CDAC_Item_Desolator / 6 vecs],
//            0x222130 [221 B x8, CDAC_Item_Aegis / 7 vecs], 0x224cd0 [241 B, 8 vecs],
//            0x28cbe0 [261 B, CDAC_Item_Skadi / 9 vecs], 0x28a050 [301 B, CDAC_Item_ShivasGuard / 11 vecs])
// Compiled with: `./work/toolchain/compile.sh --profile valve --toolset 14.16 --out <obj> <src> -- /Ob2`

#include <stddef.h>
#include <stdint.h>
#include <new>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
};

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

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

struct CHandle {
    uint32_t m_Index;
};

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
    CHandle m_hDamageFilter;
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
    CHandle m_hEffectEntity;
    CHandle m_hOwnerEntity;
    uint32_t m_fEffects;
    CHandle m_hGroundEntity;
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
    CHandle m_pBlocker;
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
    CHandle m_hCastTarget;
    Vector m_vCastPosition;
    CDAC_Buff* m_pIntrinsicBuff;
    CUtlVectorStorage<void*> m_vecCastListeners;
};
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability");

class CDAC_Item : public CDAC_Ability {
public:
    CDAC_Item()
        : m_nItemState(0)
        , m_vecBaseSpecialA()
        , m_vecBaseSpecialB()
    {}

    int32_t m_nItemState;                  // +0x538
    int32_t m_nTeamNumber;                 // +0x53c
    CUtlVectorRaw<int32_t> m_vecBaseSpecialA; // +0x540
    CUtlVectorRaw<int32_t> m_vecBaseSpecialB; // +0x558
    uint64_t m_nItemMetadata;              // +0x570
};
static_assert(offsetof(CDAC_Item, m_nTeamNumber) == 0x53c, "CDAC_Item::m_nTeamNumber");
static_assert(sizeof(CDAC_Item) == 0x578, "CDAC_Item");

// Leader: server.dll @ 0x223990 (201 B x9: CDAC_Item_Desolator, CDAC_Item_Eul, CDAC_Item_MaelstromOld, etc.)
class CDAC_Item_Desolator : public CDAC_Item {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlVectorRaw<int32_t> m_vecSpecial0;
    CUtlVectorRaw<int32_t> m_vecSpecial1;
    CUtlVectorRaw<int32_t> m_vecSpecial2;
    CUtlVectorRaw<int32_t> m_vecSpecial3;
    CUtlVectorRaw<int32_t> m_vecSpecial4;
    CUtlVectorRaw<int32_t> m_vecSpecial5;
};
static_assert(sizeof(CDAC_Item_Desolator) == 0x608, "CDAC_Item_Desolator");

// Leader: server.dll @ 0x222130 (221 B x8: CDAC_Item_Aegis, CDAC_Item_CraniumBasher, CDAC_Item_Shivas_Guard_Old, etc.)
class CDAC_Item_Aegis : public CDAC_Item {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlVectorRaw<int32_t> m_vecSpecial0;
    CUtlVectorRaw<int32_t> m_vecSpecial1;
    CUtlVectorRaw<int32_t> m_vecSpecial2;
    CUtlVectorRaw<int32_t> m_vecSpecial3;
    CUtlVectorRaw<int32_t> m_vecSpecial4;
    CUtlVectorRaw<int32_t> m_vecSpecial5;
    CUtlVectorRaw<int32_t> m_vecSpecial6;
};
static_assert(sizeof(CDAC_Item_Aegis) == 0x620, "CDAC_Item_Aegis");

// Leader: server.dll @ 0x224cd0 (241 B: CDAC_Item_ArcaneBoots, 8 vecs)
class CDAC_Item_ArcaneBoots : public CDAC_Item {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlVectorRaw<int32_t> m_vecSpecial0;
    CUtlVectorRaw<int32_t> m_vecSpecial1;
    CUtlVectorRaw<int32_t> m_vecSpecial2;
    CUtlVectorRaw<int32_t> m_vecSpecial3;
    CUtlVectorRaw<int32_t> m_vecSpecial4;
    CUtlVectorRaw<int32_t> m_vecSpecial5;
    CUtlVectorRaw<int32_t> m_vecSpecial6;
    CUtlVectorRaw<int32_t> m_vecSpecial7;
};
static_assert(sizeof(CDAC_Item_ArcaneBoots) == 0x638, "CDAC_Item_ArcaneBoots");

// Leader: server.dll @ 0x28cbe0 (261 B: CDAC_Item_Skadi, 9 vecs)
class CDAC_Item_Skadi : public CDAC_Item {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlVectorRaw<int32_t> m_vecSpecial0;
    CUtlVectorRaw<int32_t> m_vecSpecial1;
    CUtlVectorRaw<int32_t> m_vecSpecial2;
    CUtlVectorRaw<int32_t> m_vecSpecial3;
    CUtlVectorRaw<int32_t> m_vecSpecial4;
    CUtlVectorRaw<int32_t> m_vecSpecial5;
    CUtlVectorRaw<int32_t> m_vecSpecial6;
    CUtlVectorRaw<int32_t> m_vecSpecial7;
    CUtlVectorRaw<int32_t> m_vecSpecial8;
};
static_assert(sizeof(CDAC_Item_Skadi) == 0x650, "CDAC_Item_Skadi");

// Leader: server.dll @ 0x28a050 (301 B: CDAC_Item_ShivasGuard, 11 vecs)
class CDAC_Item_ShivasGuard : public CDAC_Item {
public:
    void* GetSchemaBinding() override { return nullptr; }
    CUtlVectorRaw<int32_t> m_vecSpecial0;
    CUtlVectorRaw<int32_t> m_vecSpecial1;
    CUtlVectorRaw<int32_t> m_vecSpecial2;
    CUtlVectorRaw<int32_t> m_vecSpecial3;
    CUtlVectorRaw<int32_t> m_vecSpecial4;
    CUtlVectorRaw<int32_t> m_vecSpecial5;
    CUtlVectorRaw<int32_t> m_vecSpecial6;
    CUtlVectorRaw<int32_t> m_vecSpecial7;
    CUtlVectorRaw<int32_t> m_vecSpecial8;
    CUtlVectorRaw<int32_t> m_vecSpecial9;
    CUtlVectorRaw<int32_t> m_vecSpecial10;
};
static_assert(sizeof(CDAC_Item_ShivasGuard) == 0x680, "CDAC_Item_ShivasGuard");

template <typename T>
T* CreateDACItem() {
    return new T;
}

template CDAC_Item_Desolator* CreateDACItem<CDAC_Item_Desolator>();
template CDAC_Item_Aegis* CreateDACItem<CDAC_Item_Aegis>();
template CDAC_Item_ArcaneBoots* CreateDACItem<CDAC_Item_ArcaneBoots>();
template CDAC_Item_Skadi* CreateDACItem<CDAC_Item_Skadi>();
template CDAC_Item_ShivasGuard* CreateDACItem<CDAC_Item_ShivasGuard>();
