// src: RTTI .?AVCDAC_Ability_Spectre_SpectralDagger@@ (vtable server.dll:0xdeede0),
//      schema CDAC_Ability_Spectre_SpectralDagger (sizeof 0x6d0, m_vStart @ +0x640, m_vVelocity @ +0x64c,
//      m_flDistance @ +0x658, m_vecHitTargets @ +0x660, m_pTarget @ +0x6c8),
//      and special key names from CDAC_Ability_Spectre_SpectralDagger::OnSpawn (server.dll:0x30a060).

#include <new>
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

class CEntityIdentity;
class CBodyComponent;
class CScriptComponent;
class CGameSceneNode;
class CCollisionProperty;
class CAbilityData;
class CDAC_Buff;
class CDAC_NPC;

struct Vector {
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

class CDAC_Ability_Spectre_SpectralDagger : public CDAC_Ability {
public:
    CDAC_Ability_Spectre_SpectralDagger();
    void* GetSchemaBinding() override { return nullptr; }

    CUtlVector<int32_t> m_vecDamage;                         // +0x538 ("damage")
    CUtlVector<int32_t> m_vecMoveSlowPct;                    // +0x550 ("move_slow_pct")
    CUtlVector<int32_t> m_vecAttackSlow;                     // +0x568 ("attack_slow")
    CUtlVector<float> m_vecSlowDuration;                     // +0x580 ("slow_duration")
    CUtlVector<float> m_vecPathDuration;                     // +0x598 ("path_duration")
    CUtlVector<float> m_vecPathTickInterval;                 // +0x5b0 ("path_tick_interval")
    CUtlVector<int32_t> m_vecPathRadius;                     // +0x5c8 ("path_radius")
    CUtlVector<int32_t> m_vecPathSpeed;                      // +0x5e0 ("path_speed")
    CUtlVector<int32_t> m_vecBonusMovePct;                   // +0x5f8 ("bonus_move_pct")
    CUtlVector<int32_t> m_vecBonusAspd;                      // +0x610 ("bonus_aspd")
    CUtlVector<float> m_vecSpeedDuration;                    // +0x628 ("speed_duration")
    Vector m_vStart;                                         // +0x640 (schema)
    Vector m_vVelocity;                                      // +0x64c (schema)
    float m_flDistance;                                      // +0x658 (schema)
    CUtlVectorFixedGrowable<CDAC_NPC*, 10> m_vecHitTargets;  // +0x660 (schema)
    CDAC_NPC* m_pTarget;                                     // +0x6c8 (schema)
};
static_assert(offsetof(CDAC_Ability_Spectre_SpectralDagger, m_vStart) == 0x640, "m_vStart");
static_assert(offsetof(CDAC_Ability_Spectre_SpectralDagger, m_vecHitTargets) == 0x660, "m_vecHitTargets");
static_assert(offsetof(CDAC_Ability_Spectre_SpectralDagger, m_pTarget) == 0x6c8, "m_pTarget");
static_assert(sizeof(CDAC_Ability_Spectre_SpectralDagger) == 0x6d0, "CDAC_Ability_Spectre_SpectralDagger");

// server.dll:0x316910 (337 B)
CDAC_Ability_Spectre_SpectralDagger::CDAC_Ability_Spectre_SpectralDagger()
    : m_pTarget(nullptr)
{
}
