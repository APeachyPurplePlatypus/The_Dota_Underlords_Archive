// src: client.dll SchemaClassOps Batch 6 R16 (LTCG /GL):
//      0x69ab00 SchemaClassBindingNoCopyOpsWithFieldTypes<CDACGameConstants> (720 B)
// Recipe: game area, 14.29.30148 valve /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/networkvar.h"
#include "source2/schemasystem/schema_class_binding.h"
#include "source2/tier1/utlvector.h"

template <typename T>
struct CSchemaUtlVectorManipulatorR16 : public ISchemaCollectionManipulator {
    int GetCount(void*) override;
    void* GetElement(void*, int) override;
    void Swap(void*, int, int) override;
    void InsertBefore(void*, int, int) override;
    void RemoveMultiple(void*, int, int) override;
    void SetCount(void*, int) override;
    static CSchemaUtlVectorManipulatorR16<T> s_Manipulator;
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

namespace google {
namespace protobuf {
class Closure {
public:
    virtual ~Closure(); // src: client.dll:0x996ec0 (base dtor resets vptr)
    virtual void Run() = 0;
};

typedef int64_t ProtobufOnceType;
void GoogleOnceInitImpl(ProtobufOnceType* once, Closure* closure); // src: client.dll:0x9bea60

namespace internal {
class FunctionClosure0 : public Closure {
public:
    typedef void (*FunctionType)();
    FunctionClosure0(FunctionType function, bool self_deleting)
        : function_(function), self_deleting_(self_deleting) {}
    ~FunctionClosure0() override; // src: client.dll:0x996ec0
    void Run() override;
private:
    FunctionType function_;
    bool self_deleting_;
};
} // namespace internal
} // namespace protobuf
} // namespace google

struct TierChancePerHeroRank {
    int32_t m_aChances[5];
};
static_assert(sizeof(TierChancePerHeroRank) == 0x14, "TierChancePerHeroRank size");

struct ProtoHasBitsR16 {
    uint32_t m_aBits[1];
    ProtoHasBitsR16() { memset(m_aBits, 0, sizeof(m_aBits)); }
};

class CMsgGameModeSettings {
public:
    virtual void* ProtoSlot0() { return nullptr; }

    static CMsgGameModeSettings s_DefaultInstance;               // src: client.dll:0x11388d0
    static google::protobuf::ProtobufOnceType s_InitOnce;        // src: client.dll:0x118ac00
    static void InitDefaultInstance();                           // src: client.dll:0x42fe50

    uint64_t m_pInternalMetadata; // +0x08
    ProtoHasBitsR16 m_HasBits;    // +0x10
    int32_t m_nCachedSize;        // +0x14
    uint64_t m_ullReserved;       // +0x18
    int32_t m_nExtraState;        // +0x20

    inline CMsgGameModeSettings()
        : m_pInternalMetadata(0)
    {
        if (this != &s_DefaultInstance) {
            // volatile: protobuf GoogleOnceInit performs an atomic/relaxed load of s_InitOnce
            google::protobuf::ProtobufOnceType state =
                *static_cast<const volatile google::protobuf::ProtobufOnceType*>(&s_InitOnce); // volatile: protobuf GoogleOnceInit atomic load
            if (state != 2) {
                google::protobuf::internal::FunctionClosure0 closure(&InitDefaultInstance, false);
                google::protobuf::GoogleOnceInitImpl(&s_InitOnce, &closure);
            }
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

    ~CDACGameConstants(); // src: client.dll:0x69a450

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        SchemaClassFieldStorage<CDACGameConstants>::s_Fields[0].m_pSchemaType =
            pScope->FindType_Atomic("CMsgGameModeSettings", 0x28, 8);
        CSchemaType* pTierType = pScope->FindType_DeclaredClass("TierChancePerHeroRank");
        SchemaClassFieldStorage<CDACGameConstants>::s_Fields[2].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
            "CUtlVector", 0x18, 8, 0x14, pTierType,
            &CSchemaUtlVectorManipulatorR16<TierChancePerHeroRank>::s_Manipulator);
    }
};
static_assert(sizeof(CDACGameConstants) == 0x98, "CDACGameConstants size");

template void* SchemaClassBindingNoCopyOpsWithFieldTypes<CDACGameConstants>(int, void*, const void*);
