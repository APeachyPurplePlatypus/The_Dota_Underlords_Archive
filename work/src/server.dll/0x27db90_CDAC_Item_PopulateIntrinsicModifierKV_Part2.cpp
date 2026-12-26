// src: RTTI + schema (`work/schemas/server.dll.json`, 3 role-conditional `CDAC_Item_*::PopulateIntrinsicModifierKV`
//            level-scaled special-value serializers in server.dll:
//            `CDAC_Item_OrbOfVenom` @ 0x27db90 [512 B], `CDAC_Item_Aegis` @ 0x220fd0 [535 B],
//            `CDAC_Item_Eul` @ 0x25dc20 [561 B])
// Compiled with: `./work/toolchain/compile.sh --profile valve --toolset 14.29 --out <obj> <src>`

#include <stddef.h>
#include <stdint.h>

class CEntityIdentity;
class CBodyComponent;
class CScriptComponent;
class CCollisionProperty;
class CGameSceneNode;
class CAbilityData;
class CDAC_Buff;
class CBaseEntity;

class KeyValues {
public:
    void SetInt(const char* pszKey, int32_t nValue);
    void SetFloat(const char* pszKey, float flValue);
};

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

struct CUtlString {
    char* m_pString;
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

struct CEntityIOOutput {
    void* m_pVTable;
    void* m_pActionList;
    void* m_pOwner;
    uint64_t m_ValueData;
    uint64_t m_ValueType;
};
static_assert(sizeof(CEntityIOOutput) == 0x28, "CEntityIOOutput");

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
class CUtlVector {
public:
    int32_t m_Size;
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
};
static_assert(sizeof(CUtlVector<int32_t>) == 0x18, "CUtlVector");

class IHandleEntity {
public:
    virtual ~IHandleEntity() = 0;
};
static_assert(sizeof(IHandleEntity) == 0x08, "IHandleEntity");

class CEntityInstance : public IHandleEntity {
public:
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
    CUtlVector<void*> m_aThinkFunctions;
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
    CUtlVector<void*> m_ResponseContexts;
    CUtlSymbolLarge m_iszResponseContext;
    CUtlVector<void*> m_vecEntityListeners;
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
    CEntityIOOutput m_OnKilled;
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
    CUtlVector<void*> m_DamageModifiers;
    CUtlVector<void*> m_DamageModifierRefs;
    CEntityIOOutput m_OnUser1;
    CEntityIOOutput m_OnUser2;
    CEntityIOOutput m_OnUser3;
    CEntityIOOutput m_OnUser4;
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
static_assert(offsetof(CBaseEntity, m_pGameSceneNode) == 0x1a0, "CBaseEntity::m_pGameSceneNode");
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity");

#define DECL_VSLOTS_10(n) \
    virtual void VSlot_##n##_0() = 0; virtual void VSlot_##n##_1() = 0; \
    virtual void VSlot_##n##_2() = 0; virtual void VSlot_##n##_3() = 0; \
    virtual void VSlot_##n##_4() = 0; virtual void VSlot_##n##_5() = 0; \
    virtual void VSlot_##n##_6() = 0; virtual void VSlot_##n##_7() = 0; \
    virtual void VSlot_##n##_8() = 0; virtual void VSlot_##n##_9() = 0;

class CDAC_Ability : public CBaseEntity {
public:
    DECL_VSLOTS_10(00) DECL_VSLOTS_10(01) DECL_VSLOTS_10(02) DECL_VSLOTS_10(03) DECL_VSLOTS_10(04)
    DECL_VSLOTS_10(05) DECL_VSLOTS_10(06) DECL_VSLOTS_10(07) DECL_VSLOTS_10(08) DECL_VSLOTS_10(09)
    DECL_VSLOTS_10(10) DECL_VSLOTS_10(11) DECL_VSLOTS_10(12) DECL_VSLOTS_10(13) DECL_VSLOTS_10(14)
    DECL_VSLOTS_10(15) DECL_VSLOTS_10(16) DECL_VSLOTS_10(17) DECL_VSLOTS_10(18) DECL_VSLOTS_10(19)
    DECL_VSLOTS_10(20) DECL_VSLOTS_10(21) DECL_VSLOTS_10(22) DECL_VSLOTS_10(23) DECL_VSLOTS_10(24)
    DECL_VSLOTS_10(25) DECL_VSLOTS_10(26)
    virtual void VSlot_27_0() = 0;
    virtual void VSlot_27_1() = 0;
    virtual void VSlot_27_2() = 0;
    virtual void VSlot_27_3() = 0;
    virtual void VSlot_27_4() = 0;
    // Slot 276 (+0x8a0), 277 (+0x8a8), 278 (+0x8b0)
    virtual bool IsOffensiveItem() = 0;
    virtual bool IsDefensiveItem() = 0;
    virtual bool IsSupportItem() = 0;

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
    CUtlVector<int32_t> m_vecBaseManaCost;
    CUtlVector<float> m_vecBaseCooldown;
    CUtlVector<int32_t> m_vecBaseCastRange;
    CUtlVector<float> m_vecBaseCastPoint;
    CUtlVector<void*> m_vecActiveModifiers;
    CHandle m_hCastTarget;
    Vector m_vCastPosition;
    CDAC_Buff* m_pIntrinsicBuff;
    CUtlVector<void*> m_vecCastListeners;
};
#undef DECL_VSLOTS_10
static_assert(offsetof(CDAC_Ability, m_iLevel) == 0x488, "m_iLevel");
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability");

class CDAC_Item : public CDAC_Ability {
public:
    bool m_bItemEnabled;
    bool m_bEquipped;
    uint16_t m_nItemStateFlags;
    int32_t m_nTeamNumber;
    CUtlVector<float> m_vecItemCooldown;
    CUtlVector<int32_t> m_vecItemExtraData;
    CUtlString m_strItemName;
};
static_assert(offsetof(CDAC_Item, m_nTeamNumber) == 0x53c, "m_nTeamNumber");
static_assert(sizeof(CDAC_Item) == 0x578, "CDAC_Item");

template <typename T>
inline T GetSpecialValueForLevel(const CUtlVector<T>& vecValues, int32_t nLevel) {
    int32_t nIdx = nLevel - 1;
    if (vecValues.m_Size == 0) {
        return static_cast<T>(0);
    }
    int32_t nMax = vecValues.m_Size - 1;
    const int32_t& rIdx = (nIdx >= nMax) ? nMax : nIdx;
    if (rIdx < 0) {
        return vecValues.m_pMemory[0];
    }
    return vecValues.m_pMemory[rIdx];
}

// 1. CDAC_Item_OrbOfVenom (server.dll @ 0x27db90, 512 B)
class CDAC_Item_OrbOfVenom : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecDps;
    CUtlVector<float> m_vecVenomDuration;
    CUtlVector<float> m_vecSupportMultiplier;
    CUtlVector<int32_t> m_vecDefensiveWound;
    CUtlVector<int32_t> m_vecDefensiveAspdSlow;
    CUtlVector<int32_t> m_vecOffensiveDps;

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("dps", GetSpecialValueForLevel(m_vecDps, m_iLevel));
        pKV->SetInt("venom_duration", static_cast<int32_t>(GetSpecialValueForLevel(m_vecVenomDuration, m_iLevel)));
        pKV->SetInt("support_multiplier", static_cast<int32_t>(GetSpecialValueForLevel(m_vecSupportMultiplier, m_iLevel)));
        pKV->SetInt("defensive_wound", GetSpecialValueForLevel(m_vecDefensiveWound, m_iLevel));
        pKV->SetInt("defensive_aspdslow", GetSpecialValueForLevel(m_vecDefensiveAspdSlow, m_iLevel));
        pKV->SetInt("offensive_dps", GetSpecialValueForLevel(m_vecOffensiveDps, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_OrbOfVenom, m_vecOffensiveDps) == 0x5f0, "OrbOfVenom");

// 2. CDAC_Item_Aegis (server.dll @ 0x220fd0, 535 B)
class CDAC_Item_Aegis : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecAegisPrimary;
    CUtlVector<float> m_vecResurrectDelay;
    CUtlVector<int32_t> m_vecHealthPercent;
    CUtlVector<int32_t> m_vecRevengeDamagePercent;
    CUtlVector<int32_t> m_vecDefensiveHealthPercent;
    CUtlVector<int32_t> m_vecSupportFearRange;
    CUtlVector<float> m_vecFearDuration;

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        int32_t nHealthPercent = IsDefensiveItem()
            ? GetSpecialValueForLevel(m_vecDefensiveHealthPercent, m_iLevel)
            : GetSpecialValueForLevel(m_vecHealthPercent, m_iLevel);
        int32_t nRevengeDamagePercent = IsOffensiveItem()
            ? GetSpecialValueForLevel(m_vecRevengeDamagePercent, m_iLevel)
            : 100;
        int32_t nFearRange = IsSupportItem()
            ? GetSpecialValueForLevel(m_vecSupportFearRange, m_iLevel)
            : 0;
        pKV->SetFloat("resurrect_delay", GetSpecialValueForLevel(m_vecResurrectDelay, m_iLevel));
        pKV->SetInt("health_percent", nHealthPercent);
        pKV->SetInt("revenge_damage_percent", nRevengeDamagePercent);
        pKV->SetInt("fear_range", nFearRange);
        pKV->SetFloat("fear_duration", GetSpecialValueForLevel(m_vecFearDuration, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Aegis, m_vecFearDuration) == 0x608, "Aegis");

// 3. CDAC_Item_Eul (server.dll @ 0x25dc20, 561 B)
class CDAC_Item_Eul : public CDAC_Item {
public:
    CUtlVector<float> m_vecEulDuration;
    CUtlVector<int32_t> m_vecManaPerSecond;
    CUtlVector<float> m_vecDefensiveBonusDuration;
    CUtlVector<float> m_vecSupportDuration;
    CUtlVector<int32_t> m_vecOffensiveDamage;
    CUtlVector<int32_t> m_vecSupportAspdSlow;

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        float flDuration = IsDefensiveItem()
            ? (GetSpecialValueForLevel(m_vecEulDuration, m_iLevel) + GetSpecialValueForLevel(m_vecDefensiveBonusDuration, m_iLevel))
            : GetSpecialValueForLevel(m_vecEulDuration, m_iLevel);
        pKV->SetFloat("eul_duration", flDuration);
        pKV->SetInt("mana_per_second", GetSpecialValueForLevel(m_vecManaPerSecond, m_iLevel));
        pKV->SetFloat("support_duration", GetSpecialValueForLevel(m_vecSupportDuration, m_iLevel));
        pKV->SetInt("offensive_damage", GetSpecialValueForLevel(m_vecOffensiveDamage, m_iLevel));
        pKV->SetInt("support_aspd_slow", GetSpecialValueForLevel(m_vecSupportAspdSlow, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Eul, m_vecSupportAspdSlow) == 0x5f0, "Eul");

void RetainPopulateIntrinsicModifierKVPart2(int nSelect, void* pItem, KeyValues* pKV) {
    switch (nSelect) {
        case 0: static_cast<CDAC_Item_OrbOfVenom*>(pItem)->PopulateIntrinsicModifierKV(pKV); break;
        case 1: static_cast<CDAC_Item_Aegis*>(pItem)->PopulateIntrinsicModifierKV(pKV); break;
        case 2: static_cast<CDAC_Item_Eul*>(pItem)->PopulateIntrinsicModifierKV(pKV); break;
    }
}
