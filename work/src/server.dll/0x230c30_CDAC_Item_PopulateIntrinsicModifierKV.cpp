// src: RTTI + schema (`work/schemas/server.dll.json`, `CDAC_Item::PopulateIntrinsicModifierKV` /
//            `CDAC_Ability::PopulateIntrinsicModifierKV` level-scaled special-value serializers,
//            48 per-class exact-string reconstructions in server.dll, leaders @
//            0x237210 [177 B, CDAC_Item_ManaSponge], 0x241570 [182 B, CDAC_Item_Never_Die_Hat],
//            0x2375a0 [188 B, CDAC_Item_TranquilBoots], 0x2253a0 [264 B, CDAC_Item_Armlet],
//            0x230c30 [340 B, CDAC_Item_BladeMail], 0x235870 [416 B, CDAC_Item_ChainMail],
//            0x284de0 [492 B, CDAC_Item_RefresherOrb], 0x234ad0 [566 B, CDAC_Item_Butterfly],
//            0x28bb20 [733 B, CDAC_Item_Skadi])
// Reconstructed on authentic Source 2 hierarchy (`CEntityInstance` 0x38 -> `CBaseEntity` 0x440 ->
// `CDAC_Ability` 0x538 -> `CDAC_Item` 0x578) from `work/schemas/server.dll.json`.
// Compiled with: `./work/toolchain/compile.sh --profile valve --toolset 14.29 --out <obj> <src>`

#include <stddef.h>
#include <stdint.h>

class CEntityIdentity;
class CBodyComponent;
class CScriptComponent;
class CGameSceneNode;
class CCollisionProperty;
class CAbilityData;
class CDAC_Buff;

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
struct CUtlVector {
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
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity");

class CDAC_Ability : public CBaseEntity {
public:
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

// server.dll @ 0x237210 (177 B)
class CDAC_Item_ManaSponge : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecDamageTakenManaGain; // +0x578
    CUtlVector<float> m_vecDebuffResist; // +0x590

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("damage_taken_mana_gain", GetSpecialValueForLevel(m_vecDamageTakenManaGain, m_iLevel));
        pKV->SetFloat("debuff_resist", GetSpecialValueForLevel(m_vecDebuffResist, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_ManaSponge, m_vecDebuffResist) == 0x590, "CDAC_Item_ManaSponge");

// server.dll @ 0x23c330 (177 B)
class CDAC_Item_HeartOfTarrasqueOld : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecHealthBonus; // +0x578
    CUtlVector<float> m_vecBonusHpRegen; // +0x590

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("health_bonus", GetSpecialValueForLevel(m_vecHealthBonus, m_iLevel));
        pKV->SetFloat("bonus_hp_regen", GetSpecialValueForLevel(m_vecBonusHpRegen, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_HeartOfTarrasqueOld, m_vecBonusHpRegen) == 0x590, "CDAC_Item_HeartOfTarrasqueOld");

// server.dll @ 0x3542e0 (177 B)
class CDAC_Ability_Cinderwall_Aura : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecRange; // +0x538
    CUtlVector<float> m_vecFireDuration; // +0x550

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("range", GetSpecialValueForLevel(m_vecRange, m_iLevel));
        pKV->SetFloat("fire_duration", GetSpecialValueForLevel(m_vecFireDuration, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Ability_Cinderwall_Aura, m_vecFireDuration) == 0x550, "CDAC_Ability_Cinderwall_Aura");

// server.dll @ 0x241570 (182 B)
class CDAC_Item_Never_Die_Hat : public CDAC_Item {
public:
    CUtlVector<float> m_vecInvulnerabilityDuration; // +0x578
    CUtlVector<int32_t> m_vecBonusArmor; // +0x590

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetFloat("invulnerability_duration", GetSpecialValueForLevel(m_vecInvulnerabilityDuration, m_iLevel));
        pKV->SetInt("bonus_armor", GetSpecialValueForLevel(m_vecBonusArmor, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Never_Die_Hat, m_vecBonusArmor) == 0x590, "CDAC_Item_Never_Die_Hat");

// server.dll @ 0x249630 (182 B)
class CDAC_Item_BlightStone : public CDAC_Item {
public:
    CUtlVector<float> m_vecDebuffDuration; // +0x578
    CUtlVector<int32_t> m_vecTargetArmor; // +0x590

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetFloat("debuff_duration", GetSpecialValueForLevel(m_vecDebuffDuration, m_iLevel));
        pKV->SetInt("target_armor", GetSpecialValueForLevel(m_vecTargetArmor, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_BlightStone, m_vecTargetArmor) == 0x590, "CDAC_Item_BlightStone");

// server.dll @ 0x24df80 (182 B)
class CDAC_Item_SheepStickOLD : public CDAC_Item {
public:
    CUtlVector<float> m_vecSheepDuration; // +0x578
    CUtlVector<int32_t> m_vecSheepMovementSpeed; // +0x590

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetFloat("sheep_duration", GetSpecialValueForLevel(m_vecSheepDuration, m_iLevel));
        pKV->SetInt("sheep_movement_speed", GetSpecialValueForLevel(m_vecSheepMovementSpeed, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_SheepStickOLD, m_vecSheepMovementSpeed) == 0x590, "CDAC_Item_SheepStickOLD");

// server.dll @ 0x2375a0 (188 B)
class CDAC_Item_TranquilBoots : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecMovementSpeed; // +0x578
    CUtlVector<int32_t> m_vecHealthRegen; // +0x590

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("movement_speed", GetSpecialValueForLevel(m_vecMovementSpeed, m_iLevel));
        pKV->SetInt("health_regen", GetSpecialValueForLevel(m_vecHealthRegen, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_TranquilBoots, m_vecHealthRegen) == 0x590, "CDAC_Item_TranquilBoots");

// server.dll @ 0x238290 (188 B)
class CDAC_Item_MaskOfMadnessOld : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecLifestealPercentage; // +0x578
    CUtlVector<int32_t> m_vecAttackSpeed; // +0x590

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("lifesteal_percentage", GetSpecialValueForLevel(m_vecLifestealPercentage, m_iLevel));
        pKV->SetInt("attack_speed", GetSpecialValueForLevel(m_vecAttackSpeed, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_MaskOfMadnessOld, m_vecAttackSpeed) == 0x590, "CDAC_Item_MaskOfMadnessOld");

// server.dll @ 0x238ee0 (188 B)
class CDAC_Item_BattleFuryOLD : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecCleaveDamagePct; // +0x578
    CUtlVector<int32_t> m_vecItemModifierParam0; // +0x590
    CUtlVector<int32_t> m_vecAttackDamage; // +0x5a8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("cleave_damage_pct", GetSpecialValueForLevel(m_vecCleaveDamagePct, m_iLevel));
        pKV->SetInt("attack_damage", GetSpecialValueForLevel(m_vecAttackDamage, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_BattleFuryOLD, m_vecAttackDamage) == 0x5a8, "CDAC_Item_BattleFuryOLD");

// server.dll @ 0x24b480 (188 B)
class CDAC_Item_Hood_Of_DefianceOld : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecBonusMagicalResistance; // +0x578
    CUtlVector<int32_t> m_vecHealthRegen; // +0x590

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("bonus_magical_resistance", GetSpecialValueForLevel(m_vecBonusMagicalResistance, m_iLevel));
        pKV->SetInt("health_regen", GetSpecialValueForLevel(m_vecHealthRegen, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Hood_Of_DefianceOld, m_vecHealthRegen) == 0x590, "CDAC_Item_Hood_Of_DefianceOld");

// server.dll @ 0x251e30 (188 B)
class CDAC_Ability_HealingWard_HealingAura_Old : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecHealthRegen; // +0x538
    CUtlVector<int32_t> m_vecHealRange; // +0x550

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("health_regen", GetSpecialValueForLevel(m_vecHealthRegen, m_iLevel));
        pKV->SetInt("heal_range", GetSpecialValueForLevel(m_vecHealRange, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Ability_HealingWard_HealingAura_Old, m_vecHealRange) == 0x550, "CDAC_Ability_HealingWard_HealingAura_Old");

// server.dll @ 0x25ced0 (188 B)
class CDAC_Item_DragonLance : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecAttackRange; // +0x590

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("attack_damage", GetSpecialValueForLevel(m_vecAttackDamage, m_iLevel));
        pKV->SetInt("attack_range", GetSpecialValueForLevel(m_vecAttackRange, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_DragonLance, m_vecAttackRange) == 0x590, "CDAC_Item_DragonLance");

// server.dll @ 0x2253a0 (264 B)
class CDAC_Item_Armlet : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecArmor; // +0x590
    CUtlVector<int32_t> m_vecHealthLossPerSecond; // +0x5a8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("attack_damage", GetSpecialValueForLevel(m_vecAttackDamage, m_iLevel));
        pKV->SetInt("armor", GetSpecialValueForLevel(m_vecArmor, m_iLevel));
        pKV->SetInt("health_loss_per_second", GetSpecialValueForLevel(m_vecHealthLossPerSecond, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Armlet, m_vecHealthLossPerSecond) == 0x5a8, "CDAC_Item_Armlet");

// server.dll @ 0x23ef00 (264 B)
class CDAC_Item_Daedalus : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecBonusDamageChance; // +0x590
    CUtlVector<int32_t> m_vecBonusDamageMultiplier; // +0x5a8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("attack_damage", GetSpecialValueForLevel(m_vecAttackDamage, m_iLevel));
        pKV->SetInt("bonus_damage_chance", GetSpecialValueForLevel(m_vecBonusDamageChance, m_iLevel));
        pKV->SetInt("bonus_damage_multiplier", GetSpecialValueForLevel(m_vecBonusDamageMultiplier, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Daedalus, m_vecBonusDamageMultiplier) == 0x5a8, "CDAC_Item_Daedalus");

// server.dll @ 0x23f630 (264 B)
class CDAC_Item_RadianceOld : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecRadius; // +0x590
    CUtlVector<int32_t> m_vecAuraDamage; // +0x5a8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("attack_damage", GetSpecialValueForLevel(m_vecAttackDamage, m_iLevel));
        pKV->SetInt("radius", GetSpecialValueForLevel(m_vecRadius, m_iLevel));
        pKV->SetInt("aura_damage", GetSpecialValueForLevel(m_vecAuraDamage, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_RadianceOld, m_vecAuraDamage) == 0x5a8, "CDAC_Item_RadianceOld");

// server.dll @ 0x24b7d0 (264 B)
class CDAC_Item_Vanguard_Old : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecBonusHealth; // +0x578
    CUtlVector<int32_t> m_vecBlockDamage; // +0x590
    CUtlVector<int32_t> m_vecBlockChance; // +0x5a8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("bonus_health", GetSpecialValueForLevel(m_vecBonusHealth, m_iLevel));
        pKV->SetInt("block_damage", GetSpecialValueForLevel(m_vecBlockDamage, m_iLevel));
        pKV->SetInt("block_chance", GetSpecialValueForLevel(m_vecBlockChance, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Vanguard_Old, m_vecBlockChance) == 0x5a8, "CDAC_Item_Vanguard_Old");

// server.dll @ 0x257de0 (264 B)
class CDAC_Item_Claymore : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecOffensiveAttackDamage; // +0x590
    CUtlVector<int32_t> m_vecDefensiveParryPercent; // +0x5a8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("attack_damage", GetSpecialValueForLevel(m_vecAttackDamage, m_iLevel));
        pKV->SetInt("offensive_attack_damage", GetSpecialValueForLevel(m_vecOffensiveAttackDamage, m_iLevel));
        pKV->SetInt("defensive_parry_percent", GetSpecialValueForLevel(m_vecDefensiveParryPercent, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Claymore, m_vecDefensiveParryPercent) == 0x5a8, "CDAC_Item_Claymore");

// server.dll @ 0x222920 (266 B)
class CDAC_Item_AeonDisk : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecHealthTriggerPercentage; // +0x578
    CUtlVector<int32_t> m_vecHealthBonus; // +0x590
    CUtlVector<float> m_vecInvulnDuration; // +0x5a8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("health_bonus", GetSpecialValueForLevel(m_vecHealthBonus, m_iLevel));
        pKV->SetFloat("invuln_duration", GetSpecialValueForLevel(m_vecInvulnDuration, m_iLevel));
        pKV->SetInt("health_trigger_percentage", GetSpecialValueForLevel(m_vecHealthTriggerPercentage, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_AeonDisk, m_vecInvulnDuration) == 0x5a8, "CDAC_Item_AeonDisk");

// server.dll @ 0x247ff0 (266 B)
class CDAC_Item_Final_Flash_Hat : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecHealthPercentTrigger; // +0x578
    CUtlVector<int32_t> m_vecTargetMagicResistance; // +0x590
    CUtlVector<float> m_vecDebuffDuration; // +0x5a8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("health_percent_trigger", GetSpecialValueForLevel(m_vecHealthPercentTrigger, m_iLevel));
        pKV->SetInt("target_magic_resistance", GetSpecialValueForLevel(m_vecTargetMagicResistance, m_iLevel));
        pKV->SetFloat("debuff_duration", GetSpecialValueForLevel(m_vecDebuffDuration, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Final_Flash_Hat, m_vecDebuffDuration) == 0x5a8, "CDAC_Item_Final_Flash_Hat");

// server.dll @ 0x230c30 (340 B)
class CDAC_Item_BladeMail : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecArmor; // +0x578
    CUtlVector<int32_t> m_vecDamageTakenReflectPercentage; // +0x590
    CUtlVector<int32_t> m_vecOffensiveDamageTakenReflectPercentage; // +0x5a8
    CUtlVector<int32_t> m_vecSupportPercentageReflectedAoe; // +0x5c0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("armor", GetSpecialValueForLevel(m_vecArmor, m_iLevel));
        pKV->SetInt("damage_taken_reflect_percentage", GetSpecialValueForLevel(m_vecDamageTakenReflectPercentage, m_iLevel));
        pKV->SetInt("offensive_damage_taken_reflect_percentage", GetSpecialValueForLevel(m_vecOffensiveDamageTakenReflectPercentage, m_iLevel));
        pKV->SetInt("support_percentage_reflected_aoe", GetSpecialValueForLevel(m_vecSupportPercentageReflectedAoe, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_BladeMail, m_vecSupportPercentageReflectedAoe) == 0x5c0, "CDAC_Item_BladeMail");

// server.dll @ 0x23b5e0 (340 B)
class CDAC_Item_RefresherOrbOLD : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecManaRestored; // +0x578
    CUtlVector<int32_t> m_vecRefreshRadius; // +0x590
    CUtlVector<int32_t> m_vecAllyCooldownMultiplier; // +0x5a8
    CUtlVector<int32_t> m_vecAllyManaRestored; // +0x5c0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("mana_restored", GetSpecialValueForLevel(m_vecManaRestored, m_iLevel));
        pKV->SetInt("refresh_radius", GetSpecialValueForLevel(m_vecRefreshRadius, m_iLevel));
        pKV->SetInt("ally_cooldown_multiplier", GetSpecialValueForLevel(m_vecAllyCooldownMultiplier, m_iLevel));
        pKV->SetInt("ally_mana_restored", GetSpecialValueForLevel(m_vecAllyManaRestored, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_RefresherOrbOLD, m_vecAllyManaRestored) == 0x5c0, "CDAC_Item_RefresherOrbOLD");

// server.dll @ 0x246960 (340 B)
class CDAC_Item_GoldOnLastHitHat : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecPercentChance; // +0x578
    CUtlVector<int32_t> m_vecGold; // +0x590
    CUtlVector<int32_t> m_vecTargetHealthPercent; // +0x5a8
    CUtlVector<int32_t> m_vecTargetCritMultiplier; // +0x5c0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("percent_chance", GetSpecialValueForLevel(m_vecPercentChance, m_iLevel));
        pKV->SetInt("gold", GetSpecialValueForLevel(m_vecGold, m_iLevel));
        pKV->SetInt("target_health_percent", GetSpecialValueForLevel(m_vecTargetHealthPercent, m_iLevel));
        pKV->SetInt("target_crit_multiplier", GetSpecialValueForLevel(m_vecTargetCritMultiplier, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_GoldOnLastHitHat, m_vecTargetCritMultiplier) == 0x5c0, "CDAC_Item_GoldOnLastHitHat");

// server.dll @ 0x272220 (340 B)
class CDAC_Item_Kaya : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecBonusSpellDamage; // +0x578
    CUtlVector<int32_t> m_vecOffensiveBonusSpellDamage; // +0x590
    CUtlVector<int32_t> m_vecDefensiveOutgoingDamageIntoShell; // +0x5a8
    CUtlVector<int32_t> m_vecSupportBonusDebuffDuration; // +0x5c0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("bonus_spell_damage", GetSpecialValueForLevel(m_vecBonusSpellDamage, m_iLevel));
        pKV->SetInt("offensive_bonus_spell_damage", GetSpecialValueForLevel(m_vecOffensiveBonusSpellDamage, m_iLevel));
        pKV->SetInt("defensive_outgoing_damage_into_shell", GetSpecialValueForLevel(m_vecDefensiveOutgoingDamageIntoShell, m_iLevel));
        pKV->SetInt("support_bonus_debuff_duration", GetSpecialValueForLevel(m_vecSupportBonusDebuffDuration, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Kaya, m_vecSupportBonusDebuffDuration) == 0x5c0, "CDAC_Item_Kaya");

// server.dll @ 0x278050 (340 B)
class CDAC_Item_MaskOfMadness : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecLifestealPercentage; // +0x578
    CUtlVector<int32_t> m_vecAttackSpeed; // +0x590
    CUtlVector<int32_t> m_vecDefensiveLifesteal; // +0x5a8
    CUtlVector<int32_t> m_vecOffensiveAspd; // +0x5c0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("lifesteal_percentage", GetSpecialValueForLevel(m_vecLifestealPercentage, m_iLevel));
        pKV->SetInt("attack_speed", GetSpecialValueForLevel(m_vecAttackSpeed, m_iLevel));
        pKV->SetInt("offensive_aspd", GetSpecialValueForLevel(m_vecOffensiveAspd, m_iLevel));
        pKV->SetInt("defensive_lifesteal", GetSpecialValueForLevel(m_vecDefensiveLifesteal, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_MaskOfMadness, m_vecOffensiveAspd) == 0x5c0, "CDAC_Item_MaskOfMadness");

// server.dll @ 0x27c610 (340 B)
class CDAC_Item_OctarineEssence : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecCooldownPercentage; // +0x578
    CUtlVector<int32_t> m_vecSupportSpellLifestealPercentage; // +0x590
    CUtlVector<int32_t> m_vecDefensiveShieldAmount; // +0x5a8
    CUtlVector<int32_t> m_vecOffensiveCooldownReductionOnAttack; // +0x5c0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("cooldown_percentage", GetSpecialValueForLevel(m_vecCooldownPercentage, m_iLevel));
        pKV->SetInt("offensive_cooldown_reduction_on_attack", GetSpecialValueForLevel(m_vecOffensiveCooldownReductionOnAttack, m_iLevel));
        pKV->SetInt("defensive_shield_amount", GetSpecialValueForLevel(m_vecDefensiveShieldAmount, m_iLevel));
        pKV->SetInt("support_spell_lifesteal_percentage", GetSpecialValueForLevel(m_vecSupportSpellLifestealPercentage, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_OctarineEssence, m_vecOffensiveCooldownReductionOnAttack) == 0x5c0, "CDAC_Item_OctarineEssence");

// server.dll @ 0x28efd0 (340 B)
class CDAC_Item_Talisman_of_Evasion : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecEvasionPct; // +0x578
    CUtlVector<int32_t> m_vecDefensiveEvasionPct; // +0x590
    CUtlVector<int32_t> m_vecOffensiveChanceToCounter; // +0x5a8
    CUtlVector<int32_t> m_vecSupportBonusMana; // +0x5c0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("evasion_pct", GetSpecialValueForLevel(m_vecEvasionPct, m_iLevel));
        pKV->SetInt("defensive_evasion_pct", GetSpecialValueForLevel(m_vecDefensiveEvasionPct, m_iLevel));
        pKV->SetInt("offensive_chance_to_counter", GetSpecialValueForLevel(m_vecOffensiveChanceToCounter, m_iLevel));
        pKV->SetInt("support_bonus_mana", GetSpecialValueForLevel(m_vecSupportBonusMana, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Talisman_of_Evasion, m_vecSupportBonusMana) == 0x5c0, "CDAC_Item_Talisman_of_Evasion");

// server.dll @ 0x29ab20 (340 B)
class CDAC_Item_VitalityBooster : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecHealthBonus; // +0x578
    CUtlVector<int32_t> m_vecDefensiveHealthBonus; // +0x590
    CUtlVector<int32_t> m_vecOffensiveBonusDamage; // +0x5a8
    CUtlVector<int32_t> m_vecSupportExtraLives; // +0x5c0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("health_bonus", GetSpecialValueForLevel(m_vecHealthBonus, m_iLevel));
        pKV->SetInt("offensive_bonus_damage", GetSpecialValueForLevel(m_vecOffensiveBonusDamage, m_iLevel));
        pKV->SetInt("defensive_health_bonus", GetSpecialValueForLevel(m_vecDefensiveHealthBonus, m_iLevel));
        pKV->SetInt("support_extra_lives", GetSpecialValueForLevel(m_vecSupportExtraLives, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_VitalityBooster, m_vecSupportExtraLives) == 0x5c0, "CDAC_Item_VitalityBooster");

// server.dll @ 0x29bed0 (340 B)
class CDAC_Item_VoidStone : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecManaPerSecond; // +0x578
    CUtlVector<int32_t> m_vecOffensiveBonusDamageFullMana; // +0x590
    CUtlVector<int32_t> m_vecDefensiveBonusMresFullMana; // +0x5a8
    CUtlVector<int32_t> m_vecSupportHpRegenFullMana; // +0x5c0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("mana_per_second", GetSpecialValueForLevel(m_vecManaPerSecond, m_iLevel));
        pKV->SetInt("offensive_bonus_damage_full_mana", GetSpecialValueForLevel(m_vecOffensiveBonusDamageFullMana, m_iLevel));
        pKV->SetInt("defensive_bonus_mres_full_mana", GetSpecialValueForLevel(m_vecDefensiveBonusMresFullMana, m_iLevel));
        pKV->SetInt("support_hp_regen_full_mana", GetSpecialValueForLevel(m_vecSupportHpRegenFullMana, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_VoidStone, m_vecSupportHpRegenFullMana) == 0x5c0, "CDAC_Item_VoidStone");

// server.dll @ 0x24bed0 (342 B)
class CDAC_Item_CraniumBasherOld : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecBashChance; // +0x578
    CUtlVector<float> m_vecBashDuration; // +0x590
    CUtlVector<int32_t> m_vecBonusDamage; // +0x5a8
    CUtlVector<int32_t> m_vecBonusChanceDamage; // +0x5c0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("bash_chance", GetSpecialValueForLevel(m_vecBashChance, m_iLevel));
        pKV->SetFloat("bash_duration", GetSpecialValueForLevel(m_vecBashDuration, m_iLevel));
        pKV->SetInt("bonus_damage", GetSpecialValueForLevel(m_vecBonusDamage, m_iLevel));
        pKV->SetInt("bonus_chance_damage", GetSpecialValueForLevel(m_vecBonusChanceDamage, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_CraniumBasherOld, m_vecBonusChanceDamage) == 0x5c0, "CDAC_Item_CraniumBasherOld");

// server.dll @ 0x277030 (342 B)
class CDAC_Item_MaskOfDeath : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecLifestealPercentage; // +0x578
    CUtlVector<int32_t> m_vecDefensiveSpellLifestealPercentage; // +0x590
    CUtlVector<int32_t> m_vecSupportExtraLifestealPerAttack; // +0x5a8
    CUtlVector<float> m_vecOffensiveAspdPerMissingHealth; // +0x5c0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("lifesteal_percentage", GetSpecialValueForLevel(m_vecLifestealPercentage, m_iLevel));
        pKV->SetInt("defensive_spell_lifesteal_percentage", GetSpecialValueForLevel(m_vecDefensiveSpellLifestealPercentage, m_iLevel));
        pKV->SetInt("support_extra_lifesteal_per_attack", GetSpecialValueForLevel(m_vecSupportExtraLifestealPerAttack, m_iLevel));
        pKV->SetFloat("offensive_aspd_per_missing_health", GetSpecialValueForLevel(m_vecOffensiveAspdPerMissingHealth, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_MaskOfDeath, m_vecOffensiveAspdPerMissingHealth) == 0x5c0, "CDAC_Item_MaskOfDeath");

// server.dll @ 0x28a970 (342 B)
class CDAC_Item_SilverEdge : public CDAC_Item {
public:
    CUtlVector<float> m_vecBreakDuration; // +0x578
    CUtlVector<int32_t> m_vecOffensiveDamage; // +0x590
    CUtlVector<int32_t> m_vecAttackSpeed; // +0x5a8
    CUtlVector<int32_t> m_vecBonusHealth; // +0x5c0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetFloat("break_duration", GetSpecialValueForLevel(m_vecBreakDuration, m_iLevel));
        pKV->SetInt("offensive_damage", GetSpecialValueForLevel(m_vecOffensiveDamage, m_iLevel));
        pKV->SetInt("attack_speed", GetSpecialValueForLevel(m_vecAttackSpeed, m_iLevel));
        pKV->SetInt("bonus_health", GetSpecialValueForLevel(m_vecBonusHealth, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_SilverEdge, m_vecBonusHealth) == 0x5c0, "CDAC_Item_SilverEdge");

// server.dll @ 0x235870 (416 B)
class CDAC_Item_ChainMail : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecBonusArmor; // +0x578
    CUtlVector<int32_t> m_vecDefensiveBonusArmor; // +0x590
    CUtlVector<int32_t> m_vecOffensiveDamageReturn; // +0x5a8
    CUtlVector<int32_t> m_vecSupportAoeArmor; // +0x5c0
    CUtlVector<int32_t> m_vecSupportAoeRadius; // +0x5d8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("bonus_armor", GetSpecialValueForLevel(m_vecBonusArmor, m_iLevel));
        pKV->SetInt("defensive_bonus_armor", GetSpecialValueForLevel(m_vecDefensiveBonusArmor, m_iLevel));
        pKV->SetInt("offensive_damage_return", GetSpecialValueForLevel(m_vecOffensiveDamageReturn, m_iLevel));
        pKV->SetInt("support_aoe_armor", GetSpecialValueForLevel(m_vecSupportAoeArmor, m_iLevel));
        pKV->SetInt("support_aoe_radius", GetSpecialValueForLevel(m_vecSupportAoeRadius, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_ChainMail, m_vecSupportAoeRadius) == 0x5d8, "CDAC_Item_ChainMail");

// server.dll @ 0x23c790 (416 B)
class CDAC_Item_AssaultCuirass : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecAttackSpeedBuff; // +0x578
    CUtlVector<int32_t> m_vecArmorBuff; // +0x590
    CUtlVector<int32_t> m_vecAttackSpeedDebuff; // +0x5a8
    CUtlVector<int32_t> m_vecArmorDebuff; // +0x5c0
    CUtlVector<int32_t> m_vecRadius; // +0x5d8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("attack_speed_buff", GetSpecialValueForLevel(m_vecAttackSpeedBuff, m_iLevel));
        pKV->SetInt("armor_buff", GetSpecialValueForLevel(m_vecArmorBuff, m_iLevel));
        pKV->SetInt("attack_speed_debuff", GetSpecialValueForLevel(m_vecAttackSpeedDebuff, m_iLevel));
        pKV->SetInt("armor_debuff", GetSpecialValueForLevel(m_vecArmorDebuff, m_iLevel));
        pKV->SetInt("radius", GetSpecialValueForLevel(m_vecRadius, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_AssaultCuirass, m_vecRadius) == 0x5d8, "CDAC_Item_AssaultCuirass");

// server.dll @ 0x258ef0 (416 B)
class CDAC_Item_Crystalis : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecBonusDamageChance; // +0x590
    CUtlVector<int32_t> m_vecBonusDamageMultiplier; // +0x5a8
    CUtlVector<int32_t> m_vecOffensiveBonusDamageMultiplier; // +0x5c0
    CUtlVector<int32_t> m_vecSupportBonusDamage; // +0x5d8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("attack_damage", GetSpecialValueForLevel(m_vecAttackDamage, m_iLevel));
        pKV->SetInt("bonus_damage_chance", GetSpecialValueForLevel(m_vecBonusDamageChance, m_iLevel));
        pKV->SetInt("bonus_damage_multiplier", GetSpecialValueForLevel(m_vecBonusDamageMultiplier, m_iLevel));
        pKV->SetInt("offensive_bonus_damage_multiplier", GetSpecialValueForLevel(m_vecOffensiveBonusDamageMultiplier, m_iLevel));
        pKV->SetInt("support_bonus_damage", GetSpecialValueForLevel(m_vecSupportBonusDamage, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Crystalis, m_vecSupportBonusDamage) == 0x5d8, "CDAC_Item_Crystalis");

// server.dll @ 0x260b40 (416 B)
class CDAC_Item_GlovesOfHaste : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecAttackSpeed; // +0x578
    CUtlVector<int32_t> m_vecOffensiveAspd; // +0x590
    CUtlVector<int32_t> m_vecSupportManaPercent; // +0x5a8
    CUtlVector<int32_t> m_vecDefensiveMinistunAttacks; // +0x5c0
    CUtlVector<float> m_vecDefensiveMinistunDuration; // +0x5d8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("attack_speed", GetSpecialValueForLevel(m_vecAttackSpeed, m_iLevel));
        pKV->SetInt("offensive_aspd", GetSpecialValueForLevel(m_vecOffensiveAspd, m_iLevel));
        pKV->SetInt("support_mana_percent", GetSpecialValueForLevel(m_vecSupportManaPercent, m_iLevel));
        pKV->SetInt("defensive_ministun_attacks", GetSpecialValueForLevel(m_vecDefensiveMinistunAttacks, m_iLevel));
        pKV->SetFloat("defensive_ministun_duration", GetSpecialValueForLevel(m_vecDefensiveMinistunDuration, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_GlovesOfHaste, m_vecDefensiveMinistunDuration) == 0x5d8, "CDAC_Item_GlovesOfHaste");

// server.dll @ 0x27a370 (416 B)
class CDAC_Item_MoonShard : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecAttackSpeed; // +0x578
    CUtlVector<int32_t> m_vecOffensiveAttackSpeed; // +0x590
    CUtlVector<int32_t> m_vecDefensiveEvadeFrequency; // +0x5a8
    CUtlVector<int32_t> m_vecSupportAttackSpeed; // +0x5c0
    CUtlVector<int32_t> m_vecSupportAttackDamageReduction; // +0x5d8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("attack_speed", GetSpecialValueForLevel(m_vecAttackSpeed, m_iLevel));
        pKV->SetInt("offensive_attack_speed", GetSpecialValueForLevel(m_vecOffensiveAttackSpeed, m_iLevel));
        pKV->SetInt("defensive_evade_frequency", GetSpecialValueForLevel(m_vecDefensiveEvadeFrequency, m_iLevel));
        pKV->SetInt("support_attack_speed", GetSpecialValueForLevel(m_vecSupportAttackSpeed, m_iLevel));
        pKV->SetInt("support_attack_damage_reduction", GetSpecialValueForLevel(m_vecSupportAttackDamageReduction, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_MoonShard, m_vecSupportAttackDamageReduction) == 0x5d8, "CDAC_Item_MoonShard");

// server.dll @ 0x28d400 (416 B)
class CDAC_Item_StonehallCloak : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecHpPerKill; // +0x578
    CUtlVector<int32_t> m_vecOffensiveDmgEachKill; // +0x590
    CUtlVector<int32_t> m_vecDefensiveHpPerKill; // +0x5a8
    CUtlVector<int32_t> m_vecSupportKillThreshold; // +0x5c0
    CUtlVector<int32_t> m_vecSupportBonusArmor; // +0x5d8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("hp_per_kill", GetSpecialValueForLevel(m_vecHpPerKill, m_iLevel));
        pKV->SetInt("defensive_hp_per_kill", GetSpecialValueForLevel(m_vecDefensiveHpPerKill, m_iLevel));
        pKV->SetInt("offensive_dmg_each_kill", GetSpecialValueForLevel(m_vecOffensiveDmgEachKill, m_iLevel));
        pKV->SetInt("support_kill_threshold", GetSpecialValueForLevel(m_vecSupportKillThreshold, m_iLevel));
        pKV->SetInt("support_bonus_armor", GetSpecialValueForLevel(m_vecSupportBonusArmor, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_StonehallCloak, m_vecSupportBonusArmor) == 0x5d8, "CDAC_Item_StonehallCloak");

// server.dll @ 0x240210 (431 B)
class CDAC_Item_SkadiOLD : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecBonusHealth; // +0x578
    CUtlVector<float> m_vecColdDurationMelee; // +0x590
    CUtlVector<float> m_vecColdDurationRanged; // +0x5a8
    CUtlVector<int32_t> m_vecColdMovementSpeed; // +0x5c0
    CUtlVector<int32_t> m_vecColdAttackSpeed; // +0x5d8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("bonus_health", GetSpecialValueForLevel(m_vecBonusHealth, m_iLevel));
        pKV->SetFloat("cold_duration_melee", GetSpecialValueForLevel(m_vecColdDurationMelee, m_iLevel));
        pKV->SetFloat("cold_duration_ranged", GetSpecialValueForLevel(m_vecColdDurationRanged, m_iLevel));
        pKV->SetInt("cold_movement_speed", GetSpecialValueForLevel(m_vecColdMovementSpeed, m_iLevel));
        pKV->SetInt("cold_attack_speed", GetSpecialValueForLevel(m_vecColdAttackSpeed, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_SkadiOLD, m_vecColdAttackSpeed) == 0x5d8, "CDAC_Item_SkadiOLD");

// server.dll @ 0x287e50 (431 B)
class CDAC_Item_SheepStick : public CDAC_Item {
public:
    CUtlVector<float> m_vecSheepDuration; // +0x578
    CUtlVector<int32_t> m_vecSheepMovementSpeed; // +0x590
    CUtlVector<int32_t> m_vecManaPerSecond; // +0x5a8
    CUtlVector<int32_t> m_vecOffensiveBonusDamage; // +0x5c0
    CUtlVector<float> m_vecDefensiveSheepDuration; // +0x5d8

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetFloat("sheep_duration", GetSpecialValueForLevel(m_vecSheepDuration, m_iLevel));
        pKV->SetInt("sheep_movement_speed", GetSpecialValueForLevel(m_vecSheepMovementSpeed, m_iLevel));
        pKV->SetInt("mana_per_second", GetSpecialValueForLevel(m_vecManaPerSecond, m_iLevel));
        pKV->SetInt("offensive_bonus_damage", GetSpecialValueForLevel(m_vecOffensiveBonusDamage, m_iLevel));
        pKV->SetFloat("defensive_sheep_duration", GetSpecialValueForLevel(m_vecDefensiveSheepDuration, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_SheepStick, m_vecDefensiveSheepDuration) == 0x5d8, "CDAC_Item_SheepStick");

// server.dll @ 0x284de0 (492 B)
class CDAC_Item_RefresherOrb : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecManaRestored; // +0x578
    CUtlVector<int32_t> m_vecRefreshRadius; // +0x590
    CUtlVector<int32_t> m_vecAllyCooldownMultiplier; // +0x5a8
    CUtlVector<int32_t> m_vecAllyManaRestored; // +0x5c0
    CUtlVector<int32_t> m_vecOffensiveNextSpellAmp; // +0x5d8
    CUtlVector<int32_t> m_vecDefensiveHealthPercentageTrigger; // +0x5f0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("mana_restored", GetSpecialValueForLevel(m_vecManaRestored, m_iLevel));
        pKV->SetInt("refresh_radius", GetSpecialValueForLevel(m_vecRefreshRadius, m_iLevel));
        pKV->SetInt("ally_cooldown_multiplier", GetSpecialValueForLevel(m_vecAllyCooldownMultiplier, m_iLevel));
        pKV->SetInt("ally_mana_restored", GetSpecialValueForLevel(m_vecAllyManaRestored, m_iLevel));
        pKV->SetInt("offensive_next_spell_amp", GetSpecialValueForLevel(m_vecOffensiveNextSpellAmp, m_iLevel));
        pKV->SetInt("defensive_health_percentage_trigger", GetSpecialValueForLevel(m_vecDefensiveHealthPercentageTrigger, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_RefresherOrb, m_vecDefensiveHealthPercentageTrigger) == 0x5f0, "CDAC_Item_RefresherOrb");

// server.dll @ 0x299430 (492 B)
class CDAC_Item_Vanguard : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecBonusHealth; // +0x578
    CUtlVector<int32_t> m_vecBlockDamage; // +0x590
    CUtlVector<int32_t> m_vecBlockChance; // +0x5a8
    CUtlVector<int32_t> m_vecDefensiveHealthBonus; // +0x5c0
    CUtlVector<int32_t> m_vecOffensiveBlockDamageDealt; // +0x5d8
    CUtlVector<int32_t> m_vecSupportGuaranteedBlockAttacks; // +0x5f0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("bonus_health", GetSpecialValueForLevel(m_vecBonusHealth, m_iLevel));
        pKV->SetInt("block_damage", GetSpecialValueForLevel(m_vecBlockDamage, m_iLevel));
        pKV->SetInt("block_chance", GetSpecialValueForLevel(m_vecBlockChance, m_iLevel));
        pKV->SetInt("defensive_health_bonus", GetSpecialValueForLevel(m_vecDefensiveHealthBonus, m_iLevel));
        pKV->SetInt("offensive_block_damage_dealt", GetSpecialValueForLevel(m_vecOffensiveBlockDamageDealt, m_iLevel));
        pKV->SetInt("support_guaranteed_block_attacks", GetSpecialValueForLevel(m_vecSupportGuaranteedBlockAttacks, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Vanguard, m_vecSupportGuaranteedBlockAttacks) == 0x5f0, "CDAC_Item_Vanguard");

// server.dll @ 0x25b040 (494 B)
class CDAC_Item_Desolator : public CDAC_Item {
public:
    CUtlVector<float> m_vecDebuffDuration; // +0x578
    CUtlVector<int32_t> m_vecTargetArmor; // +0x590
    CUtlVector<int32_t> m_vecOffensiveTargetArmor; // +0x5a8
    CUtlVector<int32_t> m_vecDefensiveArmor; // +0x5c0
    CUtlVector<int32_t> m_vecSupportArmorPerHit; // +0x5d8
    CUtlVector<int32_t> m_vecSupportOffensiveArmorPerHit; // +0x5f0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetFloat("debuff_duration", GetSpecialValueForLevel(m_vecDebuffDuration, m_iLevel));
        pKV->SetInt("target_armor", GetSpecialValueForLevel(m_vecTargetArmor, m_iLevel));
        pKV->SetInt("offensive_target_armor", GetSpecialValueForLevel(m_vecOffensiveTargetArmor, m_iLevel));
        pKV->SetInt("defensive_armor", GetSpecialValueForLevel(m_vecDefensiveArmor, m_iLevel));
        pKV->SetInt("support_armor_per_hit", GetSpecialValueForLevel(m_vecSupportArmorPerHit, m_iLevel));
        pKV->SetInt("support_offensive_armor_per_hit", GetSpecialValueForLevel(m_vecSupportOffensiveArmorPerHit, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Desolator, m_vecSupportOffensiveArmorPerHit) == 0x5f0, "CDAC_Item_Desolator");

// server.dll @ 0x239ed0 (505 B)
class CDAC_Item_MaelstromOld : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecBoltChancePercentage; // +0x578
    CUtlVector<int32_t> m_vecBoltDamage; // +0x590
    CUtlVector<int32_t> m_vecBoltTargets; // +0x5a8
    CUtlVector<int32_t> m_vecBoltSearchRadius; // +0x5c0
    CUtlVector<float> m_vecChainDelayTime; // +0x5d8
    CUtlVector<float> m_vecChainCooldown; // +0x5f0

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("bolt_chance_percentage", GetSpecialValueForLevel(m_vecBoltChancePercentage, m_iLevel));
        pKV->SetInt("bolt_damage", GetSpecialValueForLevel(m_vecBoltDamage, m_iLevel));
        pKV->SetInt("bolt_targets", GetSpecialValueForLevel(m_vecBoltTargets, m_iLevel));
        pKV->SetInt("bolt_search_radius", GetSpecialValueForLevel(m_vecBoltSearchRadius, m_iLevel));
        pKV->SetFloat("chain_delay_time", GetSpecialValueForLevel(m_vecChainDelayTime, m_iLevel));
        pKV->SetFloat("chain_cooldown", GetSpecialValueForLevel(m_vecChainCooldown, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_MaelstromOld, m_vecChainCooldown) == 0x5f0, "CDAC_Item_MaelstromOld");

// server.dll @ 0x234ad0 (566 B)
class CDAC_Item_Butterfly : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecAttackSpeed; // +0x590
    CUtlVector<int32_t> m_vecEvasion; // +0x5a8
    CUtlVector<int32_t> m_vecOffensiveAttackDamage; // +0x5c0
    CUtlVector<int32_t> m_vecOffensiveAttackSpeed; // +0x5d8
    CUtlVector<int32_t> m_vecDefensiveEvasion; // +0x5f0
    CUtlVector<int32_t> m_vecSupportManaGainOnEvade; // +0x608

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("attack_damage", GetSpecialValueForLevel(m_vecAttackDamage, m_iLevel));
        pKV->SetInt("attack_speed", GetSpecialValueForLevel(m_vecAttackSpeed, m_iLevel));
        pKV->SetInt("evasion", GetSpecialValueForLevel(m_vecEvasion, m_iLevel));
        pKV->SetInt("offensive_attack_damage", GetSpecialValueForLevel(m_vecOffensiveAttackDamage, m_iLevel));
        pKV->SetInt("offensive_attack_speed", GetSpecialValueForLevel(m_vecOffensiveAttackSpeed, m_iLevel));
        pKV->SetInt("defensive_evasion", GetSpecialValueForLevel(m_vecDefensiveEvasion, m_iLevel));
        pKV->SetInt("support_mana_gain_on_evade", GetSpecialValueForLevel(m_vecSupportManaGainOnEvade, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Butterfly, m_vecSupportManaGainOnEvade) == 0x608, "CDAC_Item_Butterfly");

// server.dll @ 0x26b0e0 (566 B)
class CDAC_Item_Hand_Of_Midas : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecAttackSpeed; // +0x578
    CUtlVector<int32_t> m_vecGold; // +0x590
    CUtlVector<int32_t> m_vecPercentGold; // +0x5a8
    CUtlVector<int32_t> m_vecSupportSummonPercentGold; // +0x5c0
    CUtlVector<int32_t> m_vecOffensiveTargetHealthPercent; // +0x5d8
    CUtlVector<int32_t> m_vecOffensivePercentCrit; // +0x5f0
    CUtlVector<int32_t> m_vecDefensiveHealAmount; // +0x608

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("attack_speed", GetSpecialValueForLevel(m_vecAttackSpeed, m_iLevel));
        pKV->SetInt("gold", GetSpecialValueForLevel(m_vecGold, m_iLevel));
        pKV->SetInt("percent_gold", GetSpecialValueForLevel(m_vecPercentGold, m_iLevel));
        pKV->SetInt("support_summon_percent_gold", GetSpecialValueForLevel(m_vecSupportSummonPercentGold, m_iLevel));
        pKV->SetInt("offensive_target_health_percent", GetSpecialValueForLevel(m_vecOffensiveTargetHealthPercent, m_iLevel));
        pKV->SetInt("offensive_percent_crit", GetSpecialValueForLevel(m_vecOffensivePercentCrit, m_iLevel));
        pKV->SetInt("defensive_heal_amount", GetSpecialValueForLevel(m_vecDefensiveHealAmount, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Hand_Of_Midas, m_vecDefensiveHealAmount) == 0x608, "CDAC_Item_Hand_Of_Midas");

// server.dll @ 0x28e1b0 (566 B)
class CDAC_Item_StonehallPike : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecDamagePerKill; // +0x578
    CUtlVector<int32_t> m_vecMaxDamage; // +0x590
    CUtlVector<int32_t> m_vecOffensiveDamagePerKill; // +0x5a8
    CUtlVector<int32_t> m_vecDefensiveHealEachKill; // +0x5c0
    CUtlVector<int32_t> m_vecSupportKillThreshold; // +0x5d8
    CUtlVector<int32_t> m_vecSupportBonusAspd; // +0x5f0
    CUtlVector<int32_t> m_vecAttackDamage; // +0x608

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("damage_per_kill", GetSpecialValueForLevel(m_vecDamagePerKill, m_iLevel));
        pKV->SetInt("max_damage", GetSpecialValueForLevel(m_vecMaxDamage, m_iLevel));
        pKV->SetInt("offensive_damage_per_kill", GetSpecialValueForLevel(m_vecOffensiveDamagePerKill, m_iLevel));
        pKV->SetInt("defensive_heal_each_kill", GetSpecialValueForLevel(m_vecDefensiveHealEachKill, m_iLevel));
        pKV->SetInt("support_kill_threshold", GetSpecialValueForLevel(m_vecSupportKillThreshold, m_iLevel));
        pKV->SetInt("support_bonus_aspd", GetSpecialValueForLevel(m_vecSupportBonusAspd, m_iLevel));
        pKV->SetInt("attack_damage", GetSpecialValueForLevel(m_vecAttackDamage, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_StonehallPike, m_vecAttackDamage) == 0x608, "CDAC_Item_StonehallPike");

// server.dll @ 0x2285c0 (583 B)
class CDAC_Item_CraniumBasher : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecBashChance; // +0x578
    CUtlVector<float> m_vecBashDuration; // +0x590
    CUtlVector<int32_t> m_vecBonusDamage; // +0x5a8
    CUtlVector<int32_t> m_vecBonusChanceDamage; // +0x5c0
    CUtlVector<int32_t> m_vecOffensiveDamage; // +0x5d8
    CUtlVector<int32_t> m_vecDefensiveDamageReduction; // +0x5f0
    CUtlVector<float> m_vecDefensiveDuration; // +0x608

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("bash_chance", GetSpecialValueForLevel(m_vecBashChance, m_iLevel));
        pKV->SetFloat("bash_duration", GetSpecialValueForLevel(m_vecBashDuration, m_iLevel));
        pKV->SetInt("bonus_damage", GetSpecialValueForLevel(m_vecBonusDamage, m_iLevel));
        pKV->SetInt("bonus_chance_damage", GetSpecialValueForLevel(m_vecBonusChanceDamage, m_iLevel));
        pKV->SetInt("offensive_damage", GetSpecialValueForLevel(m_vecOffensiveDamage, m_iLevel));
        pKV->SetInt("defensive_damage_reduction", GetSpecialValueForLevel(m_vecDefensiveDamageReduction, m_iLevel));
        pKV->SetFloat("defensive_duration", GetSpecialValueForLevel(m_vecDefensiveDuration, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_CraniumBasher, m_vecDefensiveDuration) == 0x608, "CDAC_Item_CraniumBasher");

// server.dll @ 0x28bb20 (733 B)
class CDAC_Item_Skadi : public CDAC_Item {
public:
    CUtlVector<int32_t> m_vecBonusHealth; // +0x578
    CUtlVector<float> m_vecColdDurationMelee; // +0x590
    CUtlVector<float> m_vecColdDurationRanged; // +0x5a8
    CUtlVector<int32_t> m_vecColdMovementSpeed; // +0x5c0
    CUtlVector<int32_t> m_vecColdAttackSpeed; // +0x5d8
    CUtlVector<int32_t> m_vecOffensiveAttackSpeedSteal; // +0x5f0
    CUtlVector<int32_t> m_vecDefensiveColdAttackSpeedBonus; // +0x608
    CUtlVector<int32_t> m_vecSupportAttacksToDisarm; // +0x620
    CUtlVector<int32_t> m_vecSupportDisarmDuration; // +0x638

    void PopulateIntrinsicModifierKV(KeyValues* pKV) {
        pKV->SetInt("bonus_health", GetSpecialValueForLevel(m_vecBonusHealth, m_iLevel));
        pKV->SetFloat("cold_duration_melee", GetSpecialValueForLevel(m_vecColdDurationMelee, m_iLevel));
        pKV->SetFloat("cold_duration_ranged", GetSpecialValueForLevel(m_vecColdDurationRanged, m_iLevel));
        pKV->SetInt("cold_movement_speed", GetSpecialValueForLevel(m_vecColdMovementSpeed, m_iLevel));
        pKV->SetInt("cold_attack_speed", GetSpecialValueForLevel(m_vecColdAttackSpeed, m_iLevel));
        pKV->SetInt("offensive_attack_speed_steal", GetSpecialValueForLevel(m_vecOffensiveAttackSpeedSteal, m_iLevel));
        pKV->SetInt("defensive_cold_attack_speed_bonus", GetSpecialValueForLevel(m_vecDefensiveColdAttackSpeedBonus, m_iLevel));
        pKV->SetInt("support_attacks_to_disarm", GetSpecialValueForLevel(m_vecSupportAttacksToDisarm, m_iLevel));
        pKV->SetInt("support_disarm_duration", GetSpecialValueForLevel(m_vecSupportDisarmDuration, m_iLevel));
    }
};
static_assert(offsetof(CDAC_Item_Skadi, m_vecSupportDisarmDuration) == 0x638, "CDAC_Item_Skadi");

void InstantiatePopulateIntrinsicModifierKV(void* pObj, KeyValues* pKV) {
    reinterpret_cast<CDAC_Item_ManaSponge*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_HeartOfTarrasqueOld*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Ability_Cinderwall_Aura*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_Never_Die_Hat*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_BlightStone*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_SheepStickOLD*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_TranquilBoots*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_MaskOfMadnessOld*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_BattleFuryOLD*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_Hood_Of_DefianceOld*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Ability_HealingWard_HealingAura_Old*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_DragonLance*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_Armlet*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_Daedalus*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_RadianceOld*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_Vanguard_Old*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_Claymore*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_AeonDisk*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_Final_Flash_Hat*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_BladeMail*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_RefresherOrbOLD*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_GoldOnLastHitHat*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_Kaya*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_MaskOfMadness*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_OctarineEssence*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_Talisman_of_Evasion*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_VitalityBooster*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_VoidStone*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_CraniumBasherOld*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_MaskOfDeath*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_SilverEdge*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_ChainMail*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_AssaultCuirass*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_Crystalis*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_GlovesOfHaste*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_MoonShard*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_StonehallCloak*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_SkadiOLD*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_SheepStick*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_RefresherOrb*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_Vanguard*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_Desolator*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_MaelstromOld*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_Butterfly*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_Hand_Of_Midas*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_StonehallPike*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_CraniumBasher*>(pObj)->PopulateIntrinsicModifierKV(pKV);
    reinterpret_cast<CDAC_Item_Skadi*>(pObj)->PopulateIntrinsicModifierKV(pKV);
}
