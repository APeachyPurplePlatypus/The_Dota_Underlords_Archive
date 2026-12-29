#pragma once
// ============================================================================================================
// CDAC_AttackRecord / CDAC_AttackRecordManager (server.dll, build 552).
// Owner: worker h3 (wave 5, 2026-11-29).
// src: schema CDAC_AttackRecord (server.dll schema binding 0x113fb20, sizeof 0x90); RTTI .?AVCDAC_AttackRecordManager@@
//      (vtable server.dll:0xd20b60, static instance server.dll:0x11ef1c0); str "m_AttackRecords[iVec] == pRecord",
//      "CDAC_AttackRecordManager::GetRecordByIndex - Could not find attack record (%ld)!",
//      "CDAC_AttackRecordManager::RemoveRecord"; research map work/notes/dac-vtable-and-type-map.md section 2.4.
// Game recipe: --toolset 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast
// ============================================================================================================
#include <stddef.h>
#include <stdint.h>
#include "server_entities.h"
#include "tier1/utlobjectreference.h"

// src: imp tier0.dll!Warning (exported unmangled)
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

// ---- schema enum attackfail (values of CDAC_AttackRecord::m_iFailType / CModifierParams::iFailType; verbatim from
//      work/schemas/server.dll.json) ----
// src: schema enum attackfail
enum attackfail {
    DAC_ATTACK_RECORD_FAIL_NO = 0,
    DAC_ATTACK_RECORD_FAIL_TERRAIN_MISS = 1,
    DAC_ATTACK_RECORD_FAIL_SOURCE_MISS = 2,
    DAC_ATTACK_RECORD_FAIL_TARGET_EVADED = 3,
    DAC_ATTACK_RECORD_FAIL_TARGET_INVULNERABLE = 4,
    DAC_ATTACK_RECORD_FAIL_TARGET_OUT_OF_RANGE = 5,
    DAC_ATTACK_RECORD_CANNOT_FAIL = 6,
    DAC_ATTACK_RECORD_FAIL_BLOCKED_BY_OBSTRUCTION = 7,
};

// ---- schema class CDAC_AttackRecord. Field names and types are the schema's; the offsets of the plain fields are
//      the schema's too. The sixteen one-bit flags have no offset in the schema: the inline constructor in
//      CDAC_AttackRecordManager::CreateRecord (server.dll:0x18ea3e..0x18ea5f) initialises them with byte-wide and/or
//      sequences at +0x48 and +0x49 (m_bLethalAttack, m_bProcessProcs, m_bUseProjectile set; the others cleared or left),
//      i.e. two bytes of `bool : 1` fields between m_iFlags and m_nBashSource, in schema order (handlers test +0x48 bit 6
//      = m_bTriggeredAttack, e.g. server.dll:0x1384d2). ----
// src: schema CDAC_AttackRecord
class CDAC_AttackRecord {
public:
    // +0x00 (8 bytes): CUtlReferenceList<CDAC_AttackRecord> m_References. Not in the schema; the inline constructor
    //        stores an 8-byte zero (server.dll:0x18ea0a) and the record's destruction clears every reference node
    //        (server.dll:0x18e940, see tier1/utlobjectreference.h)
    DECLARE_REFERENCED_CLASS(CDAC_AttackRecord);
    CHandle<CBaseEntity> m_hSource;             // +0x08
    CHandle<CBaseEntity> m_hInflictor;          // +0x0c
    CHandle<CBaseEntity> m_hTarget;             // +0x10
    CHandle<CBaseEntity> m_hProjectileSource;   // +0x14
    float m_flDamage;                           // +0x18
    float m_flOriginalDamage;                   // +0x1c
    float m_flDamagePhysical;                   // +0x20
    float m_flDamagePhysical_IllusionDisplay;   // +0x24
    float m_flDamageMagical;                    // +0x28
    float m_flDamageComposite;                  // +0x2c
    float m_flDamagePure;                       // +0x30
    int16_t m_iRecord;                          // +0x34 (schema type id 0x04 = int16, as CModifierParams::iRecord)
    int32_t m_iDamageCategory;                  // +0x38
    int32_t m_iFailType;                        // +0x3c (schema enum attackfail, DAC_ATTACK_RECORD_FAIL_*)
    int32_t m_iDamageType;                      // +0x40
    int32_t m_iFlags;                           // +0x44
    bool m_bAttack : 1;                         // +0x48 bit 0
    bool m_bRangedAttack : 1;
    bool m_bDirectionalRangedAttack : 1;
    bool m_bFakeAttack : 1;
    bool m_bNeverMiss : 1;
    bool m_bLethalAttack : 1;
    bool m_bTriggeredAttack : 1;
    bool m_bNoCooldown : 1;
    bool m_bProcessProcs : 1;                   // +0x49 bit 0
    bool m_bUseProjectile : 1;
    bool m_bUseCastAttackOrb : 1;
    bool m_bAutoCastAttack : 1;
    bool m_bIgnoreArmor : 1;
    bool m_bIgnoreObstructions : 1;
    bool m_bSuppressDamageSounds : 1;
    bool m_bTriggerSavageAlliance : 1;
    int32_t m_nBashSource;                      // +0x4c
    float m_flAttackHeight;                     // +0x50
    float m_flCriticalBonus;                    // +0x54
    float m_flCriticalDamage;                   // +0x58
    float m_flCriticalDisplay;                  // +0x5c
    int32_t m_iProjectileSpeed;                 // +0x60
    Vector m_vForceDirectionOverride;           // +0x64
    Vector m_vTargetLoc;                        // +0x70
    Vector m_vBlockLoc;                         // +0x7c
    int32_t m_nGlobalMeterEntity;               // +0x88
};
static_assert(offsetof(CDAC_AttackRecord, m_hSource) == 0x08, "CDAC_AttackRecord::m_hSource");
static_assert(offsetof(CDAC_AttackRecord, m_iRecord) == 0x34, "CDAC_AttackRecord::m_iRecord");
static_assert(offsetof(CDAC_AttackRecord, m_iFlags) == 0x44, "CDAC_AttackRecord::m_iFlags");
static_assert(offsetof(CDAC_AttackRecord, m_nBashSource) == 0x4c, "CDAC_AttackRecord::m_nBashSource");
static_assert(offsetof(CDAC_AttackRecord, m_vForceDirectionOverride) == 0x64, "CDAC_AttackRecord::m_vForceDirectionOverride");
static_assert(offsetof(CDAC_AttackRecord, m_nGlobalMeterEntity) == 0x88, "CDAC_AttackRecord::m_nGlobalMeterEntity");
static_assert(sizeof(CDAC_AttackRecord) == 0x90, "CDAC_AttackRecord size");

// ---- CDAC_AttackRecordManager: game system owning every live attack record (sizeof 0x38, deleting destructor
//      server.dll:0xc8c50). ----
// src: RTTI .?AVCDAC_AttackRecordManager@@
class CDAC_AttackRecordManager : public CBaseGameSystem {
public:
    // The shared CBaseGameSystem (entity_common.h) leaves the IGameSystem virtuals pure, so a static instance of a class
    // derived from it cannot be declared. The real CBaseGameSystem implements all of them (empty bodies); until the
    // shared class declares that, the overrides are declared here (declarations only, slot order and names of the
    // shared IGameSystem; REQUEST to the owner of entity_common.h in work/notes/shared-header-changes.md).
    bool Init() override;
    void PostInit() override;
    void Shutdown() override;
    void GameInit(const EventGameInit_t& msg) override;
    void GameShutdown(const EventGameShutdown_t& msg) override;
    void GamePostInit(const EventGamePostInit_t& msg) override;
    void GamePreShutdown(const EventGamePreShutdown_t& msg) override;
    void BuildGameSessionManifest(const EventBuildGameSessionManifest_t& msg) override;
    void GameActivate(const EventGameActivate_t& msg) override;
    void ClientFullySignedOn(const EventClientFullySignedOn_t& msg) override;
    void ClientDisconnect(const EventClientDisconnect_t& msg) override;
    void GameDeactivate(const EventGameDeactivate_t& msg) override;
    void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) override;
    void SpawnGroupUncache(const EventSpawnGroupUncache_t& msg) override;
    void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override;
    void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override;
    void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override;
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;
    void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) override;
    void v19() override;
    void v20() override;
    void v21() override;
    void v22() override;
    void v23() override;
    void v24() override;
    void v25() override;
    void v26() override;
    void v27() override;
    void v28() override;
    void v29() override;
    void v30() override;
    void v31() override;
    void v32() override;
    void v33() override;
    const char* GetName() override;
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    void v36() override;
    void v37() override;

    CDAC_AttackRecord* CreateRecord();          // server.dll:0x18e9d0 guess: name (allocates a record, gives it the next
                                                //        index, appends it to m_AttackRecords)
    void RemoveRecord(CDAC_AttackRecord* pRecord); // server.dll:0x18eba0 src: str "CDAC_AttackRecordManager::RemoveRecord"

    // src: str "CDAC_AttackRecordManager::GetRecordByIndex - Could not find attack record (%ld)!"; expanded inline in
    //      every handler that reads a record (server.dll 0x138450, 0x279db0, 0x233f90, 0x28c110, 0x33ece0)
    CDAC_AttackRecord* GetRecordByIndex(int iRecord)
    {
        for (int i = 0; i < m_AttackRecords.Count(); ++i) {
            CDAC_AttackRecord* pRecord = m_AttackRecords[i];
            if (pRecord && pRecord->m_iRecord == iRecord)
                return pRecord;
        }
        Warning("CDAC_AttackRecordManager::GetRecordByIndex - Could not find attack record (%ld)!\n", iRecord);
        return nullptr;
    }

    CUtlVector<CDAC_AttackRecord*> m_AttackRecords; // +0x18 src: str "m_AttackRecords[iVec] == pRecord"
    int16_t m_iNextRecord;                          // +0x30 guess: name; CreateRecord increments it (`inc word ptr [rcx+0x30]`)
                                                    //        and stores it as the new record's m_iRecord
};
static_assert(offsetof(CDAC_AttackRecordManager, m_AttackRecords) == 0x18, "CDAC_AttackRecordManager::m_AttackRecords");
static_assert(offsetof(CDAC_AttackRecordManager, m_iNextRecord) == 0x30, "CDAC_AttackRecordManager::m_iNextRecord");
static_assert(sizeof(CDAC_AttackRecordManager) == 0x38, "CDAC_AttackRecordManager size");

// guess: name of the static instance (server.dll:0x11ef1c0; game code takes its address directly, `lea rcx,[0x11ef1c0]`
//        before CreateRecord, and reads m_AttackRecords at 0x11ef1d8 / 0x11ef1e0)
extern CDAC_AttackRecordManager g_DACAttackRecordManager;
