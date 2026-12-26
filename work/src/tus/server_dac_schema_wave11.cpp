// src: server.dll SchemaVirtualClassOpsWithFieldTypes Wave 11 (10 canonical 14.29.30148 funcs = 5,532 B):
//      0x219d00 SchemaVirtualClassOpsWithFieldTypes<CDAC_GM_Streetfight> (680 B)
//      0x211f10 SchemaVirtualClassOpsWithFieldTypes<CDAC_GM_Normal> (676 B)
//      0x18a6b0 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_EmberSpirit_SleightOfFist> (592 B)
//      0x182630 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_KeeperOfTheLight_Illuminate> (592 B)
//      0x184480 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_SandKing_BurrowStrike> (580 B)
//      0x180710 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Viper_ViperStrike> (580 B)
//      0x181e30 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Sniper_Assassinate> (544 B)
//      0x182de0 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_ShadowFiend_Requiem> (540 B)
//      0x899090 SchemaVirtualClassOpsWithFieldTypes<CPathKeyFrame> (388 B)
//      0x0b6540 SchemaVirtualClassOpsWithFieldTypes<CDACGameRulesProxy> (360 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#include "source2/schemasystem/schema_class_binding.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlvector.h"

class CDAC_NPC;
class CSingleplayRules;
extern CSingleplayRules* g_pSingleplayRules; // src: server.dll:0x12b5fc0

struct ParticleIndexInitW11_t {
    int32_t m_nIndex;
    ParticleIndexInitW11_t() : m_nIndex(-1) {}
};

// ============================================================================
// 1 & 2. CDAC_GM_Normal (676 B) & CDAC_GM_Streetfight (680 B)
// ============================================================================
struct Wave11PlayerSlot {
    uint8_t m_nSlot;
    Wave11PlayerSlot() : m_nSlot(0) {}
};

class CDACGameMode {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual void SaveToKV3(void*) {}                          // slot 1
    virtual void LoadFromKV3(void*) {}                        // slot 2
    virtual ~CDACGameMode() {}                                // slot 3 (+0x18)

    int32_t m_nGameModeStateUpdateNumber; // +0x08
    bool m_bGameModeForceRewards;         // +0x0c

    CDACGameMode()
    {
        m_nGameModeStateUpdateNumber = 0;
        m_bGameModeForceRewards = false;
    }
};
static_assert(sizeof(CDACGameMode) == 0x10, "CDACGameMode size");

class CDAC_GM_Normal : public CDACGameMode {
public:
    Wave11PlayerSlot m_nLastOddPlayerSlot;                                              // +0x10
    CUtlVector<Wave11PlayerSlot> m_vecOddPlayerSlots;                                   // +0x18
    CUtlHashMapLarge<Wave11PlayerSlot, Wave11PlayerSlot> m_mapPlayerToPreviousOpponent; // +0x30
    int32_t m_nNextFinalPlace = 0;                                                      // +0x88
    uint32_t m_rtGameStartTime = 0;                                                     // +0x8c
    bool m_bRoundIsNeutralFight = false;                                                // +0x90
    int32_t m_nExtraRoundState = 0;                                                     // +0x94

    CDAC_GM_Normal() = default;

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CDAC_GM_Normal>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("PlayerSlot_t");
        CSchemaType* pValType = pScope->FindType_DeclaredClass("PlayerSlot_t");
        CSchemaType* pKeyType = pScope->FindType_DeclaredClass("PlayerSlot_t");
        SchemaClassFieldStorage<CDAC_GM_Normal>::s_Fields[1].m_pSchemaType =
            pScope->FindType_AtomicTT("CDACHashMapLarge", 0x58, 8, pKeyType, pValType);
        SchemaClassFieldStorage<CDAC_GM_Normal>::s_Fields[3].m_pSchemaType =
            pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_UINT32);
    }
};
static_assert(sizeof(CDAC_GM_Normal) == 0x98, "CDAC_GM_Normal size");

class CDAC_GM_Streetfight : public CDAC_GM_Normal {
public:
    uint16_t m_unUnderlordID;       // +0x98
    uint8_t m_unPlayerSlot;         // +0x9a
    uint32_t m_unStreetfightA;      // +0x9c
    uint32_t m_unStreetfightB;      // +0xa0
    uint32_t m_unStreetfightFlags;  // +0xa4
    uint64_t m_ullStreetfightData;  // +0xa8

    CDAC_GM_Streetfight()
        : m_unUnderlordID(0)
        , m_unPlayerSlot(0)
        , m_unStreetfightA(0)
        , m_unStreetfightB(0)
        , m_ullStreetfightData(0)
    {
        m_bGameModeForceRewards = true;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CDAC_GM_Streetfight>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("UnderlordID_t");
        SchemaClassFieldStorage<CDAC_GM_Streetfight>::s_Fields[1].m_pSchemaType =
            pScope->FindType_DeclaredClass("PlayerSlot_t");
        SchemaClassFieldStorage<CDAC_GM_Streetfight>::s_Fields[2].m_pSchemaType =
            pScope->FindType_DeclaredClass("PlayerSlot_t");
        SchemaClassFieldStorage<CDAC_GM_Streetfight>::s_Fields[3].m_pSchemaType =
            pScope->FindType_DeclaredClass("DACStreetfightID_t");
    }
};
static_assert(sizeof(CDAC_GM_Streetfight) == 0xb0, "CDAC_GM_Streetfight size");

// ============================================================================
// 3-8. CDAC_Ability subclasses (540 B - 592 B)
// ============================================================================
class CDAC_Ability {
public:
    CDAC_Ability(); // src: server.dll:0x0c9360
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CDAC_Ability() {}                                // slot 1 (+0x08)

    uint64_t m_aAbilityBase[(0x538 - 8) / 8];
};
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability size");

// 3. server.dll:0x18a6b0 (592 B)
class CDAC_Ability_EmberSpirit_SleightOfFist : public CDAC_Ability {
public:
    ParticleIndexInitW11_t m_nParticleA; // +0x538
    ParticleIndexInitW11_t m_nParticleB; // +0x53c
    CUtlVector<int32_t> m_vecA;          // +0x540
    CUtlVector<int32_t> m_vecB;          // +0x558
    CUtlVector<int32_t> m_vecC;          // +0x570
    CUtlVector<CDAC_NPC*> m_vecTargets;  // +0x588
    float m_vCastOrigin[3];              // +0x5a0..+0x5ab
    float m_flNextSlashTime;             // +0x5ac

    CDAC_Ability_EmberSpirit_SleightOfFist() = default;

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CDAC_Ability_EmberSpirit_SleightOfFist>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
        CSchemaType* pNpcType = pScope->FindType_DeclaredClass("CDAC_NPC");
        CSchemaType* pNpcPtrType = pScope->FindType_Ptr(pNpcType);
        SchemaClassFieldStorage<CDAC_Ability_EmberSpirit_SleightOfFist>::s_Fields[2].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<CDAC_NPC*>), alignof(CUtlVector<CDAC_NPC*>),
                sizeof(CDAC_NPC*), pNpcPtrType,
                &CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>::s_Manipulator);
    }
};
static_assert(sizeof(CDAC_Ability_EmberSpirit_SleightOfFist) == 0x5b0, "CDAC_Ability_EmberSpirit_SleightOfFist size");

// 4. server.dll:0x182630 (592 B)
class CDAC_Ability_KeeperOfTheLight_Illuminate : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecA; // +0x538
    CUtlVector<int32_t> m_vecB; // +0x550
    CUtlVector<int32_t> m_vecC; // +0x568
    CUtlVector<int32_t> m_vecD; // +0x580
    CUtlVector<int32_t> m_vecE; // +0x598
    float m_flChannelScale;     // +0x5b0
    int32_t m_nUninit;          // +0x5b4
    int32_t m_nParticleA;       // +0x5b8
    int32_t m_nParticleB;       // +0x5bc
    float m_flChannelParams[4]; // +0x5c0..+0x5cf

    CDAC_Ability_KeeperOfTheLight_Illuminate()
        : m_flChannelScale(1.0f)
        , m_nParticleA(-1)
        , m_nParticleB(-1)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CDAC_Ability_KeeperOfTheLight_Illuminate>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
        SchemaClassFieldStorage<CDAC_Ability_KeeperOfTheLight_Illuminate>::s_Fields[1].m_pSchemaType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
    }
};
static_assert(sizeof(CDAC_Ability_KeeperOfTheLight_Illuminate) == 0x5d0, "CDAC_Ability_KeeperOfTheLight_Illuminate size");

// 5. server.dll:0x184480 (580 B)
class CDAC_Ability_SandKing_BurrowStrike : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecA; // +0x538
    CUtlVector<int32_t> m_vecB; // +0x550
    CUtlVector<int32_t> m_vecC; // +0x568
    CUtlVector<int32_t> m_vecD; // +0x580
    CUtlVector<int32_t> m_vecE; // +0x598
    CUtlVector<int32_t> m_vecF; // +0x5b0
    CDAC_NPC* m_pTarget;        // +0x5c8 (uninit)

    CDAC_Ability_SandKing_BurrowStrike() = default;

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pNpcType = pScope->FindType_DeclaredClass("CDAC_NPC");
        SchemaClassFieldStorage<CDAC_Ability_SandKing_BurrowStrike>::s_Fields[0].m_pSchemaType =
            pScope->FindType_Ptr(pNpcType);
    }
};
static_assert(sizeof(CDAC_Ability_SandKing_BurrowStrike) == 0x5d0, "CDAC_Ability_SandKing_BurrowStrike size");

// 6. server.dll:0x180710 (580 B)
class CDAC_Ability_Viper_ViperStrike : public CDAC_Ability {
public:
    int32_t m_nParticleIndex;   // +0x538
    CUtlVector<int32_t> m_vecA; // +0x540
    CUtlVector<int32_t> m_vecB; // +0x558
    CUtlVector<int32_t> m_vecC; // +0x570
    CUtlVector<int32_t> m_vecD; // +0x588
    CUtlVector<int32_t> m_vecE; // +0x5a0
    CUtlVector<int32_t> m_vecF; // +0x5b8
    CUtlVector<int32_t> m_vecG; // +0x5d0

    CDAC_Ability_Viper_ViperStrike()
        : m_nParticleIndex(-1)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CDAC_Ability_Viper_ViperStrike>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
    }
};
static_assert(sizeof(CDAC_Ability_Viper_ViperStrike) == 0x5e8, "CDAC_Ability_Viper_ViperStrike size");

// 7. server.dll:0x181e30 (544 B)
class CDAC_Ability_Sniper_Assassinate : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecA; // +0x538
    CUtlVector<int32_t> m_vecB; // +0x550
    CUtlVector<int32_t> m_vecC; // +0x568
    CUtlVector<int32_t> m_vecD; // +0x580
    CUtlVector<int32_t> m_vecE; // +0x598
    CUtlVector<int32_t> m_vecF; // +0x5b0
    int32_t m_nParticleA;       // +0x5c8
    int32_t m_nParticleB;       // +0x5cc
    float m_flCastParams[2];    // +0x5d0

    CDAC_Ability_Sniper_Assassinate()
        : m_nParticleA(-1)
        , m_nParticleB(-1)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CDAC_Ability_Sniper_Assassinate>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
    }
};
static_assert(sizeof(CDAC_Ability_Sniper_Assassinate) == 0x5d8, "CDAC_Ability_Sniper_Assassinate size");

// 8. server.dll:0x182de0 (540 B)
class CDAC_Ability_ShadowFiend_Requiem : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecA; // +0x538
    CUtlVector<int32_t> m_vecB; // +0x550
    CUtlVector<int32_t> m_vecC; // +0x568
    CUtlVector<int32_t> m_vecD; // +0x580
    CUtlVector<int32_t> m_vecE; // +0x598
    CUtlVector<int32_t> m_vecF; // +0x5b0
    int32_t m_nParticleIndex;   // +0x5c8

    CDAC_Ability_ShadowFiend_Requiem()
        : m_nParticleIndex(-1)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CDAC_Ability_ShadowFiend_Requiem>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
    }
};
static_assert(sizeof(CDAC_Ability_ShadowFiend_Requiem) == 0x5d0, "CDAC_Ability_ShadowFiend_Requiem size");

// ============================================================================
// 9 & 10. CBaseEntity subclasses: CPathKeyFrame (388 B) & CDACGameRulesProxy (360 B)
// ============================================================================
class CBaseEntityW11 {
public:
    CBaseEntityW11(); // src: server.dll:0x7cfa00
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseEntityW11() {}                              // slot 1 (+0x08)

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntityW11) == 0x440, "CBaseEntityW11 size");

// 9. server.dll:0x899090 (388 B)
class CPathKeyFrame : public CBaseEntityW11 {
public:
    uint64_t m_aPathPre[5];  // +0x440..+0x467
    CPathKeyFrame* m_pNextKey; // +0x468
    uint64_t m_aPathPost[4]; // +0x470..+0x48f

    CPathKeyFrame()
    {
        m_pNextKey = nullptr;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pKeyType0 = pScope->FindType_DeclaredClass("CPathKeyFrame");
        SchemaClassFieldStorage<CPathKeyFrame>::s_Fields[0].m_pSchemaType =
            pScope->FindType_Ptr(pKeyType0);
        CSchemaType* pKeyType1 = pScope->FindType_DeclaredClass("CPathKeyFrame");
        SchemaClassFieldStorage<CPathKeyFrame>::s_Fields[1].m_pSchemaType =
            pScope->FindType_Ptr(pKeyType1);
    }
};
static_assert(sizeof(CPathKeyFrame) == 0x490, "CPathKeyFrame size");

// 10. server.dll:0x0b6540 (360 B)
class CDACGameRulesProxy : public CBaseEntityW11 {
public:
    CSingleplayRules* m_pGameRules; // +0x440

    CDACGameRulesProxy()
    {
        m_pGameRules = g_pSingleplayRules;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pRulesType = pScope->FindType_DeclaredClass("CSingleplayRules");
        SchemaClassFieldStorage<CDACGameRulesProxy>::s_Fields[0].m_pSchemaType =
            pScope->FindType_Ptr(pRulesType);
    }
};
static_assert(sizeof(CDACGameRulesProxy) == 0x448, "CDACGameRulesProxy size");

template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_GM_Streetfight>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_GM_Normal>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_EmberSpirit_SleightOfFist>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_KeeperOfTheLight_Illuminate>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_SandKing_BurrowStrike>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Viper_ViperStrike>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Sniper_Assassinate>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_ShadowFiend_Requiem>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CPathKeyFrame>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDACGameRulesProxy>(int, void*, const void*);
