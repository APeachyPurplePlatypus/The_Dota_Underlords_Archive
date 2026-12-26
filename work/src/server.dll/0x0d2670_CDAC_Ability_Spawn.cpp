// src: RTTI + schema (`work/schemas/server.dll.json`, `CDAC_Ability::Spawn` / `CDAC_Item::Spawn`
//            special-value loaders, leaders server.dll @ 0x0d2670 [541 B, CDAC_TemplarAssassin_Refraction],
//            0x0d4eb0 [638 B, CDAC_Ability_Enchantress_NaturesAttendants], 0x2355f0 [638 B, CDAC_Item_ChainMail],
//            0x230a10 [541 B, CDAC_Item_BladeMail], 0x288b60 [1464 B, CDAC_Item_ShivasGuard], etc.)
// Reconstructed authentic Source 2 entity/ability/item class hierarchy from `work/schemas/server.dll.json`
// (`CEntityInstance` 0x38 -> `CBaseEntity` 0x440 -> `CDAC_Ability` 0x538 -> `CDAC_Item` 0x578) with
// KV3 ability-special loader (`MurmurHash2` seed 0x31415926 + `RegisterStringToken` + `KeyValues3::FindMember`).

#include <stddef.h>
#include <stdint.h>

class CEntityKeyValues;
class CEntityIdentity;
class CBodyComponent;
class CScriptComponent;
class CGameSceneNode;
class CCollisionProperty;
class CAbilityData;
class CDAC_Buff;
class KeyValues3;

extern bool g_bRegisterStringTokens;
uint32_t MurmurHash2(const char* pszKey, uint32_t nSeed);
extern "C" __declspec(dllimport) void RegisterStringToken(
    uint32_t nHash, const char* pszString, void* pReserved, bool bRegister);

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
    CNetworkedQuantizedFloat m_vecX; // +0x18
    CNetworkedQuantizedFloat m_vecY; // +0x30
    CNetworkedQuantizedFloat m_vecZ; // +0x48
};
static_assert(sizeof(CNetworkVelocityVector) == 0x60, "CNetworkVelocityVector");

struct CEntityIOOutput {
    void* m_pVTable;
    void* m_pActionList;
    void* m_pOwner;
    uint64_t m_ValueData;  // +0x18 CVariant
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
    int32_t m_nTransmitStateOwnedCounter; // +0x12c (schema)
    uint32_t m_nTransmitGroup;
    uint32_t m_nTransmitCheckCount;
    uint32_t m_nTransmitLayer;
    uint32_t m_nTransmitStateMask;
};
static_assert(offsetof(CNetworkTransmitComponent, m_nTransmitStateOwnedCounter) == 0x12c, "m_nTransmitStateOwnedCounter");
static_assert(sizeof(CNetworkTransmitComponent) == 0x140, "CNetworkTransmitComponent");

template <typename T>
struct CUtlVector {
    int32_t m_Size;
    T* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
};
static_assert(sizeof(CUtlVector<int>) == 0x18, "CUtlVector");

struct CKV3MemberName {
    uint32_t m_nHash;
    const char* m_pszName;
};

class KeyValues3 {
public:
    const KeyValues3* FindMember(const CKV3MemberName& name, int32_t* pOutIndex) const;
};

// src: work/include/source2/dac_kv3_special_loaders.h (server.dll 0x20f210 / 0x20f080)
void LoadKV3IntVector(CUtlVector<int32_t>& out, const KeyValues3* pKV);
void LoadKV3FloatVector(CUtlVector<float>& out, const KeyValues3* pKV);

class IHandleEntity {
public:
    virtual ~IHandleEntity() = 0;
};
static_assert(sizeof(IHandleEntity) == 0x08, "IHandleEntity");

class CEntityInstance : public IHandleEntity {
public:
    CUtlSymbolLarge m_iszPrivateVScripts; // +0x008
    CEntityIdentity* m_pEntity;           // +0x010
    void* m_pEntityComponentList;         // +0x018
    uint32_t m_worldGroupId;              // +0x020
    uint32_t m_nEntityFlags;              // +0x024
    void* m_pWorldGroup;                  // +0x028
    CScriptComponent* m_CScriptComponent; // +0x030
};
static_assert(sizeof(CEntityInstance) == 0x38, "CEntityInstance");

class CGameEntity : public CEntityInstance {};
static_assert(sizeof(CGameEntity) == 0x38, "CGameEntity");

class CBaseEntity : public CGameEntity {
public:
    CBodyComponent* m_CBodyComponent;                       // +0x038
    CNetworkTransmitComponent m_NetworkTransmitComponent;   // +0x040
    CUtlVector<void*> m_aThinkFunctions;                    // +0x180
    int32_t m_iCurrentThinkContext;                         // +0x198
    int32_t m_nLastThinkTick;                               // +0x19c
    CGameSceneNode* m_pGameSceneNode;                       // +0x1a0
    bool m_isSteadyState;                                   // +0x1a8
    uint8_t m_nSteadyStateFlags;
    uint16_t m_nSteadyStateSeq;
    uint32_t m_nSteadyStateTick;
    float m_lastNetworkChange;                              // +0x1b0
    uint32_t m_nNetworkChangeSeq;
    void* m_pNetworkChangeList;                             // +0x1b8
    CUtlVector<void*> m_ResponseContexts;                   // +0x1c0
    CUtlSymbolLarge m_iszResponseContext;                   // +0x1d8
    CUtlVector<void*> m_vecEntityListeners;                 // +0x1e0
    void* m_pResponseSystem;                                // +0x1f8
    int32_t m_iHealth;                                      // +0x200
    int32_t m_iMaxHealth;                                   // +0x204
    uint8_t m_lifeState;                                    // +0x208
    uint8_t m_takedamage;                                   // +0x209
    bool m_bIsNPC;                                          // +0x20a
    bool m_bIsDACNPC;                                       // +0x20b
    uint8_t m_MoveCollide;                                  // +0x20c
    uint8_t m_MoveType;                                     // +0x20d
    uint8_t m_nWaterTouch;                                  // +0x20e
    uint8_t m_nSlimeTouch;                                  // +0x20f
    bool m_bRestoreInHierarchy;                             // +0x210
    uint8_t m_bRestoreParent;
    uint16_t m_nHierarchyFlags;
    uint32_t m_nHierarchyDepth;
    CUtlSymbolLarge m_target;                               // +0x218
    float m_flMoveDoneTime;                                 // +0x220
    CHandle m_hDamageFilter;                                // +0x224
    CUtlSymbolLarge m_iszDamageFilterName;                  // +0x228
    float m_flAnimTime;                                     // +0x230
    float m_flSimulationTime;                               // +0x234
    float m_flCreateTime;                                   // +0x238
    bool m_bClientSideRagdoll;                              // +0x23c
    uint8_t m_ubInterpolationFrame;                         // +0x23d
    uint8_t m_PreStasisMoveType;                            // +0x23e
    uint8_t m_iTeamNum;                                     // +0x23f
    CUtlSymbolLarge m_iGlobalname;                          // +0x240
    int32_t m_iSentToClients;                               // +0x248
    float m_flSpeed;                                        // +0x24c
    uint32_t m_iHammerID;                                   // +0x250
    uint32_t m_spawnflags;                                  // +0x254
    int32_t m_nNextThinkTick;                               // +0x258
    int32_t m_nSimulationTick;                              // +0x25c
    CEntityIOOutput m_OnKilled;                             // +0x260
    uint32_t m_fFlags;                                      // +0x288
    Vector m_vecAbsVelocity;                                // +0x28c
    CNetworkVelocityVector m_vecVelocity;                   // +0x298
    void* m_pVelocityParent;                                // +0x2f8
    Vector m_vecBaseVelocity;                               // +0x300
    int32_t m_nPushEnumCount;                               // +0x30c
    CCollisionProperty* m_pCollision;                       // +0x310
    CHandle m_hEffectEntity;                                // +0x318
    CHandle m_hOwnerEntity;                                 // +0x31c
    uint32_t m_fEffects;                                    // +0x320
    CHandle m_hGroundEntity;                                // +0x324
    float m_flFriction;                                     // +0x328
    float m_flElasticity;                                   // +0x32c
    uint8_t m_Gender;                                       // +0x330
    uint8_t m_nWaterLevel;                                  // +0x331
    bool m_bSimulatedEveryTick;                             // +0x332
    bool m_bAnimatedEveryTick;                              // +0x333
    uint8_t m_nMinCPULevel;                                 // +0x334
    uint8_t m_nMaxCPULevel;                                 // +0x335
    uint8_t m_nMinGPULevel;                                 // +0x336
    uint8_t m_nMaxGPULevel;                                 // +0x337
    uint8_t m_iTextureFrameIndex;                           // +0x338
    bool m_bSessionPersister;                               // +0x339
    bool m_bDisableLowViolence;                             // +0x33a
    uint8_t m_nWaterType;                                   // +0x33b
    uint32_t m_iEFlags;                                     // +0x33c
    CUtlVector<void*> m_DamageModifiers;                    // +0x340
    CUtlVector<void*> m_DamageModifierRefs;                 // +0x358
    CEntityIOOutput m_OnUser1;                              // +0x370
    CEntityIOOutput m_OnUser2;                              // +0x398
    CEntityIOOutput m_OnUser3;                              // +0x3c0
    CEntityIOOutput m_OnUser4;                              // +0x3e8
    int32_t m_iInitialTeamNum;                              // +0x410
    float m_flNavIgnoreUntilTime;                           // +0x414
    Vector m_vecAngVelocity;                                // +0x418
    float m_flGroundChangeTime;                             // +0x424
    float m_flGravity;                                      // +0x428
    bool m_bNetworkQuantizeOriginAndAngles;                 // +0x42c
    bool m_bLagCompensate;                                  // +0x42d
    uint16_t m_nLagCompensateFlags;
    float m_flOverriddenFriction;                           // +0x430
    CHandle m_pBlocker;                                     // +0x434
    float m_flLocalTime;                                    // +0x438
    float m_flVPhysicsUpdateLocalTime;                      // +0x43c
};
static_assert(offsetof(CBaseEntity, m_iHealth) == 0x200, "m_iHealth");
static_assert(offsetof(CBaseEntity, m_OnKilled) == 0x260, "m_OnKilled");
static_assert(offsetof(CBaseEntity, m_hOwnerEntity) == 0x31c, "m_hOwnerEntity");
static_assert(offsetof(CBaseEntity, m_OnUser1) == 0x370, "m_OnUser1");
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity");

class CDAC_Ability : public CBaseEntity {
public:
    int32_t m_iAbilityIndex;                 // +0x440
    bool m_bHidden;                          // +0x444
    bool m_bActivated;                       // +0x445
    bool m_bToggleState;                     // +0x446
    bool m_bRefCountsModifiers;              // +0x447
    int32_t m_iModifierRefCount;             // +0x448
    bool m_bIsEnabled;                       // +0x44c
    uint8_t m_bEnabledFlags;
    uint16_t m_nAbilityStateFlags;
    float m_fCooldown;                       // +0x450
    int32_t m_iCastRange;                    // +0x454
    float m_flCooldownLength;                // +0x458
    int32_t m_iManaCost;                     // +0x45c
    float m_flOverrideCastPoint;             // +0x460
    bool m_bAutoCastState;                   // +0x464
    uint8_t m_bAutoCastPending;
    uint16_t m_nCastFlags;
    float m_flCastStartTime;                 // +0x468
    bool m_bInIndefiniteCooldown;            // +0x46c
    bool m_bFrozenCooldown;                  // +0x46d
    uint16_t m_nCooldownFlags;
    int32_t m_nCastTimes;                    // +0x470
    bool m_bIsStolen;                        // +0x474
    uint8_t m_bStolenFlags;
    uint16_t m_nStolenSource;
    CAbilityData* m_pAbilityData;            // +0x478
    bool m_bInAbilityPhase;                  // +0x480
    bool m_bChanneling;                      // +0x481
    uint16_t m_nPhaseFlags;
    float m_flChannelStartTime;              // +0x484
    int32_t m_iLevel;                        // +0x488
    int32_t m_nOverrideManaCost;             // +0x48c
    CUtlVector<int32_t> m_vecBaseManaCost;   // +0x490
    CUtlVector<float> m_vecBaseCooldown;     // +0x4a8
    CUtlVector<int32_t> m_vecBaseCastRange;  // +0x4c0
    CUtlVector<float> m_vecBaseCastPoint;    // +0x4d8
    CUtlVector<void*> m_vecActiveModifiers;  // +0x4f0
    CHandle m_hCastTarget;                   // +0x508
    Vector m_vCastPosition;                  // +0x50c
    CDAC_Buff* m_pIntrinsicBuff;             // +0x518
    CUtlVector<void*> m_vecCastListeners;    // +0x520

    struct CDAC_AbilityVTable {
        void* m_aBaseSlots[262]; // slots 0..261 (+0x000..+0x828)
        KeyValues3* (*m_pfnGetAbilityKeyValues)(CDAC_Ability*); // slot 262 (+0x830)
    };

    KeyValues3* GetAbilityKeyValues() {
        const CDAC_AbilityVTable* pVTable = *reinterpret_cast<const CDAC_AbilityVTable* const*>(this);
        return pVTable->m_pfnGetAbilityKeyValues(this);
    }

    void Spawn(const CEntityKeyValues* pKV);

    inline void LoadAbilitySpecial(const char* pszKey, CUtlVector<int32_t>& out) {
        KeyValues3* pKV = GetAbilityKeyValues();
        if (pKV) {
            uint32_t nHash = MurmurHash2(pszKey, 0x31415926u);
            if (g_bRegisterStringTokens) {
                RegisterStringToken(nHash, pszKey, nullptr, true);
            }
            int32_t nFoundIndex = -1;
            CKV3MemberName key;
            key.m_nHash = nHash;
            key.m_pszName = pszKey;
            const KeyValues3* pMember = pKV->FindMember(key, &nFoundIndex);
            if (pMember) {
                LoadKV3IntVector(out, pMember);
            }
        }
    }

    // float special values (rf1 2026-11-29): the shipped Spawn bodies call server.dll 0x20f080 for these keys
    inline void LoadAbilitySpecial(const char* pszKey, CUtlVector<float>& out) {
        KeyValues3* pKV = GetAbilityKeyValues();
        if (pKV) {
            uint32_t nHash = MurmurHash2(pszKey, 0x31415926u);
            if (g_bRegisterStringTokens) {
                RegisterStringToken(nHash, pszKey, nullptr, true);
            }
            int32_t nFoundIndex = -1;
            CKV3MemberName key;
            key.m_nHash = nHash;
            key.m_pszName = pszKey;
            const KeyValues3* pMember = pKV->FindMember(key, &nFoundIndex);
            if (pMember) {
                LoadKV3FloatVector(out, pMember);
            }
        }
    }
};
static_assert(offsetof(CDAC_Ability, m_pAbilityData) == 0x478, "m_pAbilityData");
static_assert(offsetof(CDAC_Ability, m_iLevel) == 0x488, "m_iLevel");
static_assert(offsetof(CDAC_Ability, m_hCastTarget) == 0x508, "m_hCastTarget");
static_assert(offsetof(CDAC_Ability, m_pIntrinsicBuff) == 0x518, "m_pIntrinsicBuff");
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability");

class CDAC_Item : public CDAC_Ability {
public:
    int32_t m_nItemSlot;                 // +0x538
    int32_t m_nTeamNumber;               // +0x53c (schema)
    CUtlVector<float> m_vecCooldown;   // +0x540
    CUtlVector<int32_t> m_vecRadius;     // +0x558
    void* m_pItemDefinition;             // +0x570

    void Spawn(const CEntityKeyValues* pKV);
};
static_assert(offsetof(CDAC_Item, m_nTeamNumber) == 0x53c, "m_nTeamNumber");
static_assert(offsetof(CDAC_Item, m_vecCooldown) == 0x540, "m_vecCooldown");
static_assert(offsetof(CDAC_Item, m_vecRadius) == 0x558, "m_vecRadius");
static_assert(sizeof(CDAC_Item) == 0x578, "CDAC_Item");

class CDAC_Ability_Enchantress_NaturesAttendants : public CDAC_Ability {
public:
    CUtlVector<float> m_heal_interval_0; // +0x538
    CUtlVector<float> m_heal_1; // +0x550
    CUtlVector<int32_t> m_radius_2; // +0x568
    CUtlVector<float> m_duration_3; // +0x580
    CUtlVector<int32_t> m_wisp_count_4; // +0x598

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("heal_interval", m_heal_interval_0);
        LoadAbilitySpecial("heal", m_heal_1);
        LoadAbilitySpecial("radius", m_radius_2);
        LoadAbilitySpecial("duration", m_duration_3);
        LoadAbilitySpecial("wisp_count", m_wisp_count_4);
    }
};
static_assert(offsetof(CDAC_Ability_Enchantress_NaturesAttendants, m_heal_interval_0) == 0x538, "CDAC_Ability_Enchantress_NaturesAttendants offset");

class CDAC_TemplarAssassin_Refraction : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_instances_0; // +0x538
    CUtlVector<int32_t> m_bonus_damage_1; // +0x550
    CUtlVector<int32_t> m_damage_threshold_2; // +0x568
    CUtlVector<float> m_duration_3; // +0x580

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("instances", m_instances_0);
        LoadAbilitySpecial("bonus_damage", m_bonus_damage_1);
        LoadAbilitySpecial("damage_threshold", m_damage_threshold_2);
        LoadAbilitySpecial("duration", m_duration_3);
    }
};
static_assert(offsetof(CDAC_TemplarAssassin_Refraction, m_instances_0) == 0x538, "CDAC_TemplarAssassin_Refraction offset");

class CDAC_Ability_Sniper_Assassinate : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_damage_0; // +0x538
    CUtlVector<int32_t> m_radius_1; // +0x550
    CUtlVector<int32_t> m_projectile_speed_2; // +0x568
    CUtlVector<int32_t> m_tooltip_range_3; // +0x580
    CUtlVector<float> m_total_cast_time_tooltip_4; // +0x598
    CUtlVector<int32_t> m_crit_bonus_5; // +0x5b0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("damage", m_damage_0);
        LoadAbilitySpecial("radius", m_radius_1);
        LoadAbilitySpecial("projectile_speed", m_projectile_speed_2);
        LoadAbilitySpecial("tooltip_range", m_tooltip_range_3);
        LoadAbilitySpecial("total_cast_time_tooltip", m_total_cast_time_tooltip_4);
        LoadAbilitySpecial("crit_bonus", m_crit_bonus_5);
    }
};
static_assert(offsetof(CDAC_Ability_Sniper_Assassinate, m_damage_0) == 0x538, "CDAC_Ability_Sniper_Assassinate offset");

class CDAC_Item_ChainMail : public CDAC_Item {
public:
    CUtlVector<int32_t> m_bonus_armor_0; // +0x578
    CUtlVector<int32_t> m_defensive_bonus_armor_1; // +0x590
    CUtlVector<int32_t> m_offensive_damage_return_2; // +0x5a8
    CUtlVector<int32_t> m_support_aoe_armor_3; // +0x5c0
    CUtlVector<int32_t> m_support_aoe_radius_4; // +0x5d8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("bonus_armor", m_bonus_armor_0);
        LoadAbilitySpecial("defensive_bonus_armor", m_defensive_bonus_armor_1);
        LoadAbilitySpecial("offensive_damage_return", m_offensive_damage_return_2);
        LoadAbilitySpecial("support_aoe_armor", m_support_aoe_armor_3);
        LoadAbilitySpecial("support_aoe_radius", m_support_aoe_radius_4);
    }
};
static_assert(offsetof(CDAC_Item_ChainMail, m_bonus_armor_0) == 0x578, "CDAC_Item_ChainMail offset");

class CDAC_Item_BladeMail : public CDAC_Item {
public:
    CUtlVector<int32_t> m_bonus_armor_0; // +0x578
    CUtlVector<int32_t> m_damage_taken_reflect_percentage_1; // +0x590
    CUtlVector<int32_t> m_offensive_damage_taken_reflect_percentage_2; // +0x5a8
    CUtlVector<int32_t> m_support_percentage_reflected_aoe_3; // +0x5c0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("bonus_armor", m_bonus_armor_0);
        LoadAbilitySpecial("damage_taken_reflect_percentage", m_damage_taken_reflect_percentage_1);
        LoadAbilitySpecial("offensive_damage_taken_reflect_percentage", m_offensive_damage_taken_reflect_percentage_2);
        LoadAbilitySpecial("support_percentage_reflected_aoe", m_support_percentage_reflected_aoe_3);
    }
};
static_assert(offsetof(CDAC_Item_BladeMail, m_bonus_armor_0) == 0x578, "CDAC_Item_BladeMail offset");

class CDAC_Item_MaelstromOld : public CDAC_Item {
public:
    CUtlVector<int32_t> m_bolt_chance_percentage_0; // +0x578
    CUtlVector<int32_t> m_bolt_damage_1; // +0x590
    CUtlVector<int32_t> m_bolt_targets_2; // +0x5a8
    CUtlVector<int32_t> m_bolt_search_radius_3; // +0x5c0
    CUtlVector<float> m_chain_delay_time_4; // +0x5d8
    CUtlVector<float> m_chain_cooldown_5; // +0x5f0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("bolt_chance_percentage", m_bolt_chance_percentage_0);
        LoadAbilitySpecial("bolt_damage", m_bolt_damage_1);
        LoadAbilitySpecial("bolt_targets", m_bolt_targets_2);
        LoadAbilitySpecial("bolt_search_radius", m_bolt_search_radius_3);
        LoadAbilitySpecial("chain_delay_time", m_chain_delay_time_4);
        LoadAbilitySpecial("chain_cooldown", m_chain_cooldown_5);
    }
};
static_assert(offsetof(CDAC_Item_MaelstromOld, m_bolt_chance_percentage_0) == 0x578, "CDAC_Item_MaelstromOld offset");

class CDAC_Item_Butterfly : public CDAC_Item {
public:
    CUtlVector<int32_t> m_attack_damage_0; // +0x578
    CUtlVector<int32_t> m_attack_speed_1; // +0x590
    CUtlVector<int32_t> m_evasion_2; // +0x5a8
    CUtlVector<int32_t> m_offensive_attack_damage_3; // +0x5c0
    CUtlVector<int32_t> m_offensive_attack_speed_4; // +0x5d8
    CUtlVector<int32_t> m_defensive_evasion_5; // +0x5f0
    CUtlVector<int32_t> m_support_mana_gain_on_evade_6; // +0x608

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("attack_damage", m_attack_damage_0);
        LoadAbilitySpecial("attack_speed", m_attack_speed_1);
        LoadAbilitySpecial("evasion", m_evasion_2);
        LoadAbilitySpecial("offensive_attack_damage", m_offensive_attack_damage_3);
        LoadAbilitySpecial("offensive_attack_speed", m_offensive_attack_speed_4);
        LoadAbilitySpecial("defensive_evasion", m_defensive_evasion_5);
        LoadAbilitySpecial("support_mana_gain_on_evade", m_support_mana_gain_on_evade_6);
    }
};
static_assert(offsetof(CDAC_Item_Butterfly, m_attack_damage_0) == 0x578, "CDAC_Item_Butterfly offset");

class CDAC_Item_BlinkDagger : public CDAC_Item {
public:
    CUtlVector<int32_t> m_mana_gain_0; // +0x578
    CUtlVector<float> m_support_untargetability_duration_1; // +0x590
    CUtlVector<float> m_defensive_duration_2; // +0x5a8
    CUtlVector<int32_t> m_offensive_crit_dmg_3; // +0x5c0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("cooldown", m_vecCooldown);
        LoadAbilitySpecial("mana_gain", m_mana_gain_0);
        LoadAbilitySpecial("support_untargetability_duration", m_support_untargetability_duration_1);
        LoadAbilitySpecial("defensive_duration", m_defensive_duration_2);
        LoadAbilitySpecial("offensive_crit_dmg", m_offensive_crit_dmg_3);
    }
};
static_assert(offsetof(CDAC_Item_BlinkDagger, m_mana_gain_0) == 0x578, "CDAC_Item_BlinkDagger offset");

class CDAC_Item_CraniumBasher : public CDAC_Item {
public:
    CUtlVector<int32_t> m_bash_chance_0; // +0x578
    CUtlVector<float> m_bash_duration_1; // +0x590
    CUtlVector<int32_t> m_attack_damage_2; // +0x5a8
    CUtlVector<int32_t> m_bonus_chance_damage_3; // +0x5c0
    CUtlVector<int32_t> m_offensive_damage_4; // +0x5d8
    CUtlVector<int32_t> m_defensive_damage_reduction_5; // +0x5f0
    CUtlVector<float> m_defensive_duration_6; // +0x608

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("cooldown", m_vecCooldown);
        LoadAbilitySpecial("bash_chance", m_bash_chance_0);
        LoadAbilitySpecial("bash_duration", m_bash_duration_1);
        LoadAbilitySpecial("attack_damage", m_attack_damage_2);
        LoadAbilitySpecial("bonus_chance_damage", m_bonus_chance_damage_3);
        LoadAbilitySpecial("offensive_damage", m_offensive_damage_4);
        LoadAbilitySpecial("defensive_damage_reduction", m_defensive_damage_reduction_5);
        LoadAbilitySpecial("defensive_duration", m_defensive_duration_6);
    }
};
static_assert(offsetof(CDAC_Item_CraniumBasher, m_bash_chance_0) == 0x578, "CDAC_Item_CraniumBasher offset");

class CDAC_Item_Armlet : public CDAC_Item {
public:
    CUtlVector<int32_t> m_attack_damage_0; // +0x578
    CUtlVector<int32_t> m_armor_1; // +0x590
    CUtlVector<int32_t> m_health_loss_per_second_2; // +0x5a8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("attack_damage", m_attack_damage_0);
        LoadAbilitySpecial("armor", m_armor_1);
        LoadAbilitySpecial("health_loss_per_second", m_health_loss_per_second_2);
    }
};
static_assert(offsetof(CDAC_Item_Armlet, m_attack_damage_0) == 0x578, "CDAC_Item_Armlet offset");

class CDAC_Ability_NaturesProphet_WrathOfNature : public CDAC_Ability {
public:
    uint64_t m_SoundEventGuid; // +0x538
    CUtlVector<int32_t> m_jump_range_0; // +0x540
    CUtlVector<int32_t> m_jumps_1; // +0x558
    CUtlVector<int32_t> m_damage_2; // +0x570
    CUtlVector<int32_t> m_increase_pct_3; // +0x588
    CUtlVector<float> m_delay_4; // +0x5a0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("jump_range", m_jump_range_0);
        LoadAbilitySpecial("jumps", m_jumps_1);
        LoadAbilitySpecial("damage", m_damage_2);
        LoadAbilitySpecial("increase_pct", m_increase_pct_3);
        LoadAbilitySpecial("delay", m_delay_4);
    }
};
static_assert(offsetof(CDAC_Ability_NaturesProphet_WrathOfNature, m_jump_range_0) == 0x540, "CDAC_Ability_NaturesProphet_WrathOfNature offset");

class CDAC_Item_ManaSponge : public CDAC_Item {
public:
    CUtlVector<int32_t> m_damage_taken_mana_gain_0; // +0x578
    CUtlVector<float> m_debuff_resist_1; // +0x590

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("damage_taken_mana_gain", m_damage_taken_mana_gain_0);
        LoadAbilitySpecial("debuff_resist", m_debuff_resist_1);
    }
};
static_assert(offsetof(CDAC_Item_ManaSponge, m_damage_taken_mana_gain_0) == 0x578, "CDAC_Item_ManaSponge offset");

class CDAC_Ability_Medusa_StoneGaze : public CDAC_Ability {
public:
    CUtlVector<float> m_duration_0; // +0x538
    CUtlVector<float> m_stone_duration_1; // +0x550
    CUtlVector<float> m_face_duration_2; // +0x568
    CUtlVector<float> m_slow_3; // +0x580
    CUtlVector<float> m_vision_cone_4; // +0x598
    CUtlVector<float> m_bonus_physical_damage_5; // +0x5b0
    CUtlVector<int32_t> m_radius_6; // +0x5c8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("duration", m_duration_0);
        LoadAbilitySpecial("stone_duration", m_stone_duration_1);
        LoadAbilitySpecial("face_duration", m_face_duration_2);
        LoadAbilitySpecial("slow", m_slow_3);
        LoadAbilitySpecial("vision_cone", m_vision_cone_4);
        LoadAbilitySpecial("bonus_physical_damage", m_bonus_physical_damage_5);
        LoadAbilitySpecial("radius", m_radius_6);
    }
};
static_assert(offsetof(CDAC_Ability_Medusa_StoneGaze, m_duration_0) == 0x538, "CDAC_Ability_Medusa_StoneGaze offset");

class CDAC_Ability_Windrunner_Powershot : public CDAC_Ability {
public:
    int32_t m_iProjectile; // +0x538
    int32_t m_nFXIndex; // +0x53c
    int32_t m_flPower; // +0x540
    int32_t m_flChannelingPower; // +0x544
    CUtlVector<int32_t> m_powershot_damage_0; // +0x548
    CUtlVector<int32_t> m_arrow_width_1; // +0x560
    CUtlVector<int32_t> m_arrow_range_2; // +0x578
    CUtlVector<float> m_arrow_speed_3; // +0x590
    CUtlVector<float> m_damage_reduction_4; // +0x5a8
    CUtlVector<int32_t> m_evasion_5; // +0x5c0
    CUtlVector<float> m_evasion_duration_6; // +0x5d8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("powershot_damage", m_powershot_damage_0);
        LoadAbilitySpecial("damage_reduction", m_damage_reduction_4);
        LoadAbilitySpecial("arrow_width", m_arrow_width_1);
        LoadAbilitySpecial("arrow_range", m_arrow_range_2);
        LoadAbilitySpecial("arrow_speed", m_arrow_speed_3);
        LoadAbilitySpecial("evasion", m_evasion_5);
        LoadAbilitySpecial("evasion_duration", m_evasion_duration_6);
    }
};
static_assert(offsetof(CDAC_Ability_Windrunner_Powershot, m_powershot_damage_0) == 0x548, "CDAC_Ability_Windrunner_Powershot offset");

class CDAC_Item_AeonDisk : public CDAC_Item {
public:
    CUtlVector<int32_t> m_health_trigger_percentage_0; // +0x578
    CUtlVector<int32_t> m_health_bonus_1; // +0x590
    CUtlVector<float> m_invuln_duration_2; // +0x5a8
    CUtlVector<float> m_defensive_invuln_duration_3; // +0x5c0
    CUtlVector<int32_t> m_support_explosive_radius_4; // +0x5d8
    CUtlVector<int32_t> m_max_damage_5; // +0x5f0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("cooldown", m_vecCooldown);
        LoadAbilitySpecial("health_trigger_percentage", m_health_trigger_percentage_0);
        LoadAbilitySpecial("health_bonus", m_health_bonus_1);
        LoadAbilitySpecial("invuln_duration", m_invuln_duration_2);
        LoadAbilitySpecial("defensive_invuln_duration", m_defensive_invuln_duration_3);
        LoadAbilitySpecial("support_explosive_radius", m_support_explosive_radius_4);
        LoadAbilitySpecial("max_damage", m_max_damage_5);
    }
};
static_assert(offsetof(CDAC_Item_AeonDisk, m_health_trigger_percentage_0) == 0x578, "CDAC_Item_AeonDisk offset");

class CDAC_Item_PipeOLD : public CDAC_Item {
public:
    CUtlVector<int32_t> m_barrier_radius_0; // +0x578
    CUtlVector<int32_t> m_barrier_amount_1; // +0x590
    CUtlVector<float> m_barrier_duration_2; // +0x5a8
    CUtlVector<int32_t> m_mana_trigger_percentage_3; // +0x5c0
    CUtlVector<int32_t> m_bonus_magical_resistance_4; // +0x5d8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("barrier_radius", m_barrier_radius_0);
        LoadAbilitySpecial("barrier_amount", m_barrier_amount_1);
        LoadAbilitySpecial("barrier_duration", m_barrier_duration_2);
        LoadAbilitySpecial("mana_trigger_percentage", m_mana_trigger_percentage_3);
        LoadAbilitySpecial("bonus_magical_resistance", m_bonus_magical_resistance_4);
        LoadAbilitySpecial("cooldown", m_vecCooldown);
    }
};
static_assert(offsetof(CDAC_Item_PipeOLD, m_barrier_radius_0) == 0x578, "CDAC_Item_PipeOLD offset");

class CDAC_Item_ShivasGuard : public CDAC_Item {
public:
    CUtlVector<int32_t> m_bonus_armor_0; // +0x578
    CUtlVector<int32_t> m_blast_speed_1; // +0x590
    CUtlVector<int32_t> m_blast_radius_2; // +0x5a8
    CUtlVector<int32_t> m_blast_damage_3; // +0x5c0
    CUtlVector<int32_t> m_blast_debuff_move_speed_4; // +0x5d8
    CUtlVector<int32_t> m_blast_debuff_attack_speed_5; // +0x5f0
    CUtlVector<float> m_blast_debuff_duration_6; // +0x608
    CUtlVector<int32_t> m_offensive_bonus_damage_7; // +0x620
    CUtlVector<float> m_defensive_debuff_duration_8; // +0x638
    CUtlVector<int32_t> m_support_armor_buff_9; // +0x650
    CUtlVector<float> m_support_buff_duration_10; // +0x668

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("cooldown", m_vecCooldown);
        LoadAbilitySpecial("bonus_armor", m_bonus_armor_0);
        LoadAbilitySpecial("blast_speed", m_blast_speed_1);
        LoadAbilitySpecial("blast_radius", m_blast_radius_2);
        LoadAbilitySpecial("blast_damage", m_blast_damage_3);
        LoadAbilitySpecial("blast_debuff_move_speed", m_blast_debuff_move_speed_4);
        LoadAbilitySpecial("blast_debuff_attack_speed", m_blast_debuff_attack_speed_5);
        LoadAbilitySpecial("blast_debuff_duration", m_blast_debuff_duration_6);
        LoadAbilitySpecial("offensive_bonus_damage", m_offensive_bonus_damage_7);
        LoadAbilitySpecial("defensive_debuff_duration", m_defensive_debuff_duration_8);
        LoadAbilitySpecial("support_armor_buff", m_support_armor_buff_9);
        LoadAbilitySpecial("support_buff_duration", m_support_buff_duration_10);
    }
};
static_assert(offsetof(CDAC_Item_ShivasGuard, m_bonus_armor_0) == 0x578, "CDAC_Item_ShivasGuard offset");

class CDAC_Ability_DeathProphet_Exorcism : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_radius_0; // +0x538
    CUtlVector<int32_t> m_max_radius_1; // +0x550
    CUtlVector<int32_t> m_number_2; // +0x568
    CUtlVector<int32_t> m_UnusedSpecial_3; // +0x580
    CUtlVector<int32_t> m_damage_4; // +0x598
    CUtlVector<int32_t> m_heal_percent_5; // +0x5b0
    CUtlVector<int32_t> m_spirit_unit_id_6; // +0x5c8
    CUtlVector<float> m_duration_7; // +0x5e0
    CUtlVector<float> m_spirit_duration_8; // +0x5f8
    CUtlVector<float> m_spawn_rate_9; // +0x610
    CUtlVector<float> m_pull_amount_10; // +0x628
    CUtlVector<int32_t> m_speed_11; // +0x640
    CUtlVector<int32_t> m_hit_target_radius_12; // +0x658

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("damage", m_damage_4);
        LoadAbilitySpecial("heal_percent", m_heal_percent_5);
        LoadAbilitySpecial("max_radius", m_max_radius_1);
        LoadAbilitySpecial("radius", m_radius_0);
        LoadAbilitySpecial("number", m_number_2);
        LoadAbilitySpecial("speed", m_speed_11);
        LoadAbilitySpecial("duration", m_duration_7);
        LoadAbilitySpecial("spirit_duration", m_spirit_duration_8);
        LoadAbilitySpecial("spawn_rate", m_spawn_rate_9);
        LoadAbilitySpecial("pull_amount", m_pull_amount_10);
        LoadAbilitySpecial("hit_target_radius", m_hit_target_radius_12);
        LoadAbilitySpecial("spirit_unit_id", m_spirit_unit_id_6);
    }
};
static_assert(offsetof(CDAC_Ability_DeathProphet_Exorcism, m_radius_0) == 0x538, "CDAC_Ability_DeathProphet_Exorcism offset");

class CDAC_Ability_Spectre_SpectralDagger : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_damage_0; // +0x538
    CUtlVector<int32_t> m_move_slow_pct_1; // +0x550
    CUtlVector<int32_t> m_attack_slow_2; // +0x568
    CUtlVector<float> m_slow_duration_3; // +0x580
    CUtlVector<float> m_path_duration_4; // +0x598
    CUtlVector<float> m_path_tick_interval_5; // +0x5b0
    CUtlVector<int32_t> m_path_radius_6; // +0x5c8
    CUtlVector<int32_t> m_path_speed_7; // +0x5e0
    CUtlVector<int32_t> m_bonus_move_pct_8; // +0x5f8
    CUtlVector<int32_t> m_bonus_aspd_9; // +0x610
    CUtlVector<float> m_speed_duration_10; // +0x628

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("damage", m_damage_0);
        LoadAbilitySpecial("move_slow_pct", m_move_slow_pct_1);
        LoadAbilitySpecial("attack_slow", m_attack_slow_2);
        LoadAbilitySpecial("slow_duration", m_slow_duration_3);
        LoadAbilitySpecial("path_duration", m_path_duration_4);
        LoadAbilitySpecial("path_tick_interval", m_path_tick_interval_5);
        LoadAbilitySpecial("path_radius", m_path_radius_6);
        LoadAbilitySpecial("path_speed", m_path_speed_7);
        LoadAbilitySpecial("bonus_move_pct", m_bonus_move_pct_8);
        LoadAbilitySpecial("bonus_aspd", m_bonus_aspd_9);
        LoadAbilitySpecial("speed_duration", m_speed_duration_10);
    }
};
static_assert(offsetof(CDAC_Ability_Spectre_SpectralDagger, m_damage_0) == 0x538, "CDAC_Ability_Spectre_SpectralDagger offset");

class CDAC_Item_MekansmOld : public CDAC_Item {
public:
    CUtlVector<int32_t> m_heal_radius_0; // +0x578
    CUtlVector<int32_t> m_heal_amount_1; // +0x590
    CUtlVector<int32_t> m_health_trigger_percentage_2; // +0x5a8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("heal_radius", m_heal_radius_0);
        LoadAbilitySpecial("heal_amount", m_heal_amount_1);
        LoadAbilitySpecial("health_trigger_percentage", m_health_trigger_percentage_2);
        LoadAbilitySpecial("cooldown", m_vecCooldown);
        LoadAbilitySpecial("manaCost", m_vecRadius);
    }
};
static_assert(offsetof(CDAC_Item_MekansmOld, m_heal_radius_0) == 0x578, "CDAC_Item_MekansmOld offset");

class CDAC_Ability_GrannyLizard_ShotgunBlast : public CDAC_Ability {
public:
    uint64_t m_bReady; // +0x538
    CUtlVector<float> m_debuff_duration_0; // +0x540
    CUtlVector<int32_t> m_cast_range_1; // +0x558
    CUtlVector<int32_t> m_blast_range_2; // +0x570
    CUtlVector<int32_t> m_blast_damage_3; // +0x588
    CUtlVector<int32_t> m_blast_speed_4; // +0x5a0
    CUtlVector<int32_t> m_blast_width_initial_5; // +0x5b8
    CUtlVector<int32_t> m_blast_width_end_6; // +0x5d0
    CUtlVector<int32_t> m_blast_bonus_attack_speed_7; // +0x5e8
    CUtlVector<int32_t> m_shotgun_frequency_8; // +0x600
    CUtlVector<int32_t> m_blast_armor_loss_9; // +0x618

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("debuff_duration", m_debuff_duration_0);
        LoadAbilitySpecial("cast_range", m_cast_range_1);
        LoadAbilitySpecial("blast_speed", m_blast_speed_4);
        LoadAbilitySpecial("blast_range", m_blast_range_2);
        LoadAbilitySpecial("blast_damage", m_blast_damage_3);
        LoadAbilitySpecial("blast_width_initial", m_blast_width_initial_5);
        LoadAbilitySpecial("blast_width_end", m_blast_width_end_6);
        LoadAbilitySpecial("blast_bonus_attack_speed", m_blast_bonus_attack_speed_7);
        LoadAbilitySpecial("shotgun_frequency", m_shotgun_frequency_8);
        LoadAbilitySpecial("blast_armor_loss", m_blast_armor_loss_9);
    }
};
static_assert(offsetof(CDAC_Ability_GrannyLizard_ShotgunBlast, m_debuff_duration_0) == 0x540, "CDAC_Ability_GrannyLizard_ShotgunBlast offset");

class CDAC_Item_ArcaneBoots : public CDAC_Item {
public:
    CUtlVector<int32_t> m_replenish_radius_0; // +0x578
    CUtlVector<int32_t> m_replenish_amount_1; // +0x590
    CUtlVector<int32_t> m_mana_trigger_percentage_2; // +0x5a8
    CUtlVector<int32_t> m_offensive_spell_amp_3; // +0x5c0
    CUtlVector<int32_t> m_defensive_armor_4; // +0x5d8
    CUtlVector<int32_t> m_support_replenish_amount_5; // +0x5f0
    CUtlVector<float> m_offensive_duration_6; // +0x608
    CUtlVector<float> m_defensive_duration_7; // +0x620

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("replenish_radius", m_replenish_radius_0);
        LoadAbilitySpecial("replenish_amount", m_replenish_amount_1);
        LoadAbilitySpecial("mana_trigger_percentage", m_mana_trigger_percentage_2);
        LoadAbilitySpecial("cooldown", m_vecCooldown);
        LoadAbilitySpecial("manaCost", m_vecRadius);
        LoadAbilitySpecial("offensive_spell_amp", m_offensive_spell_amp_3);
        LoadAbilitySpecial("defensive_armor", m_defensive_armor_4);
        LoadAbilitySpecial("support_replenish_amount", m_support_replenish_amount_5);
        LoadAbilitySpecial("offensive_duration", m_offensive_duration_6);
        LoadAbilitySpecial("defensive_duration", m_defensive_duration_7);
    }
};
static_assert(offsetof(CDAC_Item_ArcaneBoots, m_replenish_radius_0) == 0x578, "CDAC_Item_ArcaneBoots offset");

class CDAC_Ability_Gyrocopter_Call_Down : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_slow_duration_first_0; // +0x538
    CUtlVector<int32_t> m_slow_duration_second_1; // +0x550
    CUtlVector<int32_t> m_damage_first_2; // +0x568
    CUtlVector<int32_t> m_damage_second_3; // +0x580
    CUtlVector<float> m_slow_first_4; // +0x598
    CUtlVector<float> m_slow_second_5; // +0x5b0
    CUtlVector<int32_t> m_radius_6; // +0x5c8
    CUtlVector<int32_t> m_range_scepter_7; // +0x5e0
    CUtlVector<int32_t> m_damage_second_scepter_8; // +0x5f8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("slow_first", m_slow_first_4);
        LoadAbilitySpecial("slow_second", m_slow_second_5);
        LoadAbilitySpecial("radius", m_radius_6);
        LoadAbilitySpecial("slow_duration_first", m_slow_duration_first_0);
        LoadAbilitySpecial("slow_duration_second", m_slow_duration_second_1);
        LoadAbilitySpecial("damage_first", m_damage_first_2);
        LoadAbilitySpecial("damage_second", m_damage_second_3);
        LoadAbilitySpecial("range_scepter", m_range_scepter_7);
        LoadAbilitySpecial("damage_second_scepter", m_damage_second_scepter_8);
    }
};
static_assert(offsetof(CDAC_Ability_Gyrocopter_Call_Down, m_slow_duration_first_0) == 0x538, "CDAC_Ability_Gyrocopter_Call_Down offset");

class CDAC_Ability_Kunkka_GhostShip : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_ghostship_distance_0; // +0x538
    CUtlVector<int32_t> m_ghostship_width_1; // +0x550
    CUtlVector<int32_t> m_ghostship_crash_cells_2; // +0x568
    CUtlVector<int32_t> m_movespeed_bonus_3; // +0x580
    CUtlVector<float> m_buff_duration_4; // +0x598
    CUtlVector<float> m_stun_duration_5; // +0x5b0
    CUtlVector<int32_t> m_ghostship_speed_6; // +0x5c8
    CUtlVector<float> m_ghostship_absorb_7; // +0x5e0
    CUtlVector<int32_t> m_ability_damage_8; // +0x5f8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("ghostship_distance", m_ghostship_distance_0);
        LoadAbilitySpecial("ghostship_width", m_ghostship_width_1);
        LoadAbilitySpecial("ghostship_crash_cells", m_ghostship_crash_cells_2);
        LoadAbilitySpecial("movespeed_bonus", m_movespeed_bonus_3);
        LoadAbilitySpecial("buff_duration", m_buff_duration_4);
        LoadAbilitySpecial("stun_duration", m_stun_duration_5);
        LoadAbilitySpecial("ghostship_speed", m_ghostship_speed_6);
        LoadAbilitySpecial("ghostship_absorb", m_ghostship_absorb_7);
        LoadAbilitySpecial("ability_damage", m_ability_damage_8);
    }
};
static_assert(offsetof(CDAC_Ability_Kunkka_GhostShip, m_ghostship_distance_0) == 0x538, "CDAC_Ability_Kunkka_GhostShip offset");

class CDAC_Ability_GrannyLizard_Bazooka : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_impact_radius_0; // +0x538
    CUtlVector<float> m_burn_duration_1; // +0x550
    CUtlVector<int32_t> m_projectile_count_2; // +0x568
    CUtlVector<float> m_projectile_fire_rate_3; // +0x580
    CUtlVector<int32_t> m_projectile_min_distance_4; // +0x598
    CUtlVector<int32_t> m_attack_slow_5; // +0x5b0
    CUtlVector<float> m_attack_slow_duration_6; // +0x5c8
    CUtlVector<float> m_magma_duration_7; // +0x5e0
    CUtlVector<int32_t> m_damage_8; // +0x5f8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("impact_radius", m_impact_radius_0);
        LoadAbilitySpecial("burn_duration", m_burn_duration_1);
        LoadAbilitySpecial("projectile_count", m_projectile_count_2);
        LoadAbilitySpecial("damage", m_damage_8);
        LoadAbilitySpecial("projectile_fire_rate", m_projectile_fire_rate_3);
        LoadAbilitySpecial("projectile_min_distance", m_projectile_min_distance_4);
        LoadAbilitySpecial("attack_slow", m_attack_slow_5);
        LoadAbilitySpecial("attack_slow_duration", m_attack_slow_duration_6);
        LoadAbilitySpecial("magma_duration", m_magma_duration_7);
    }
};
static_assert(offsetof(CDAC_Ability_GrannyLizard_Bazooka, m_impact_radius_0) == 0x538, "CDAC_Ability_GrannyLizard_Bazooka offset");

class CDAC_Item_Pipe : public CDAC_Item {
public:
    CUtlVector<int32_t> m_barrier_radius_0; // +0x578
    CUtlVector<int32_t> m_barrier_amount_1; // +0x590
    CUtlVector<float> m_barrier_duration_2; // +0x5a8
    CUtlVector<int32_t> m_mana_trigger_percentage_3; // +0x5c0
    CUtlVector<int32_t> m_bonus_magical_resistance_4; // +0x5d8
    CUtlVector<int32_t> m_offensive_aoe_damage_5; // +0x5f0
    CUtlVector<int32_t> m_offensive_aoe_radius_6; // +0x608
    CUtlVector<int32_t> m_defensive_barrier_amount_7; // +0x620

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("barrier_radius", m_barrier_radius_0);
        LoadAbilitySpecial("barrier_amount", m_barrier_amount_1);
        LoadAbilitySpecial("barrier_duration", m_barrier_duration_2);
        LoadAbilitySpecial("mana_trigger_percentage", m_mana_trigger_percentage_3);
        LoadAbilitySpecial("bonus_magical_resistance", m_bonus_magical_resistance_4);
        LoadAbilitySpecial("offensive_aoe_damage", m_offensive_aoe_damage_5);
        LoadAbilitySpecial("offensive_aoe_radius", m_offensive_aoe_radius_6);
        LoadAbilitySpecial("defensive_barrier_amount", m_defensive_barrier_amount_7);
        LoadAbilitySpecial("cooldown", m_vecCooldown);
    }
};
static_assert(offsetof(CDAC_Item_Pipe, m_barrier_radius_0) == 0x578, "CDAC_Item_Pipe offset");

class CDAC_Item_Skadi : public CDAC_Item {
public:
    CUtlVector<int32_t> m_health_bonus_0; // +0x578
    CUtlVector<float> m_cold_duration_melee_1; // +0x590
    CUtlVector<float> m_cold_duration_ranged_2; // +0x5a8
    CUtlVector<int32_t> m_cold_movement_speed_3; // +0x5c0
    CUtlVector<int32_t> m_cold_attack_speed_4; // +0x5d8
    CUtlVector<int32_t> m_offensive_attack_speed_steal_5; // +0x5f0
    CUtlVector<int32_t> m_defensive_cold_attack_speed_bonus_6; // +0x608
    CUtlVector<int32_t> m_support_attacks_to_disarm_7; // +0x620
    CUtlVector<int32_t> m_support_disarm_duration_8; // +0x638

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("health_bonus", m_health_bonus_0);
        LoadAbilitySpecial("cold_duration_melee", m_cold_duration_melee_1);
        LoadAbilitySpecial("cold_duration_ranged", m_cold_duration_ranged_2);
        LoadAbilitySpecial("cold_movement_speed", m_cold_movement_speed_3);
        LoadAbilitySpecial("cold_attack_speed", m_cold_attack_speed_4);
        LoadAbilitySpecial("offensive_attack_speed_steal", m_offensive_attack_speed_steal_5);
        LoadAbilitySpecial("defensive_cold_attack_speed_bonus", m_defensive_cold_attack_speed_bonus_6);
        LoadAbilitySpecial("support_attacks_to_disarm", m_support_attacks_to_disarm_7);
        LoadAbilitySpecial("support_disarm_duration", m_support_disarm_duration_8);
    }
};
static_assert(offsetof(CDAC_Item_Skadi, m_health_bonus_0) == 0x578, "CDAC_Item_Skadi offset");

class CDAC_Item_Mekansm : public CDAC_Item {
public:
    CUtlVector<int32_t> m_heal_radius_0; // +0x578
    CUtlVector<int32_t> m_heal_amount_1; // +0x590
    CUtlVector<int32_t> m_defensive_heal_amount_2; // +0x5a8
    CUtlVector<int32_t> m_offensive_aspd_3; // +0x5c0
    CUtlVector<float> m_offensive_duration_4; // +0x5d8
    CUtlVector<int32_t> m_health_trigger_percentage_5; // +0x5f0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("heal_radius", m_heal_radius_0);
        LoadAbilitySpecial("heal_amount", m_heal_amount_1);
        LoadAbilitySpecial("defensive_heal_amount", m_defensive_heal_amount_2);
        LoadAbilitySpecial("offensive_aspd", m_offensive_aspd_3);
        LoadAbilitySpecial("offensive_duration", m_offensive_duration_4);
        LoadAbilitySpecial("health_trigger_percentage", m_health_trigger_percentage_5);
        LoadAbilitySpecial("cooldown", m_vecCooldown);
        LoadAbilitySpecial("manaCost", m_vecRadius);
    }
};
static_assert(offsetof(CDAC_Item_Mekansm, m_heal_radius_0) == 0x578, "CDAC_Item_Mekansm offset");

class CDAC_Ability_Batrider_StickyNapalm : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_damage_0; // +0x538
    CUtlVector<int32_t> m_radius_1; // +0x550
    CUtlVector<float> m_duration_2; // +0x568
    CUtlVector<float> m_fire_duration_3; // +0x580
    CUtlVector<int32_t> m_movement_speed_pct_4; // +0x598
    CUtlVector<int32_t> m_turn_rate_pct_5; // +0x5b0
    CUtlVector<int32_t> m_max_stacks_6; // +0x5c8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("duration", m_duration_2);
        LoadAbilitySpecial("fire_duration", m_fire_duration_3);
        LoadAbilitySpecial("radius", m_radius_1);
        LoadAbilitySpecial("damage", m_damage_0);
        LoadAbilitySpecial("movement_speed_pct", m_movement_speed_pct_4);
        LoadAbilitySpecial("turn_rate_pct", m_turn_rate_pct_5);
        LoadAbilitySpecial("max_stacks", m_max_stacks_6);
    }
};
static_assert(offsetof(CDAC_Ability_Batrider_StickyNapalm, m_damage_0) == 0x538, "CDAC_Ability_Batrider_StickyNapalm offset");

class CDAC_Ability_Viper_ViperStrike : public CDAC_Ability {
public:
    uint64_t m_nFXIndex; // +0x538
    CUtlVector<float> m_duration_0; // +0x540
    CUtlVector<int32_t> m_damage_1; // +0x558
    CUtlVector<int32_t> m_bonus_movement_speed_2; // +0x570
    CUtlVector<int32_t> m_bonus_attack_speed_3; // +0x588
    CUtlVector<int32_t> m_projectile_speed_4; // +0x5a0
    CUtlVector<int32_t> m_max_charges_5; // +0x5b8
    CUtlVector<float> m_charge_restore_time_6; // +0x5d0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("duration", m_duration_0);
        LoadAbilitySpecial("charge_restore_time", m_charge_restore_time_6);
        LoadAbilitySpecial("damage", m_damage_1);
        LoadAbilitySpecial("bonus_movement_speed", m_bonus_movement_speed_2);
        LoadAbilitySpecial("bonus_attack_speed", m_bonus_attack_speed_3);
        LoadAbilitySpecial("projectile_speed", m_projectile_speed_4);
        LoadAbilitySpecial("max_charges", m_max_charges_5);
    }
};
static_assert(offsetof(CDAC_Ability_Viper_ViperStrike, m_duration_0) == 0x540, "CDAC_Ability_Viper_ViperStrike offset");

class CDAC_Ability_DragonKnight_BreatheFire : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_start_radius_0; // +0x538
    CUtlVector<int32_t> m_end_radius_1; // +0x550
    CUtlVector<int32_t> m_damage_2; // +0x568
    CUtlVector<int32_t> m_speed_3; // +0x580
    CUtlVector<int32_t> m_range_4; // +0x598
    CUtlVector<int32_t> m_attack_reduction_5; // +0x5b0
    CUtlVector<float> m_duration_6; // +0x5c8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("duration", m_duration_6);
        LoadAbilitySpecial("start_radius", m_start_radius_0);
        LoadAbilitySpecial("end_radius", m_end_radius_1);
        LoadAbilitySpecial("damage", m_damage_2);
        LoadAbilitySpecial("speed", m_speed_3);
        LoadAbilitySpecial("range", m_range_4);
        LoadAbilitySpecial("attack_reduction", m_attack_reduction_5);
    }
};
static_assert(offsetof(CDAC_Ability_DragonKnight_BreatheFire, m_start_radius_0) == 0x538, "CDAC_Ability_DragonKnight_BreatheFire offset");

class CDAC_Ability_Weaver_Shukuchi : public CDAC_Ability {
public:
    int32_t m_nProjectileID; // +0x538
    Vector m_vProjectileLocation; // +0x53c
    CUtlVector<void*> m_TargetedEntities; // +0x548
    uint64_t m_nNumTargetsRemaining; // +0x560
    CUtlVector<int32_t> m_speed_0; // +0x568
    CUtlVector<int32_t> m_radius_1; // +0x580
    CUtlVector<int32_t> m_damage_2; // +0x598
    CUtlVector<int32_t> m_distance_cells_3; // +0x5b0
    CUtlVector<int32_t> m_mana_per_hit_4; // +0x5c8
    CUtlVector<float> m_damage_per_burn_5; // +0x5e0
    CUtlVector<float> m_mana_break_duration_6; // +0x5f8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("speed", m_speed_0);
        LoadAbilitySpecial("damage", m_damage_2);
        LoadAbilitySpecial("radius", m_radius_1);
        LoadAbilitySpecial("distance_cells", m_distance_cells_3);
        LoadAbilitySpecial("mana_per_hit", m_mana_per_hit_4);
        LoadAbilitySpecial("damage_per_burn", m_damage_per_burn_5);
        LoadAbilitySpecial("mana_break_duration", m_mana_break_duration_6);
    }
};
static_assert(offsetof(CDAC_Ability_Weaver_Shukuchi, m_speed_0) == 0x568, "CDAC_Ability_Weaver_Shukuchi offset");

class CDAC_Item_Eul : public CDAC_Item {
public:
    CUtlVector<float> m_eul_duration_0; // +0x578
    CUtlVector<int32_t> m_mana_per_second_1; // +0x590
    CUtlVector<float> m_defensive_duration_2; // +0x5a8
    CUtlVector<float> m_support_duration_3; // +0x5c0
    CUtlVector<int32_t> m_offensive_damage_4; // +0x5d8
    CUtlVector<int32_t> m_support_aspd_slow_5; // +0x5f0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("eul_duration", m_eul_duration_0);
        LoadAbilitySpecial("mana_per_second", m_mana_per_second_1);
        LoadAbilitySpecial("defensive_duration", m_defensive_duration_2);
        LoadAbilitySpecial("support_duration", m_support_duration_3);
        LoadAbilitySpecial("offensive_damage", m_offensive_damage_4);
        LoadAbilitySpecial("support_aspd_slow", m_support_aspd_slow_5);
        LoadAbilitySpecial("cooldown", m_vecCooldown);
    }
};
static_assert(offsetof(CDAC_Item_Eul, m_eul_duration_0) == 0x578, "CDAC_Item_Eul offset");

class CDAC_Ability_WraithKing_WraithfireBlast : public CDAC_Ability {
public:
    uint64_t m_nFXIndex; // +0x538
    CUtlVector<float> m_stun_duration_0; // +0x540
    CUtlVector<float> m_damage_duration_1; // +0x558
    CUtlVector<float> m_tick_interval_2; // +0x570
    CUtlVector<int32_t> m_damage_3; // +0x588
    CUtlVector<int32_t> m_projectile_speed_4; // +0x5a0
    CUtlVector<int32_t> m_range_5; // +0x5b8
    CUtlVector<int32_t> m_fallback_range_6; // +0x5d0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("stun_duration", m_stun_duration_0);
        LoadAbilitySpecial("damage_duration", m_damage_duration_1);
        LoadAbilitySpecial("tick_interval", m_tick_interval_2);
        LoadAbilitySpecial("damage", m_damage_3);
        LoadAbilitySpecial("range", m_range_5);
        LoadAbilitySpecial("fallback_range", m_fallback_range_6);
        LoadAbilitySpecial("projectile_speed", m_projectile_speed_4);
    }
};
static_assert(offsetof(CDAC_Ability_WraithKing_WraithfireBlast, m_stun_duration_0) == 0x540, "CDAC_Ability_WraithKing_WraithfireBlast offset");

class CDAC_Ability_Lich_FrostShield : public CDAC_Ability {
public:
    CUtlVector<float> m_duration_0; // +0x538
    CUtlVector<float> m_tick_interval_1; // +0x550
    CUtlVector<int32_t> m_damage_per_second_2; // +0x568
    CUtlVector<int32_t> m_move_slow_pct_3; // +0x580
    CUtlVector<int32_t> m_attack_slow_4; // +0x598
    CUtlVector<int32_t> m_radius_5; // +0x5b0
    CUtlVector<int32_t> m_damage_resist_pct_6; // +0x5c8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("duration", m_duration_0);
        LoadAbilitySpecial("tick_interval", m_tick_interval_1);
        LoadAbilitySpecial("damage_per_second", m_damage_per_second_2);
        LoadAbilitySpecial("radius", m_radius_5);
        LoadAbilitySpecial("damage_resist_pct", m_damage_resist_pct_6);
        LoadAbilitySpecial("move_slow_pct", m_move_slow_pct_3);
        LoadAbilitySpecial("attack_slow", m_attack_slow_4);
    }
};
static_assert(offsetof(CDAC_Ability_Lich_FrostShield, m_duration_0) == 0x538, "CDAC_Ability_Lich_FrostShield offset");

class CDAC_Item_DagonOLD : public CDAC_Item {
public:
    CUtlVector<int32_t> m_ability_damage_0; // +0x578
    CUtlVector<int32_t> m_health_trigger_percentage_1; // +0x590

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("cooldown", m_vecCooldown);
        LoadAbilitySpecial("ability_damage", m_ability_damage_0);
        LoadAbilitySpecial("health_trigger_percentage", m_health_trigger_percentage_1);
    }
};
static_assert(offsetof(CDAC_Item_DagonOLD, m_ability_damage_0) == 0x578, "CDAC_Item_DagonOLD offset");

class CDAC_Ability_Slark_DarkPact : public CDAC_Ability {
public:
    CUtlVector<float> m_delay_0; // +0x538
    CUtlVector<int32_t> m_radius_1; // +0x550
    CUtlVector<int32_t> m_total_damage_2; // +0x568
    CUtlVector<int32_t> m_total_pulses_3; // +0x580
    CUtlVector<int32_t> m_self_harm_pct_4; // +0x598
    CUtlVector<float> m_pulse_interval_5; // +0x5b0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("delay", m_delay_0);
        LoadAbilitySpecial("radius", m_radius_1);
        LoadAbilitySpecial("total_damage", m_total_damage_2);
        LoadAbilitySpecial("total_pulses", m_total_pulses_3);
        LoadAbilitySpecial("pulse_interval", m_pulse_interval_5);
        LoadAbilitySpecial("self_harm_pct", m_self_harm_pct_4);
    }
};
static_assert(offsetof(CDAC_Ability_Slark_DarkPact, m_delay_0) == 0x538, "CDAC_Ability_Slark_DarkPact offset");

class CDAC_Ability_SandKing_BurrowStrike : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_distance_cells_0; // +0x538
    CUtlVector<int32_t> m_damage_1; // +0x550
    CUtlVector<int32_t> m_width_2; // +0x568
    CUtlVector<int32_t> m_speed_3; // +0x580
    CUtlVector<float> m_stun_duration_4; // +0x598
    CUtlVector<float> m_anim_time_5; // +0x5b0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("damage", m_damage_1);
        LoadAbilitySpecial("speed", m_speed_3);
        LoadAbilitySpecial("width", m_width_2);
        LoadAbilitySpecial("stun_duration", m_stun_duration_4);
        LoadAbilitySpecial("anim_time", m_anim_time_5);
        LoadAbilitySpecial("distance_cells", m_distance_cells_0);
    }
};
static_assert(offsetof(CDAC_Ability_SandKing_BurrowStrike, m_distance_cells_0) == 0x538, "CDAC_Ability_SandKing_BurrowStrike offset");

class CDAC_Ability_Shadow_Demon_Demonic_Purge : public CDAC_Ability {
public:
    CUtlVector<float> m_duration_0; // +0x538
    CUtlVector<float> m_max_slow_1; // +0x550
    CUtlVector<float> m_min_slow_2; // +0x568
    CUtlVector<int32_t> m_damage_3; // +0x580
    CUtlVector<int32_t> m_health_pct_4; // +0x598
    CUtlVector<int32_t> m_radius_5; // +0x5b0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("damage", m_damage_3);
        LoadAbilitySpecial("duration", m_duration_0);
        LoadAbilitySpecial("max_slow", m_max_slow_1);
        LoadAbilitySpecial("min_slow", m_min_slow_2);
        LoadAbilitySpecial("health_pct", m_health_pct_4);
        LoadAbilitySpecial("radius", m_radius_5);
    }
};
static_assert(offsetof(CDAC_Ability_Shadow_Demon_Demonic_Purge, m_duration_0) == 0x538, "CDAC_Ability_Shadow_Demon_Demonic_Purge offset");

class CDAC_Ability_Luna_Eclipse : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_radius_0; // +0x538
    CUtlVector<int32_t> m_beams_1; // +0x550
    CUtlVector<int32_t> m_hit_count_2; // +0x568
    CUtlVector<int32_t> m_beam_damage_3; // +0x580
    CUtlVector<float> m_beam_stun_4; // +0x598
    CUtlVector<float> m_beam_interval_5; // +0x5b0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("radius", m_radius_0);
        LoadAbilitySpecial("beams", m_beams_1);
        LoadAbilitySpecial("beam_damage", m_beam_damage_3);
        LoadAbilitySpecial("hit_count", m_hit_count_2);
        LoadAbilitySpecial("beam_stun", m_beam_stun_4);
        LoadAbilitySpecial("beam_interval", m_beam_interval_5);
    }
};
static_assert(offsetof(CDAC_Ability_Luna_Eclipse, m_radius_0) == 0x538, "CDAC_Ability_Luna_Eclipse offset");

class CDAC_Item_Aegis : public CDAC_Item {
public:
    CUtlVector<int32_t> m_ExtraSpecial_0; // +0x578
    CUtlVector<float> m_resurrect_delay_0; // +0x590
    CUtlVector<int32_t> m_resurrect_health_percent_1; // +0x5a8
    CUtlVector<int32_t> m_offensive_revenge_damage_percent_2; // +0x5c0
    CUtlVector<int32_t> m_defensive_resurrect_health_percent_3; // +0x5d8
    CUtlVector<int32_t> m_support_fear_range_4; // +0x5f0
    CUtlVector<float> m_support_fear_duration_5; // +0x608

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("resurrect_delay", m_resurrect_delay_0);
        LoadAbilitySpecial("resurrect_health_percent", m_resurrect_health_percent_1);
        LoadAbilitySpecial("offensive_revenge_damage_percent", m_offensive_revenge_damage_percent_2);
        LoadAbilitySpecial("defensive_resurrect_health_percent", m_defensive_resurrect_health_percent_3);
        LoadAbilitySpecial("support_fear_range", m_support_fear_range_4);
        LoadAbilitySpecial("support_fear_duration", m_support_fear_duration_5);
    }
};
static_assert(offsetof(CDAC_Item_Aegis, m_resurrect_delay_0) == 0x590, "CDAC_Item_Aegis offset");

class CDAC_Item_Satanic : public CDAC_Item {
public:
    CUtlVector<int32_t> m_activation_percent_0; // +0x578
    CUtlVector<int32_t> m_life_steal_percent_1; // +0x590
    CUtlVector<float> m_life_steal_duration_2; // +0x5a8
    CUtlVector<int32_t> m_offensive_bonus_damage_3; // +0x5c0
    CUtlVector<float> m_defensive_life_steal_duration_4; // +0x5d8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("life_steal_percent", m_life_steal_percent_1);
        LoadAbilitySpecial("life_steal_duration", m_life_steal_duration_2);
        LoadAbilitySpecial("cooldown", m_vecCooldown);
        LoadAbilitySpecial("offensive_bonus_damage", m_offensive_bonus_damage_3);
        LoadAbilitySpecial("activation_percent", m_activation_percent_0);
        LoadAbilitySpecial("defensive_life_steal_duration", m_defensive_life_steal_duration_4);
    }
};
static_assert(offsetof(CDAC_Item_Satanic, m_activation_percent_0) == 0x578, "CDAC_Item_Satanic offset");

class CDAC_Ability_Pangolier_ShieldCrash : public CDAC_Ability {
public:
    CUtlVector<float> m_duration_0; // +0x538
    CUtlVector<float> m_jump_duration_1; // +0x550
    CUtlVector<int32_t> m_jump_height_2; // +0x568
    CUtlVector<int32_t> m_damage_3; // +0x580
    CUtlVector<int32_t> m_reduction_pct_per_enemy_4; // +0x598
    CUtlVector<int32_t> m_radius_5; // +0x5b0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("duration", m_duration_0);
        LoadAbilitySpecial("jump_duration", m_jump_duration_1);
        LoadAbilitySpecial("damage", m_damage_3);
        LoadAbilitySpecial("radius", m_radius_5);
        LoadAbilitySpecial("reduction_pct_per_enemy", m_reduction_pct_per_enemy_4);
        LoadAbilitySpecial("jump_height", m_jump_height_2);
    }
};
static_assert(offsetof(CDAC_Ability_Pangolier_ShieldCrash, m_duration_0) == 0x538, "CDAC_Ability_Pangolier_ShieldCrash offset");

class CDAC_Ability_Spectre_3star : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_start_radius_0; // +0x538
    CUtlVector<int32_t> m_end_radius_1; // +0x550
    CUtlVector<int32_t> m_damage_2; // +0x568
    CUtlVector<int32_t> m_speed_3; // +0x580
    CUtlVector<int32_t> m_range_4; // +0x598
    CUtlVector<float> m_fire_duration_5; // +0x5b0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("fire_duration", m_fire_duration_5);
        LoadAbilitySpecial("start_radius", m_start_radius_0);
        LoadAbilitySpecial("end_radius", m_end_radius_1);
        LoadAbilitySpecial("damage", m_damage_2);
        LoadAbilitySpecial("speed", m_speed_3);
        LoadAbilitySpecial("range", m_range_4);
    }
};
static_assert(offsetof(CDAC_Ability_Spectre_3star, m_start_radius_0) == 0x538, "CDAC_Ability_Spectre_3star offset");

class CDAC_Ability_KeeperOfTheLight_Illuminate : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_radius_0; // +0x538
    CUtlVector<float> m_max_channel_time_1; // +0x550
    CUtlVector<float> m_damage_per_second_2; // +0x568
    CUtlVector<float> m_speed_3; // +0x580
    CUtlVector<int32_t> m_range_4; // +0x598

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("damage_per_second", m_damage_per_second_2);
        LoadAbilitySpecial("speed", m_speed_3);
        LoadAbilitySpecial("range", m_range_4);
        LoadAbilitySpecial("radius", m_radius_0);
        LoadAbilitySpecial("max_channel_time", m_max_channel_time_1);
    }
};
static_assert(offsetof(CDAC_Ability_KeeperOfTheLight_Illuminate, m_radius_0) == 0x538, "CDAC_Ability_KeeperOfTheLight_Illuminate offset");

class CDAC_Ability_Storm_Spirit_Ball_Lightning : public CDAC_Ability {
public:
    int32_t m_nProjectileID; // +0x538
    Vector m_vProjectileLocation; // +0x53c
    uint32_t m_hHitHero; // +0x548
    int32_t m_nAbilityState_0; // +0x54c
    uint64_t m_pAbilityState_1; // +0x550
    CUtlVector<int32_t> m_speed_0; // +0x558
    CUtlVector<int32_t> m_width_1; // +0x570
    CUtlVector<int32_t> m_damage_2; // +0x588
    CUtlVector<int32_t> m_damage_per_cell_3; // +0x5a0
    CUtlVector<int32_t> m_distance_cells_4; // +0x5b8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("damage", m_damage_2);
        LoadAbilitySpecial("damage_per_cell", m_damage_per_cell_3);
        LoadAbilitySpecial("speed", m_speed_0);
        LoadAbilitySpecial("width", m_width_1);
        LoadAbilitySpecial("distance_cells", m_distance_cells_4);
    }
};
static_assert(offsetof(CDAC_Ability_Storm_Spirit_Ball_Lightning, m_speed_0) == 0x558, "CDAC_Ability_Storm_Spirit_Ball_Lightning offset");

class CDAC_Item_StonehallCloak : public CDAC_Item {
public:
    CUtlVector<int32_t> m_hp_per_kill_kill_mult_0; // +0x578
    CUtlVector<int32_t> m_offensive_dmg_each_kill_1; // +0x590
    CUtlVector<int32_t> m_defensive_hp_per_kill_2; // +0x5a8
    CUtlVector<int32_t> m_support_kill_threshold_3; // +0x5c0
    CUtlVector<int32_t> m_support_bonus_armor_4; // +0x5d8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("hp_per_kill_kill_mult", m_hp_per_kill_kill_mult_0);
        LoadAbilitySpecial("defensive_hp_per_kill", m_defensive_hp_per_kill_2);
        LoadAbilitySpecial("offensive_dmg_each_kill", m_offensive_dmg_each_kill_1);
        LoadAbilitySpecial("support_kill_threshold", m_support_kill_threshold_3);
        LoadAbilitySpecial("support_bonus_armor", m_support_bonus_armor_4);
    }
};
static_assert(offsetof(CDAC_Item_StonehallCloak, m_hp_per_kill_kill_mult_0) == 0x578, "CDAC_Item_StonehallCloak offset");

class CDAC_Item_BlinkDaggerOld : public CDAC_Item {
public:
    CUtlVector<int32_t> m_mana_gain_0; // +0x578

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("cooldown", m_vecCooldown);
        LoadAbilitySpecial("mana_gain", m_mana_gain_0);
    }
};
static_assert(offsetof(CDAC_Item_BlinkDaggerOld, m_mana_gain_0) == 0x578, "CDAC_Item_BlinkDaggerOld offset");

class CDAC_Item_ForceStaffOld : public CDAC_Item {
public:
    CUtlVector<int32_t> m_push_length_0; // +0x578

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("push_length", m_push_length_0);
        LoadAbilitySpecial("cooldown", m_vecCooldown);
    }
};
static_assert(offsetof(CDAC_Item_ForceStaffOld, m_push_length_0) == 0x578, "CDAC_Item_ForceStaffOld offset");

class CDAC_Ability_Morphling_Waveform : public CDAC_Ability {
public:
    int32_t m_nProjectileID; // +0x538
    Vector m_vProjectileLocation; // +0x53c
    uint64_t m_hHitHero; // +0x548
    CUtlVector<int32_t> m_speed_0; // +0x550
    CUtlVector<int32_t> m_width_1; // +0x568
    CUtlVector<int32_t> m_damage_2; // +0x580
    CUtlVector<int32_t> m_distance_cells_3; // +0x598

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("damage", m_damage_2);
        LoadAbilitySpecial("speed", m_speed_0);
        LoadAbilitySpecial("width", m_width_1);
        LoadAbilitySpecial("distance_cells", m_distance_cells_3);
    }
};
static_assert(offsetof(CDAC_Ability_Morphling_Waveform, m_speed_0) == 0x550, "CDAC_Ability_Morphling_Waveform offset");

class CDAC_Ability_Tidehunter_Ravage : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_damage_0; // +0x538
    CUtlVector<int32_t> m_projectile_speed_1; // +0x550
    CUtlVector<int32_t> m_cells_2; // +0x568
    CUtlVector<float> m_duration_3; // +0x580

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("damage", m_damage_0);
        LoadAbilitySpecial("duration", m_duration_3);
        LoadAbilitySpecial("cells", m_cells_2);
        LoadAbilitySpecial("projectile_speed", m_projectile_speed_1);
    }
};
static_assert(offsetof(CDAC_Ability_Tidehunter_Ravage, m_damage_0) == 0x538, "CDAC_Ability_Tidehunter_Ravage offset");

class CDAC_Enigma_MidnightPulse : public CDAC_Ability {
public:
    CUtlVector<float> m_duration_0; // +0x538
    CUtlVector<float> m_damage_percent_1; // +0x550
    CUtlVector<int32_t> m_radius_2; // +0x568
    CUtlVector<int32_t> m_slow_percent_3; // +0x580

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("radius", m_radius_2);
        LoadAbilitySpecial("damage_percent", m_damage_percent_1);
        LoadAbilitySpecial("duration", m_duration_0);
        LoadAbilitySpecial("slow_percent", m_slow_percent_3);
    }
};
static_assert(offsetof(CDAC_Enigma_MidnightPulse, m_duration_0) == 0x538, "CDAC_Enigma_MidnightPulse offset");

class CDAC_Ability_Dazzle_ShadowWave : public CDAC_Ability {
public:
    int32_t m_iCurJumpCount; // +0x538
    Vector m_vCurTargetLoc; // +0x53c
    CUtlVector<void*> m_hHitEntities; // +0x548
    CUtlVector<int32_t> m_bounce_radius_0; // +0x560
    CUtlVector<int32_t> m_damage_radius_1; // +0x578
    CUtlVector<int32_t> m_damage_2; // +0x590
    CUtlVector<int32_t> m_max_targets_3; // +0x5a8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Ability::Spawn(pKV);
        LoadAbilitySpecial("bounce_radius", m_bounce_radius_0);
        LoadAbilitySpecial("damage_radius", m_damage_radius_1);
        LoadAbilitySpecial("damage", m_damage_2);
        LoadAbilitySpecial("max_targets", m_max_targets_3);
    }
};
static_assert(offsetof(CDAC_Ability_Dazzle_ShadowWave, m_bounce_radius_0) == 0x560, "CDAC_Ability_Dazzle_ShadowWave offset");

class CDAC_Item_MaskOfMadness : public CDAC_Item {
public:
    CUtlVector<int32_t> m_lifesteal_percentage_0; // +0x578
    CUtlVector<int32_t> m_attack_speed_1; // +0x590
    CUtlVector<int32_t> m_defensive_lifesteal_2; // +0x5a8
    CUtlVector<int32_t> m_offensive_aspd_3; // +0x5c0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("lifesteal_percentage", m_lifesteal_percentage_0);
        LoadAbilitySpecial("attack_speed", m_attack_speed_1);
        LoadAbilitySpecial("offensive_aspd", m_offensive_aspd_3);
        LoadAbilitySpecial("defensive_lifesteal", m_defensive_lifesteal_2);
    }
};
static_assert(offsetof(CDAC_Item_MaskOfMadness, m_lifesteal_percentage_0) == 0x578, "CDAC_Item_MaskOfMadness offset");

class CDAC_Item_OctarineEssence : public CDAC_Item {
public:
    CUtlVector<int32_t> m_cooldown_percentage_0; // +0x578
    CUtlVector<int32_t> m_support_spell_lifesteal_percentage_1; // +0x590
    CUtlVector<int32_t> m_defensive_shield_amount_2; // +0x5a8
    CUtlVector<int32_t> m_offensive_cooldown_reduction_on_attack_3; // +0x5c0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("cooldown_percentage", m_cooldown_percentage_0);
        LoadAbilitySpecial("offensive_cooldown_reduction_on_attack", m_offensive_cooldown_reduction_on_attack_3);
        LoadAbilitySpecial("defensive_shield_amount", m_defensive_shield_amount_2);
        LoadAbilitySpecial("support_spell_lifesteal_percentage", m_support_spell_lifesteal_percentage_1);
    }
};
static_assert(offsetof(CDAC_Item_OctarineEssence, m_cooldown_percentage_0) == 0x578, "CDAC_Item_OctarineEssence offset");

class CDAC_Item_VitalityBooster : public CDAC_Item {
public:
    CUtlVector<int32_t> m_health_bonus_0; // +0x578
    CUtlVector<int32_t> m_defensive_health_bonus_1; // +0x590
    CUtlVector<int32_t> m_offensive_bonus_damage_2; // +0x5a8
    CUtlVector<int32_t> m_support_extra_lives_3; // +0x5c0

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("health_bonus", m_health_bonus_0);
        LoadAbilitySpecial("offensive_bonus_damage", m_offensive_bonus_damage_2);
        LoadAbilitySpecial("defensive_health_bonus", m_defensive_health_bonus_1);
        LoadAbilitySpecial("support_extra_lives", m_support_extra_lives_3);
    }
};
static_assert(offsetof(CDAC_Item_VitalityBooster, m_health_bonus_0) == 0x578, "CDAC_Item_VitalityBooster offset");

class CDAC_Item_SheepStickOLD : public CDAC_Item {
public:
    CUtlVector<float> m_sheep_duration_0; // +0x578
    CUtlVector<int32_t> m_sheep_movement_speed_1; // +0x590

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("sheep_duration", m_sheep_duration_0);
        LoadAbilitySpecial("sheep_movement_speed", m_sheep_movement_speed_1);
        LoadAbilitySpecial("cooldown", m_vecCooldown);
    }
};
static_assert(offsetof(CDAC_Item_SheepStickOLD, m_sheep_duration_0) == 0x578, "CDAC_Item_SheepStickOLD offset");

class CDAC_Item_BattleFuryOLD : public CDAC_Item {
public:
    CUtlVector<int32_t> m_cleave_damage_pct_0; // +0x578
    CUtlVector<int32_t> m_UnusedSpecial_1; // +0x590
    CUtlVector<int32_t> m_attack_damage_2; // +0x5a8

    void Spawn(const CEntityKeyValues* pKV) {
        CDAC_Item::Spawn(pKV);
        LoadAbilitySpecial("cleave_damage_pct", m_cleave_damage_pct_0);
        LoadAbilitySpecial("attack_damage", m_attack_damage_2);
    }
};
static_assert(offsetof(CDAC_Item_BattleFuryOLD, m_cleave_damage_pct_0) == 0x578, "CDAC_Item_BattleFuryOLD offset");

void InstantiateAbilitySpawnLoaders(void* pObj, const CEntityKeyValues* pKV) {
    reinterpret_cast<CDAC_Ability_Enchantress_NaturesAttendants*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_TemplarAssassin_Refraction*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Sniper_Assassinate*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_ChainMail*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_BladeMail*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_MaelstromOld*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_Butterfly*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_BlinkDagger*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_CraniumBasher*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_Armlet*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_NaturesProphet_WrathOfNature*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_ManaSponge*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Medusa_StoneGaze*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Windrunner_Powershot*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_AeonDisk*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_PipeOLD*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_ShivasGuard*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_DeathProphet_Exorcism*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Spectre_SpectralDagger*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_MekansmOld*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_GrannyLizard_ShotgunBlast*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_ArcaneBoots*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Gyrocopter_Call_Down*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Kunkka_GhostShip*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_GrannyLizard_Bazooka*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_Pipe*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_Skadi*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_Mekansm*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Batrider_StickyNapalm*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Viper_ViperStrike*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_DragonKnight_BreatheFire*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Weaver_Shukuchi*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_Eul*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_WraithKing_WraithfireBlast*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Lich_FrostShield*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_DagonOLD*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Slark_DarkPact*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_SandKing_BurrowStrike*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Shadow_Demon_Demonic_Purge*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Luna_Eclipse*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_Aegis*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_Satanic*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Pangolier_ShieldCrash*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Spectre_3star*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_KeeperOfTheLight_Illuminate*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Storm_Spirit_Ball_Lightning*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_StonehallCloak*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_BlinkDaggerOld*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_ForceStaffOld*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Morphling_Waveform*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Tidehunter_Ravage*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Enigma_MidnightPulse*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Ability_Dazzle_ShadowWave*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_MaskOfMadness*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_OctarineEssence*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_VitalityBooster*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_SheepStickOLD*>(pObj)->Spawn(pKV);
    reinterpret_cast<CDAC_Item_BattleFuryOLD*>(pObj)->Spawn(pKV);
}
