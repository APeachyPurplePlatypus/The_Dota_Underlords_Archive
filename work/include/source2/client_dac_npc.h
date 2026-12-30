#pragma once
// src: RTTI (.?AVC_DAC_NPC@@, .?AVC_BaseAnimatingOverlay@@ in client.dll:0x624ff0)
//      schema (work/schemas/client.dll.json C_DAC_NPC sizeof 3608, 83 fields)
// Canonical Source 2 C_DAC_NPC header (reads client_entities.h read-only;
// all 83/83 schema fields explicitly laid out, zero opaque filler).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_dac_worldparticles.h"

#include "interfaces/isoundopsystem.h"
#include "studio_sequence.h"
#include "tier1/utlhashmap.h"
#include "tier1/utlvector.h"
#include "tier1/utlstring.h"

struct WearableMaterialParams;
class CMsgCombatEvent_ModifierCreate; // dac_gamemessages.proto
class CMsgUnitAbilityCooldown;         // dac_gamemessages.proto

// src: guess - index at +0, stride 24 in client.dll:0x624b10.
struct NPCParticleEffect_t {
    int32_t m_nParticleIndex;
    uint64_t m_nUnknown08;
    uint64_t m_nUnknown10;
};
static_assert(sizeof(NPCParticleEffect_t) == 24, "particle stride");

class ISchemaSystemTypeScope;

extern void BaseEntity_OnShadowEffectChanged(C_BaseEntity* pEnt); // src: client.dll:0x7c5f30

// src: schema enum UnitStatusLabel (client.dll enum binding 0x107fa30, 4 B)
enum UnitStatusLabel : int32_t {
    STATUS_NO_HEALTH_BAR = 0,
    STATUS_BANISHED = 1,
    STATUS_SLEEP = 2,
    STATUS_STUNNED = 3,
    STATUS_HEXED = 4,
    STATUS_TAUNTED = 5,
    STATUS_FEAR = 6,
    STATUS_CHARMED = 7,
    STATUS_MUTED = 8,
    STATUS_SILENCED = 9,
    STATUS_ROOTED = 10,
    STATUS_DISARMED = 11,
    STATUS_BREAK = 12,
    STATUS_NONE = 13,
};

// guess: names, after the C_DAC_NPC_AnimState_* class that stays active in the state (RTTI)
enum EDACNPCState : int32_t {
    DAC_NPC_STATE_DEAD = 5,
    DAC_NPC_STATE_CAPTURE = 6, // src: str - ACT_DOTA_CAPTURE in client.dll:0x626260
    DAC_NPC_STATE_TELEPORT_OUT = 9,
};

struct DACUnitDef; // dac_definitions.h

// One modifier shown on a client unit. guess: struct and member names; only the members read by client.dll:0x627250 and
// 0x627490 are declared.
struct C_DAC_NPC_Modifier_t {
    int32_t m_nModifierNameID; // +0x00 key of the name table client.dll:0x115a8b8
    int32_t m_nEntIndex;       // +0x04 CMsgCombatEvent_ModifierDestroy::modifier_entindex is compared with it (0x67cb38)
    int32_t m_nUnk08;          // +0x08 not read yet (two words)
    int32_t m_nUnk0C;          // +0x0c
    int32_t m_nLevel;          // +0x10 1-based index of the per-level lists of DAC_ModifierData_t
    SoundEventGuid_t m_SoundEvent; // +0x14 stopped when the modifier goes away (client.dll:0x67cb9d)

    ~C_DAC_NPC_Modifier_t() { // expanded before the sized delete (0x18) in client.dll:0x67caf0
        if (m_SoundEvent.m_nGuid && g_pSoundOpSystem) {
            g_pSoundOpSystem->StopSoundGuid(m_SoundEvent);
            m_SoundEvent.m_nGuid = 0;
        }
    }
};

static_assert(offsetof(C_DAC_NPC_Modifier_t, m_nLevel) == 0x10, "C_DAC_NPC_Modifier_t::m_nLevel");

class C_DAC_NPC : public C_BaseAnimatingOverlay {
public:
    CUtlVector<C_BaseAnimating*> GetAttachmentEntities(); // src: guess - client.dll:0x622c40
    void SetPredictedPosition(const Vector& vecPosition, uint64_t uSequenceNumber); // src: client.dll:0x623360; guess: name
    C_DAC_NPC(); // src: client.dll:0x61f400 (out of line; called by ops 2 and 4 of the schema class ops)
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    int32_t m_nServerEntIndex;                    // +0x0898
    uint8_t m_unOwnerPlayerSlot[4];               // +0x089c
    const DACUnitDef* m_pUnitDef;                 // +0x08a0 not in the schema; guess: name (0x62763b reads its projectile model)
    bool m_bSimulatedFirstSnapshot;               // +0x08a8
    // Unreflected fields by initialization width in client.dll:0x61f400.
    // src: guess - three consecutive vectors, the middle one traversed by 0x622c40.
    struct {
        uint8_t m_nUnknown8B0;
        uint64_t m_nUnknown8B8;
        uint64_t m_nUnknown8C0;
        int32_t m_nUnknown8C8;
        int32_t m_nUnknown8CC;
        uint64_t m_nUnknown8D0;
    } m_Unknown8B0; // +0x08b0, grouping inferred
    CUtlVectorRaw m_vecUnknown8D8;
    CUtlVector<CHandle<C_BaseAnimating>> m_vecAttachmentEntities; // +0x08f0
    CUtlVectorRaw m_vecUnknown908;
    struct {
        uint64_t m_nUnknown920;
        uint64_t m_nUnknown928;
        uint64_t m_nUnknown930;
        uint64_t m_nUnknown938;
        uint64_t m_nUnknown940;
        int32_t m_nUnknown948;
        int32_t m_nUnknown94C;
        int32_t m_nUnknown950;
        int32_t m_nUnknown954;
        int32_t m_nUnknown958;
    } m_Unknown920; // +0x0920 through final -1 pair at +0x0954, grouping inferred
    bool m_bIsSetupSnapshot;                      // +0x0960
    bool m_bIsOnBench;                            // +0x0961
    bool m_bIsShopUnit;                           // +0x0962
    bool m_bOverPopulation;                       // +0x0963
    bool m_bUnderPopulation;                      // +0x0964
    uint8_t m_bUnitKeywordHighlight[3];           // +0x0965
    float m_flDeathStateChangeTime;               // +0x0968
    class C_DAC_NPC_AnimState* m_pAnimState;      // +0x0970 inferred from client.dll:0x625827
    uint32_t m_bSuppressPostCombatCelebration;    // +0x0978
    int32_t m_nHealth;                            // +0x097c
    int32_t m_nArmor;                             // +0x0980
    int32_t m_nDPS;                               // +0x0984
    int32_t m_nDamageBonus;                       // +0x0988
    int32_t m_nDamageMin;                         // +0x098c
    int32_t m_nDamageMax;                         // +0x0990
    int32_t m_nRangeBonus;                        // +0x0994
    float m_flAttacksPerSecond;                   // +0x0998
    int32_t m_nMana;                              // +0x099c
    int32_t m_nMaxMana;                           // +0x09a0
    int32_t m_nRank;                              // +0x09a4
    float m_flKillCount;                          // +0x09a8
    int32_t m_nKillStreak;                        // +0x09ac
    int32_t m_nUnderlordPower;                    // +0x09b0
    int32_t m_nDuelBonusDamage;                   // +0x09b4
    int32_t m_nLastForcedUnderlordSlotNum;        // +0x09b8
    float m_flBaseUnitModelScale;                 // +0x09bc
    float m_flItemScaling;                        // +0x09c0
    float m_flCooldownMultiplier;                 // +0x09c4
    bool m_bPlayPlacedOnBoardAnim;                // +0x09c8
    bool m_bPlaySpawnAnim;                        // +0x09c9
    bool m_bPlayTeleportIn;                       // +0x09ca
    float m_flZOffset;                            // +0x09cc
    float m_flLastAttackEndTime;                  // +0x09d0
    float m_flPreviousLastAttackEndTime;          // +0x09d4
    float m_flLastAttackSpeed;                    // +0x09d8
    CUtlVector<C_DAC_NPC_Modifier_t*> m_vecModifiers; // +0x09e0 guess: name (GetModifierActivity walks it)
    int32_t m_nState;                             // +0x09f8 guess: name; EDACNPCState values
    float m_flCooldownRatio;                      // +0x09fc
    CUtlVector<CMsgUnitAbilityCooldown> m_vecAbilityCooldowns; // +0x0a00 guess: name, filled from ability_cooldowns of the unit message (0x623d65, 0x633be0)
    CUtlHashMap<int, float> m_mapAbilityCastTime; // +0x0a18 guess: name (client.dll:0x67ce00 stores the time per cast ability)
    Vector m_vecSnapshotPosition;                 // +0x0a70
    QAngle m_angSnapshotAngles;                   // +0x0a7c
    Vector m_vecStartingPosition;                 // +0x0a88
    float m_flDesiredModelScale;                  // +0x0a94
    CUtlVectorFixedGrowable<CUtlString, 8> m_vecAttachmentNames; // +0x0a98, inline capacity at client.dll:0x61f639
    int32_t m_nAttackLayer;                       // +0x0af0
    int32_t m_nAttackActivity;                    // +0x0af4
    int32_t m_nModifierLayer;                     // +0x0af8
    int32_t m_nAbilityLayer;                      // +0x0afc
    bool m_bDragging;                             // +0x0b00
    uint8_t m_bIsDraggingInWorldspace[3];         // +0x0b01
    Vector m_vecDragPosition;                     // +0x0b04
    QAngle m_angDragAngles;                       // +0x0b10
    bool m_bOverridePosition;                     // +0x0b1c
    bool m_bOverrideBench;                        // +0x0b1d
    bool m_bRestorePosition;                      // +0x0b1e
    bool m_bSelected;                             // +0x0b1f
    bool m_bIsSummoned;                           // +0x0b20
    uint8_t m_bForceUseBigHealthbar[3];           // +0x0b21
    int32_t m_nSummonOwnerEntIndex;               // +0x0b24
    bool m_bClientCanBeSold;                      // +0x0b28
    bool m_bClientCanMoveToBench;                 // +0x0b29
    uint8_t m_bClientRecommendedForPopcap[6];     // +0x0b2a
    uint64_t m_uPredictedSequenceNumber;          // +0x0b30
    Vector m_vPredictedPosition;                  // +0x0b38
    QAngle m_angPredictedAngles;                  // +0x0b44
    bool m_bPredictHidden;                        // +0x0b50
    bool m_bNoInterp;                             // +0x0b51
    bool m_bShowManaBar;                          // +0x0b52
    bool m_bInvisibleUntilFirstUpdate;            // +0x0b53
    uint32_t m_bIsModifierRenderOutlineOnly;      // +0x0b54
    int32_t m_nLastCheerRound;                    // +0x0b58
    uint32_t m_bUseUnitScaleFactor;               // +0x0b5c
    uint64_t m_eStatusLabel;                      // +0x0b60
    uint8_t m_vecAllStatusLabels[24];             // +0x0b68
    int32_t m_nStatusEffectIndex; // +0xb80, initialized to -1
    // src: guess - 0x61f661 constructs the unreflected object ending at the first effect link.
    struct {
        CUtlVectorFixedGrowable<void*, 8> m_vecEntries; // 0x61f736
        C_DAC_NPC* m_pOwner; // 0x61f761
        Vector m_vecUnknown60;
        float m_flUnknown6C;
        bool m_bUnknown70;
        bool m_bUnknown71;
    } m_UnknownB88;
    CDacWpParticleLink m_EffectC00;
    CUtlVectorRaw m_UnknownC20;
    CDacWpParticleLink m_EffectC38;
    CUtlVector<int32_t> m_vecAbilityIDs; // +0x0c58 guess: name (compared with DAC_AbilityData_t::m_nAbilityID, client.dll:0x625ea8)
    CDacWpParticleLink m_hStatusEffect;
    CDacWpParticleLink m_pCosmeticParticleEffect;
    WearableMaterialParams* m_pMaterialParams;
    // src: guess - 0x61f860..0x61f882 sets the capacity and points memory at +0xcd0.
    CUtlVectorFixedGrowable<NPCParticleEffect_t, 4> m_vecParticleEffects;
    uint8_t m_unEquippedItem[32];                 // +0x0d30
    uint32_t m_bForceShowRank;                    // +0x0d50
    uint8_t m_flHealthBarBaseOffset[28];          // +0x0d54
    CHandle<C_BaseAnimating> m_hatProp; // +0xd70
    // src: guess - fixed-size inline collection initialized at 0x61f8cd.
    CUtlVectorFixed<int32_t, 32> m_UnknownD74;
    float m_flUnknownDF8; // -1.0f at 0x61f919
    struct {
        const void* m_pVTable; // +0xe00 at 0x61f904
        int32_t m_nUnknown08;
    } m_dragScaleBump;                  // +0x0e00
    int32_t m_nSellValue;                         // +0x0e10
    int32_t m_itemOverride;                       // +0x0e14

    void UpdateOnRemove(); // src: guess - slot 10, client.dll:0x624950
    void OnShadowEffectChanged() override; // src: client.dll:0x624ff0
    void RefreshAnimation(bool bForce) override; // src: guess - slot 224, client.dll:0x626260
    void UpdateClientSideAnimation() override; // src: guess - slot 214, client.dll:0x6289b0
    void UpdateAnimationState(); // src: guess - client.dll:0x625690 transitions animation state and clears spawn flags
    bool IsUnderlord(); // src: guess - client.dll:0x62ab10 (is_placeable_item of the unit's state), also used by the celebration entry at 0x62cae0
    bool CanBeSold();   // src: client.dll:0x62a9c0; guess: name (the HUD writes "sell_unit_value" when it is true, 0x15d2cf)
    HSequence SelectActivity(int32_t nActivity); // src: client.dll:0x625900 guess: name
    // guess: names; the two state pairs in which the moving animation state stays active (client.dll:0x62bec0)
    bool IsMoving() const { return m_nState == 1 || m_nState == 2; }
    bool IsRelocating() const { return m_nState == 11 || m_nState == 12; }
    const char* GetProjectileModel();            // src: client.dll:0x627490 guess: name; a modifier's "projectileName", else the unit's
    void OnModifierCreated(const CMsgCombatEvent_ModifierCreate& msg); // src: client.dll:0x626320 guess: name
    void UpdateModifierEffects();                // src: client.dll:0x627670 guess: name; run after the modifier list changed
    void UpdateModel();                          // src: client.dll:0x626760 guess: name; rank, model and scale, run after 0x627670
    void OnAttackLaunched(C_DAC_NPC* pTarget, float flProjectileSpeed); // src: client.dll:0x627d10 guess: name
    bool ShouldShowManaBar();                    // src: client.dll:0x625e30 guess: name; stored in m_bShowManaBar (0x624221)
    int32_t GetModifierActivity();               // src: client.dll:0x627250 guess: name; -1 when no modifier sets one
};
static_assert(offsetof(C_DAC_NPC, m_nServerEntIndex) == 0x0898, "C_DAC_NPC::m_nServerEntIndex");
static_assert(offsetof(C_DAC_NPC, m_vecAttachmentEntities) == 0x08f0, "C_DAC_NPC::m_vecAttachmentEntities");
static_assert(offsetof(C_DAC_NPC, m_bIsSetupSnapshot) == 0x0960, "C_DAC_NPC::m_bIsSetupSnapshot");
static_assert(offsetof(C_DAC_NPC, m_pAnimState) == 0x0970, "C_DAC_NPC::m_pAnimState");
static_assert(offsetof(C_DAC_NPC, m_bPlayTeleportIn) == 0x09ca, "C_DAC_NPC::m_bPlayTeleportIn");
static_assert(offsetof(C_DAC_NPC, m_vecAbilityCooldowns) == 0x0a00, "C_DAC_NPC::m_vecAbilityCooldowns");
static_assert(offsetof(C_DAC_NPC, m_mapAbilityCastTime) == 0x0a18, "C_DAC_NPC::m_mapAbilityCastTime");
static_assert(offsetof(C_DAC_NPC, m_vecSnapshotPosition) == 0x0a70, "C_DAC_NPC::m_vecSnapshotPosition");
static_assert(offsetof(C_DAC_NPC, m_uPredictedSequenceNumber) == 0x0b30, "C_DAC_NPC::m_uPredictedSequenceNumber");
static_assert(offsetof(C_DAC_NPC, m_EffectC00) == 0xc00, "first effect");
static_assert(offsetof(C_DAC_NPC, m_EffectC38) == 0xc38, "second effect");
static_assert(offsetof(C_DAC_NPC, m_pCosmeticParticleEffect) == 0xc90, "cosmetic effect");
static_assert(offsetof(C_DAC_NPC, m_pMaterialParams) == 0xcb0, "material parameters");
static_assert(offsetof(C_DAC_NPC, m_vecParticleEffects) == 0xcb8, "particle effects");
static_assert(offsetof(C_DAC_NPC, m_hatProp) == 0x0d70, "C_DAC_NPC::m_hatProp");
static_assert(offsetof(C_DAC_NPC, m_itemOverride) == 0x0e14, "C_DAC_NPC::m_itemOverride");
static_assert(sizeof(C_DAC_NPC) == 3608, "C_DAC_NPC size");
