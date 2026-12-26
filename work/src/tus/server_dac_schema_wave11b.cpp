// src: server.dll SchemaVirtualClassOpsWithFieldTypes Wave 11b (4 canonical 14.29.30148 funcs = 2,228 B):
//      0x219d00 SchemaVirtualClassOpsWithFieldTypes<CDAC_GM_Streetfight> (680 B)
//      0x180710 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Viper_ViperStrike> (580 B, /GL LTCG)
//      0x316010 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_WraithKing_WraithfireBlast> (580 B, /GL LTCG)
//      0x899090 SchemaVirtualClassOpsWithFieldTypes<CPathKeyFrame> (388 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include (+ /GL for 0x180710)

#include <stddef.h>
#include <stdint.h>

#include "source2/schemasystem/schema_class_binding.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlvector.h"

struct ParticleIndexInitW11b_t {
    int32_t m_nIndex;
    ParticleIndexInitW11b_t() : m_nIndex(-1) {}
};

// 1. server.dll:0x180710 (580 B, /GL LTCG)
class CDAC_Ability {
public:
    CDAC_Ability(); // src: server.dll:0x0c9360
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CDAC_Ability() {}                                // slot 1 (+0x08)

    uint64_t m_aAbilityBase[(0x538 - 8) / 8];
};
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability size");

class CDAC_Ability_Viper_ViperStrike : public CDAC_Ability {
public:
    ParticleIndexInitW11b_t m_nParticleIndex; // +0x538
    CUtlVector<int32_t> m_vecA;               // +0x540
    CUtlVector<int32_t> m_vecB;               // +0x558
    CUtlVector<int32_t> m_vecC;               // +0x570
    CUtlVector<int32_t> m_vecD;               // +0x588
    CUtlVector<int32_t> m_vecE;               // +0x5a0
    CUtlVector<int32_t> m_vecF;               // +0x5b8
    CUtlVector<int32_t> m_vecG;               // +0x5d0

    CDAC_Ability_Viper_ViperStrike() = default;

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CDAC_Ability_Viper_ViperStrike>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
    }
};
static_assert(sizeof(CDAC_Ability_Viper_ViperStrike) == 0x5e8, "CDAC_Ability_Viper_ViperStrike size");

// server.dll:0x316010 (580 B, /GL LTCG); vtable server.dll:0xdf20e8 (.?AVCDAC_Ability_WraithKing_WraithfireBlast@@), the same fields
class CDAC_Ability_WraithKing_WraithfireBlast : public CDAC_Ability {
public:
    ParticleIndexInitW11b_t m_nParticleIndex; // +0x538
    CUtlVector<int32_t> m_vecA;               // +0x540
    CUtlVector<int32_t> m_vecB;               // +0x558
    CUtlVector<int32_t> m_vecC;               // +0x570
    CUtlVector<int32_t> m_vecD;               // +0x588
    CUtlVector<int32_t> m_vecE;               // +0x5a0
    CUtlVector<int32_t> m_vecF;               // +0x5b8
    CUtlVector<int32_t> m_vecG;               // +0x5d0

    CDAC_Ability_WraithKing_WraithfireBlast() = default;

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CDAC_Ability_WraithKing_WraithfireBlast>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredClass("ParticleIndex_t");
    }
};
static_assert(sizeof(CDAC_Ability_WraithKing_WraithfireBlast) == 0x5e8, "CDAC_Ability_WraithKing_WraithfireBlast size");

// 2. server.dll:0x899090 (388 B)
class CBaseEntityW11b {
public:
    CBaseEntityW11b(); // src: server.dll:0x7cfa00
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseEntityW11b() {}                             // slot 1 (+0x08)

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntityW11b) == 0x440, "CBaseEntityW11b size");

class CPathKeyFrame;
struct PathKeyFramePtr {
    CPathKeyFrame* m_pPtr;
    PathKeyFramePtr() : m_pPtr(nullptr) {}
};

class CPathKeyFrame : public CBaseEntityW11b {
public:
    uint64_t m_aPathPre[5];     // +0x440..+0x467
    PathKeyFramePtr m_pNextKey; // +0x468
    uint64_t m_aPathPost[4];    // +0x470..+0x48f

    CPathKeyFrame() = default;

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

// 3. server.dll:0x219d00 (680 B)
struct Wave11bPlayerSlot {
    uint8_t m_nSlot;
    Wave11bPlayerSlot() : m_nSlot(0) {}
};

struct Wave11bUnderlordID {
    uint16_t m_nID;
    Wave11bUnderlordID() : m_nID(0) {}
};

struct Wave11bStreetfightID {
    uint32_t m_nID;
    Wave11bStreetfightID() : m_nID(0) {}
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
    Wave11bPlayerSlot m_nLastOddPlayerSlot;                                              // +0x10
    CUtlVector<Wave11bPlayerSlot> m_vecOddPlayerSlots;                                   // +0x18
    CUtlHashMapLarge<Wave11bPlayerSlot, Wave11bPlayerSlot> m_mapPlayerToPreviousOpponent; // +0x30
    int32_t m_nNextFinalPlace;                                                           // +0x88
    uint32_t m_rtGameStartTime;                                                          // +0x8c
    bool m_bRoundIsNeutralFight;                                                         // +0x90
    int32_t m_nExtraRoundState;                                                          // +0x94

    CDAC_GM_Normal()
        : m_nNextFinalPlace(0)
        , m_rtGameStartTime(0)
        , m_bRoundIsNeutralFight(false)
        , m_nExtraRoundState(0)
    {}
};
static_assert(sizeof(CDAC_GM_Normal) == 0x98, "CDAC_GM_Normal size");

class CDAC_GM_Streetfight : public CDAC_GM_Normal {
public:
    Wave11bUnderlordID m_unUnderlordID;       // +0x98
    Wave11bPlayerSlot m_unPlayerSlot;         // +0x9a
    Wave11bStreetfightID m_unStreetfightA;    // +0x9c
    Wave11bStreetfightID m_unStreetfightB;    // +0xa0
    uint32_t m_unStreetfightFlags;            // +0xa4
    uint64_t m_ullStreetfightData;            // +0xa8

    CDAC_GM_Streetfight()
    {
        m_ullStreetfightData = 0;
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

template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Viper_ViperStrike>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_WraithKing_WraithfireBlast>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CPathKeyFrame>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_GM_Streetfight>(int, void*, const void*);
