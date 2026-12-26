// src: server.dll SchemaClassOps Wave 14 (std, 2 canonical 14.29.30148 funcs = 1,304 B):
//      0x994ba0 SchemaVirtualValueClassDeleteOpsWithFieldTypes<CAttributeManager> (680 B)
//      0x0b9f70 SchemaClassBindingDeleteOpsWithFieldTypes<CDACTurboShopOfferingState> (624 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/networkvar.h"
#include "source2/schemasystem/schema_class_binding.h"
#include "source2/tier1/utlvector.h"

struct CHandleInit14 {
    int32_t m_Index;
    CHandleInit14() : m_Index(-1) {}
};

struct CAttributeManagerCachedFloat14 {
    uint64_t m_aData[3];
};
static_assert(sizeof(CAttributeManagerCachedFloat14) == 0x18, "CAttributeManagerCachedFloat14 size");

template <typename T>
struct CSchemaUtlVectorManipulator14 : public ISchemaCollectionManipulator {
    int GetCount(void*) override;
    void* GetElement(void*, int) override;
    void Swap(void*, int, int) override;
    void InsertBefore(void*, int, int) override;
    void RemoveMultiple(void*, int, int) override;
    void SetCount(void*, int) override;
    static CSchemaUtlVectorManipulator14<T> s_Manipulator;
};

// ============================================================================
// 1. server.dll:0x994ba0 (680 B) — CAttributeManager
// ============================================================================
class CAttributeManager {
public:
    typedef CAttributeManager ThisClass;

    virtual void* Schema_DynamicBinding() { return nullptr; }                                                 // slot 0 (+0x00)
    virtual void AttrMgrSlot1() {}                                                                            // slot 1 (+0x08)
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nIdx, ChangeAccessorFieldPathIndex_t path) {} // slot 2 (+0x10)
    virtual void AttrMgrSlot3() {}                                                                            // slot 3 (+0x18)
    virtual void AttrMgrSlot4() {}                                                                            // slot 4 (+0x20)
    virtual ~CAttributeManager() {}                                                                           // slot 5 (+0x28)

    CAttributeManager& operator=(const CAttributeManager& src); // src: server.dll:0x9db050

    CUtlVector<int32_t> m_Providers;                            // +0x08..+0x1f
    CUtlVector<int32_t> m_Receivers;                            // +0x20..+0x37
    CNetworkVar(int32_t, m_iReapplyProvisionParity);            // +0x38
    CHandleInit14 m_hOuter;                                     // +0x3c
    bool m_bPreventLoopback;                                    // +0x40
    CNetworkVar(int32_t, m_ProviderType);                       // +0x44
    CUtlVector<CAttributeManagerCachedFloat14> m_CachedResults; // +0x48..+0x5f
    int32_t m_iOldReapplyProvisionParity;                       // +0x60

    CAttributeManager()
    {
        m_iReapplyProvisionParity = 0;
        m_bPreventLoopback = false;
        m_ProviderType = 0;
        m_iOldReapplyProvisionParity = 0;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct ProviderTypeFieldTag {};
        struct CachedResultsFieldTag {};
        SchemaAtomicTypeStorage<ProviderTypeFieldTag>::s_pType =
            pScope->FindType_DeclaredEnum("attributeprovidertypes_t");
        CSchemaType* pCachedType = pScope->FindType_DeclaredClass("CAttributeManager::cached_attribute_float_t");
        SchemaAtomicTypeStorage<CachedResultsFieldTag>::s_pType = pScope->FindType_AtomicCollectionOfT(
            "CUtlVector", 0x18, 8, 0x18, pCachedType,
            &CSchemaUtlVectorManipulator14<CAttributeManagerCachedFloat14>::s_Manipulator);
    }
};
static_assert(sizeof(CAttributeManager) == 0x68, "CAttributeManager size");

// ============================================================================
// 2. server.dll:0x0b9f70 (624 B) — CDACTurboShopOfferingState
// ============================================================================
struct CDACTurboShopOfferingState {
    CUtlVectorFixed<int32_t, 4> m_vecKeywords; // +0x00..+0x13
    CUtlVectorFixed<int32_t, 5> m_vecUnits;    // +0x14..+0x2b

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct KeywordsFieldTag {};
        struct UnitsFieldTag {};
        CSchemaType* pKwType = pScope->FindType_Atomic("EUnitKeyword", 4, 4);
        SchemaAtomicTypeStorage<KeywordsFieldTag>::s_pType =
            pScope->FindType_AtomicT("CUtlVectorFixed", 0x14, 4, pKwType);
        CSchemaType* pIntType = pScope->FindType_DeclaredBuiltin(7);
        SchemaAtomicTypeStorage<UnitsFieldTag>::s_pType =
            pScope->FindType_AtomicT("CUtlVectorFixed", 0x18, 4, pIntType);
    }
};
static_assert(sizeof(CDACTurboShopOfferingState) == 0x2c, "CDACTurboShopOfferingState size");

template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<CAttributeManager>(int, void*, const void*);
template void* SchemaClassBindingDeleteOpsWithFieldTypes<CDACTurboShopOfferingState>(int, void*, const void*);
