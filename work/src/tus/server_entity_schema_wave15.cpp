// src: server.dll SchemaClassOps Wave 15 (3 canonical 14.29.30148 funcs = 1,632 B):
//      0x0b5760 SchemaClassBindingNoCopyOpsWithFieldTypes<CDACGameConstants> (592 B)
//      0x0b9b60 SchemaClassBindingDeleteOpsWithFieldTypes<CDACShopUnitState> (532 B)
//      0x911700 SchemaVirtualClassOpsWithFieldTypes<CPointWorldText> (508 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/networkvar.h"
#include "source2/schemasystem/schema_class_binding.h"
#include "source2/tier1/utlvector.h"

template <typename T>
struct CSchemaUtlVectorManipulator15 : public ISchemaCollectionManipulator {
    int GetCount(void*) override;
    void* GetElement(void*, int) override;
    void Swap(void*, int, int) override;
    void InsertBefore(void*, int, int) override;
    void RemoveMultiple(void*, int, int) override;
    void SetCount(void*, int) override;
    static CSchemaUtlVectorManipulator15<T> s_Manipulator;
};

template <typename T>
void* SchemaClassBindingNoCopyOpsWithFieldTypes(int nOp, void* pDst, const void* pSrc)
{
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;
        T::Schema_RegisterFieldTypes(pScope);
        return pDst;
    }
    case 2:
        return SchemaClassNew<T>();
    case 3:
        SchemaClassDelete(static_cast<T*>(pDst));
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<T>(pDst);
    case 5:
        SchemaClassDestruct(static_cast<T*>(pDst));
        return reinterpret_cast<void*>(1);
    case 6:
        return SchemaGetClassBinding(&SchemaClassBindingStorage<T>::s_Binding);
    }
    return nullptr;
}

// ============================================================================
// 1. server.dll:0x0b5760 (592 B) — CDACGameConstants
// ============================================================================
struct TierChancePerHeroRank {
    int32_t m_aChances[5];
};
static_assert(sizeof(TierChancePerHeroRank) == 0x14, "TierChancePerHeroRank size");

struct ProtoHasBits15 {
    uint32_t m_aBits[1];
    ProtoHasBits15() { memset(m_aBits, 0, sizeof(m_aBits)); }
};

class CMsgGameModeSettings {
public:
    virtual void* ProtoSlot0() { return nullptr; }

    static CMsgGameModeSettings s_DefaultInstance; // src: server.dll:0x1264e30
    static void InitDefaultInstance();             // src: server.dll:0x54fb50

    uint64_t m_pInternalMetadata; // +0x08
    ProtoHasBits15 m_HasBits;     // +0x10
    int32_t m_nCachedSize;        // +0x14
    uint64_t m_ullReserved;       // +0x18
    int32_t m_nExtraState;        // +0x20

    CMsgGameModeSettings()
        : m_pInternalMetadata(0)
    {
        if (this != &s_DefaultInstance) {
            InitDefaultInstance();
        }
        m_nCachedSize = 0;
        m_nExtraState = 0;
    }
};
static_assert(sizeof(CMsgGameModeSettings) == 0x28, "CMsgGameModeSettings size");

class CDACGameConstants {
public:
    CMsgGameModeSettings m_msgGameModeSettings;               // +0x00..+0x27
    CUtlVector<int32_t> m_vecPlayerExperienceTable;           // +0x28..+0x3f
    CUtlVector<TierChancePerHeroRank> m_vecUnitTierOddsTable; // +0x40..+0x57
    int32_t m_nExperiencePurchaseGoldCost;                    // +0x58
    int32_t m_nExperiencePurchaseAmount;                      // +0x5c
    int32_t m_nMaxInterestGoldAmount;                         // +0x60
    int32_t m_nInterestGoldDivisor;                           // +0x64
    bool m_bDoesWinMatterForItemRewards;                      // +0x68
    bool m_bHasNeutralRounds;                                 // +0x69
    CUtlVector<int32_t> m_vecLootRoundNumbers;                // +0x70..+0x87
    int32_t m_nUnderlordSelectionRound;                       // +0x88
    float m_flKillMultiplier;                                 // +0x8c
    uint32_t m_unPresitgeLevel;                               // +0x90

    CDACGameConstants()
        : m_nExperiencePurchaseGoldCost(0)
        , m_nExperiencePurchaseAmount(0)
        , m_nMaxInterestGoldAmount(0)
        , m_nInterestGoldDivisor(1)
        , m_bDoesWinMatterForItemRewards(false)
        , m_bHasNeutralRounds(false)
        , m_flKillMultiplier(1.0f)
        , m_unPresitgeLevel(0)
    {}

    ~CDACGameConstants(); // src: server.dll:0x0b59b0

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct GameModeSettingsFieldTag {};
        struct TierOddsFieldTag {};
        SchemaAtomicTypeStorage<GameModeSettingsFieldTag>::s_pType =
            pScope->FindType_Atomic("CMsgGameModeSettings", 0x28, 8);
        CSchemaType* pTierType = pScope->FindType_DeclaredClass("TierChancePerHeroRank");
        SchemaAtomicTypeStorage<TierOddsFieldTag>::s_pType = pScope->FindType_AtomicCollectionOfT(
            "CUtlVector", 0x18, 8, 0x14, pTierType,
            &CSchemaUtlVectorManipulator15<TierChancePerHeroRank>::s_Manipulator);
    }
};
static_assert(sizeof(CDACGameConstants) == 0x98, "CDACGameConstants size");

// ============================================================================
// 2. server.dll:0x0b9b60 (532 B) — CDACShopUnitState
// ============================================================================
struct CDACShopUnitState {
    const void* m_pUnitDef;                   // +0x00
    int32_t m_nGoldCost;                      // +0x08
    int32_t m_nScore;                         // +0x0c
    CUtlVectorFixed<int32_t, 4> m_vecKeywords; // +0x10..+0x23

    CDACShopUnitState()
        : m_pUnitDef(nullptr)
        , m_nGoldCost(0)
        , m_nScore(0)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct UnitDefPtrFieldTag {};
        struct ShopKeywordsFieldTag {};
        SchemaAtomicTypeStorage<UnitDefPtrFieldTag>::s_pType =
            pScope->FindType_Atomic("ConstDACUnitDefPtrAlias", 8, 8);
        CSchemaType* pKwType = pScope->FindType_Atomic("EUnitKeyword", 4, 4);
        SchemaAtomicTypeStorage<ShopKeywordsFieldTag>::s_pType =
            pScope->FindType_AtomicT("CUtlVectorFixed", 0x14, 4, pKwType);
    }
};
static_assert(sizeof(CDACShopUnitState) == 0x28, "CDACShopUnitState size");

// ============================================================================
// 3. server.dll:0x911700 (508 B) — CPointWorldText
// ============================================================================
class CBaseModelEntity15 {
public:
    CBaseModelEntity15(); // src: server.dll:0x703570
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseModelEntity15() {}                          // slot 1
    virtual void EntSlot2() {}
    virtual void EntSlot3() {}
    virtual void EntSlot4() {}
    virtual void EntSlot5() {}
    virtual void EntSlot6() {}
    virtual void EntSlot7() {}
    virtual void EntSlot8() {}
    virtual void EntSlot9() {}
    virtual void EntSlot10() {}
    virtual void EntSlot11() {}
    virtual void EntSlot12() {}
    virtual void EntSlot13() {}
    virtual void EntSlot14() {}
    virtual void EntSlot15() {}
    virtual void EntSlot16() {}
    virtual void EntSlot17() {}
    virtual void EntSlot18() {}
    virtual void EntSlot19() {}
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nIdx, ChangeAccessorFieldPathIndex_t path); // slot 20 (+0xa0)

    uint64_t m_aModelFields[(0x638 - 8) / 8];
};
static_assert(sizeof(CBaseModelEntity15) == 0x638, "CBaseModelEntity15 size");

class CPointWorldText : public CBaseModelEntity15 {
public:
    typedef CPointWorldText ThisClass;

    char m_messageText[512];                             // +0x638..+0x837
    char m_FontName[64];                                 // +0x838..+0x877
    CNetworkVar(bool, m_bEnabled);                       // +0x878
    CNetworkVar(bool, m_bFullbright);                    // +0x879
    CNetworkVar(float, m_flWorldUnitsPerPx);             // +0x87c
    CNetworkVar(float, m_flFontSize);                    // +0x880
    CNetworkVar(float, m_flDepthOffset);                 // +0x884
    CNetworkVar(uint32_t, m_Color);                      // +0x888
    CNetworkVar(int32_t, m_nJustifyHorizontal);          // +0x88c
    CNetworkVar(int32_t, m_nJustifyVertical);            // +0x890
    CNetworkVar(int32_t, m_nReorientMode);               // +0x894

    CPointWorldText()
    {
        m_flDepthOffset = 0.125f;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct JustifyHFieldTag {};
        struct JustifyVFieldTag {};
        struct ReorientFieldTag {};
        SchemaAtomicTypeStorage<JustifyHFieldTag>::s_pType =
            pScope->FindType_DeclaredEnum("PointWorldTextJustifyHorizontal_t");
        SchemaAtomicTypeStorage<JustifyVFieldTag>::s_pType =
            pScope->FindType_DeclaredEnum("PointWorldTextJustifyVertical_t");
        SchemaAtomicTypeStorage<ReorientFieldTag>::s_pType =
            pScope->FindType_DeclaredEnum("PointWorldTextReorientMode_t");
    }
};
static_assert(sizeof(CPointWorldText) == 0x898, "CPointWorldText size");

template void* SchemaClassBindingNoCopyOpsWithFieldTypes<CDACGameConstants>(int, void*, const void*);
template void* SchemaClassBindingDeleteOpsWithFieldTypes<CDACShopUnitState>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CPointWorldText>(int, void*, const void*);
