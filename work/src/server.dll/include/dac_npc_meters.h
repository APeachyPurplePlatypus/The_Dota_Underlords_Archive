#pragma once
// src: schema server.dll.json (CBaseEntity sizeof 0x440, CDAC_NPC sizeof 0x8a0);
//      ctor server.dll:0x2aee10; meter snapshot caller server.dll:0x1af292..0x1af3ec;
//      detail helpers server.dll:0x2bd520..0x2bdba0.
#include <stddef.h>
#include <stdint.h>
#include "source2/client_entities.h"
#include "source2/entity_io_output.h"
#include "source2/tier1/utlhashmap.h"
#include "source2/tier1/utlvector.h"

class CDAC_Ability;
class CDAC_ModifierManager;
class CBodyComponentServer;
struct DACUnitRuntime;
class CMsgUnitMeterSnapshot;

struct CNetworkTransmitComponentData {
    uint64_t m_aSlots[40]; // 320 B CNetworkTransmitComponent
};
static_assert(sizeof(CNetworkTransmitComponentData) == 0x140, "CNetworkTransmitComponentData size");

class CBaseEntity : public CGameEntity {
public:
    CBodyComponentServer* m_CBodyComponent; // +0x38
    CNetworkTransmitComponentData m_NetworkTransmitComponent; // +0x40 (320 B)
    CUtlVectorRaw m_aThinkFunctions; // +0x180
    int32_t m_iCurrentThinkContext; // +0x198
    int32_t m_nLastThinkTick; // +0x19c
    CGameSceneNode* m_pGameSceneNode; // +0x1a0
    int64_t m_isSteadyState; // +0x1a8
    float m_flLastNetworkChangeTime; // +0x1b0
    int32_t m_nLastNetworkChangeTick[3]; // +0x1b4
    CUtlVectorRaw m_ResponseContexts; // +0x1c0
    CUtlSymbolLarge m_iszResponseContext; // +0x1d8
    void (*m_pfnTouch)(CBaseEntity*, CBaseEntity*); // +0x1e0
    void* m_pfnThink; // +0x1e8
    void (*m_pfnBlocked)(CBaseEntity*, CBaseEntity*); // +0x1f0
    void* m_pfnUse; // +0x1f8
    int32_t m_iHealth; // +0x200
    int32_t m_iMaxHealth; // +0x204
    uint8_t m_lifeState; // +0x208
    uint8_t m_takedamage; // +0x209
    bool m_bIsNPC; // +0x20a
    bool m_bIsDACNPC; // +0x20b
    uint8_t m_MoveCollide; // +0x20c
    uint8_t m_MoveType; // +0x20d
    int8_t m_nWaterTouch; // +0x20e
    int8_t m_nSlimeTouch; // +0x20f
    bool m_bRestoreInHierarchy; // +0x210
    uint64_t m_target; // +0x218
    float m_flMoveDoneTime; // +0x220
    CBaseHandle m_hDamageFilter; // +0x224
    int64_t m_iszDamageFilterName; // +0x228
    float m_flAnimTime; // +0x230
    float m_flSimulationTime; // +0x234
    float m_flCreateTime; // +0x238
    bool m_bClientSideRagdoll; // +0x23c
    uint8_t m_ubInterpolationFrame; // +0x23d
    uint8_t m_PreStasisMoveType; // +0x23e
    uint8_t m_iTeamNum; // +0x23f
    int64_t m_iGlobalname; // +0x240
    int32_t m_iSentToClients; // +0x248
    float m_flSpeed; // +0x24c
    int32_t m_iHammerID; // +0x250
    uint32_t m_spawnflags; // +0x254
    int32_t m_nNextThinkTick; // +0x258
    int32_t m_nSimulationTick; // +0x25c
    CEntityIOOutput m_OnKilled; // +0x260
    uint32_t m_fFlags; // +0x288
    Vector m_vecAbsVelocity; // +0x28c
    uint64_t m_vecVelocity[13]; // +0x298
    Vector m_vecBaseVelocity; // +0x300
    int32_t m_nPushEnumCount; // +0x30c
    void* m_pCollision; // +0x310
    CBaseHandle m_hEffectEntity; // +0x318
    CBaseHandle m_hOwnerEntity; // +0x31c
    uint32_t m_fEffects; // +0x320
    CBaseHandle m_hGroundEntity; // +0x324
    float m_flFriction; // +0x328
    float m_flElasticity; // +0x32c
    uint8_t m_Gender; // +0x330
    int8_t m_nWaterLevel; // +0x331
    bool m_bSimulatedEveryTick; // +0x332
    bool m_bAnimatedEveryTick; // +0x333
    int8_t m_nMinCPULevel; // +0x334
    int8_t m_nMaxCPULevel; // +0x335
    int8_t m_nMinGPULevel; // +0x336
    int8_t m_nMaxGPULevel; // +0x337
    int8_t m_iTextureFrameIndex; // +0x338
    bool m_bSessionPersister; // +0x339
    bool m_bDisableLowViolence; // +0x33a
    int8_t m_nWaterType; // +0x33b
    int32_t m_iEFlags; // +0x33c
    uint64_t m_DamageModifiers[6]; // +0x340
    CEntityIOOutput m_OnUser1; // +0x370
    CEntityIOOutput m_OnUser2; // +0x398
    CEntityIOOutput m_OnUser3; // +0x3c0
    CEntityIOOutput m_OnUser4; // +0x3e8
    int32_t m_iInitialTeamNum; // +0x410
    float m_flNavIgnoreUntilTime; // +0x414
    Vector m_vecAngVelocity; // +0x418
    float m_flGroundChangeTime; // +0x424
    float m_flGravity; // +0x428
    bool m_bNetworkQuantizeOriginAndAngles; // +0x42c
    bool m_bLagCompensate; // +0x42d
    float m_flOverriddenFriction; // +0x430
    uint32_t m_pBlocker; // +0x434
    float m_flLocalTime; // +0x438
    float m_flVPhysicsUpdateLocalTime; // +0x43c
};
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

class CDAC_NPC : public CBaseEntity {
public:
    void AddAbility(CBaseEntity* pAbility);                              // src: guess - server.dll:0x2bdfa0
    void PopulateDamageDealtDetails(CMsgUnitMeterSnapshot* pSnapshot);   // src: guess - server.dll:0x2bd520
    void PopulateHealingDoneDetails(CMsgUnitMeterSnapshot* pSnapshot);   // src: guess - server.dll:0x2bd6c0
    void PopulateKillsDetails(CMsgUnitMeterSnapshot* pSnapshot);         // src: guess - server.dll:0x2bd860
    void PopulateDamageTakenDetails(CMsgUnitMeterSnapshot* pSnapshot);   // src: guess - server.dll:0x2bda00
    void PopulateDisableDoneDetails(CMsgUnitMeterSnapshot* pSnapshot);   // src: guess - server.dll:0x2bdba0

    CDAC_ModifierManager* m_pModifierManager; // +0x440
    void* m_pModifierReserved;                // +0x448
    int64_t m_nUnitState64;                   // +0x450
    void* m_pCurrentEnemy;                    // +0x458
    void* m_pUnitState;                       // +0x460
    int32_t m_nUnitID;                        // +0x468
    int32_t m_nEntIndex;                      // +0x46c
    int32_t m_nRank;                          // +0x470
    int32_t m_nTeamNumber;                    // +0x474
    float m_flPhysicalArmorValue;             // +0x478
    float m_flMagicalResistanceValue;         // +0x47c
    int32_t m_nMinBaseAttackDamage;           // +0x480
    int32_t m_nMaxBaseAttackDamage;           // +0x484
    float m_flMana;                           // +0x488
    float m_flMaxMana;                        // +0x48c
    bool m_bSpecialSummon;                    // +0x490
    bool m_bForceBigHealthbar;                // +0x491
    int32_t m_iStartingMaxHealth;             // +0x494
    float m_flBaseMaxHealth;                  // +0x498
    void* m_pScaryEnemy;                      // +0x4a0
    int32_t m_nFearRange;                     // +0x4a8
    float m_flFearCompletionTime;             // +0x4ac
    float m_flNextRegenThink;                 // +0x4b0
    float m_flHealthRegen;                    // +0x4b4
    float m_flHealthRegenCounter;             // +0x4b8
    float m_flHealthThinkRegen;               // +0x4bc
    float m_flManaRegenCounter;               // +0x4c0
    float m_flManaThinkRegen;                 // +0x4c4
    float m_flManaRegen;                      // +0x4c8
    float m_flAttackRate;                     // +0x4cc
    float m_flAttackAnimationPoint;           // +0x4d0
    int32_t m_nAttackRange;                   // +0x4d4
    float m_flLastAttackTime;                 // +0x4d8
    float m_flHealingAccumulator;             // +0x4dc
    uint64_t m_flDamageAccumulator;           // +0x4e0
    uint64_t m_StoredDamageInfo[19];          // +0x4e8 (152 B schema CTakeDamageInfo)
    uint32_t m_bHasStoredDamageInfo;          // +0x580
    CBaseHandle m_hSummonOwner;               // +0x584
    bool m_bIsPlaceableItem;                  // +0x588
    bool m_bIgnoreForRoundEnd;                // +0x589
    bool m_bWalkThroughGate;                  // +0x58a
    CUtlVector<CHandle<CBaseEntity>> m_vecAbilities; // +0x590 (24 B)
    uint64_t m_vecParticleAttachments[11];    // +0x5a8 (88 B schema)
    CHandle<CDAC_Ability> m_hAbility;         // +0x600
    DACUnitRuntime* m_pUnitData;              // +0x608
    CUtlHashMap<int, float> m_mapPseudoRandom; // +0x610 (0x58 B)
    bool m_bExpired;                          // +0x668
    bool m_bIsNeutralCreep;                   // +0x669
    int32_t m_nTotalDamageGiven;              // +0x66c
    float m_flTotalDamageTaken;               // +0x670
    float m_flPhysicalDamageTaken;            // +0x674
    float m_flMagicalDamageTaken;             // +0x678
    float m_flPureDamageTaken;                // +0x67c
    float m_flTotalDamageDealt;               // +0x680
    float m_flSpellDamageDealt;               // +0x684
    float m_flAttackDamageDealt;              // +0x688
    float m_flItemDamageDealt;                // +0x68c
    float m_flDisableDone;                    // +0x690
    CUtlHashMap<uint32_t, float> m_mapDamageDealtDetails;  // +0x698 (0x58 B)
    CUtlHashMap<uint32_t, float> m_mapHealingDoneDetails;  // +0x6f0 (0x58 B)
    CUtlHashMap<uint32_t, int32_t> m_mapKillsDetails;      // +0x748 (0x58 B)
    CUtlHashMap<uint32_t, float> m_mapDamageTakenDetails;  // +0x7a0 (0x58 B)
    CUtlHashMap<uint32_t, float> m_mapDisableDoneDetails;  // +0x7f8 (0x58 B)
    int32_t m_nTotalHealingDone;              // +0x850
    float m_flTotalKills;                     // +0x854
    int32_t m_nRoundKills;                    // +0x858
    int32_t m_nKillStreak;                    // +0x85c
    int32_t m_nDuelBonusDamage;               // +0x860
    float m_flTimeOfDeath;                    // +0x864
    bool m_bForceKill;                        // +0x868
    bool m_bCombatStarted;                    // +0x869
    uint16_t m_bPostCombatSequenceOver;       // +0x86a
    float m_fUnderlordPower;                  // +0x86c
    uint32_t m_fUnderPowerModifier;           // +0x870
    uint32_t m_fUnderPowerModifierIncrement;  // +0x874
    void* m_pFollowTarget;                    // +0x878
    int64_t m_nFollowDistance;                // +0x880
    uint64_t m_RecalculateReachableEnemy[2];  // +0x888
    int32_t m_nStatusEffectIndex;             // +0x898
    int32_t m_itemOverride;                   // +0x89c
};
static_assert(offsetof(CDAC_NPC, m_mapDamageDealtDetails) == 0x698, "CDAC_NPC::m_mapDamageDealtDetails");
static_assert(offsetof(CDAC_NPC, m_mapHealingDoneDetails) == 0x6f0, "CDAC_NPC::m_mapHealingDoneDetails");
static_assert(offsetof(CDAC_NPC, m_mapKillsDetails) == 0x748, "CDAC_NPC::m_mapKillsDetails");
static_assert(offsetof(CDAC_NPC, m_mapDamageTakenDetails) == 0x7a0, "CDAC_NPC::m_mapDamageTakenDetails");
static_assert(offsetof(CDAC_NPC, m_mapDisableDoneDetails) == 0x7f8, "CDAC_NPC::m_mapDisableDoneDetails");
static_assert(offsetof(CDAC_NPC, m_nTotalHealingDone) == 0x850, "CDAC_NPC::m_nTotalHealingDone");
static_assert(sizeof(CDAC_NPC) == 0x8a0, "CDAC_NPC size");
