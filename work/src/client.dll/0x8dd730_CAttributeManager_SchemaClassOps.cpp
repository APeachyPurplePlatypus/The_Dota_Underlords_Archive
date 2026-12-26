// src: RTTI .?AVCAttributeManager@@; schema CAttributeManager (sizeof 0x68) in work/schemas/client.dll.json;
//      binding table client.dll:.data+0x79328 (0x10a4328) -> ops client.dll:0x8dd730 (476 B);
//      str "attributeprovidertypes_t", "CAttributeManager::cached_attribute_float_t", "CUtlVector".
//      SchemaVirtualValueClassDeleteOpsWithFieldTypes<CAttributeManager> (ops 0..6).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/schemasystem/schema_class_binding.h"
#include "source2/networkvar.h"
#include "source2/tier1/utlvector.h"

class C_BaseEntity;

template <typename T>
class CHandle {
public:
    CHandle() : m_Index(0xffffffffu) {}
    uint32_t m_Index;
};

class CAttributeManager {
public:
    struct cached_attribute_float_t {
        float flIn;              // +0x00
        const char* iAttribHook; // +0x08
        float flOut;             // +0x10
        uint32_t m_nAlign14;     // +0x14
    };
    static_assert(sizeof(cached_attribute_float_t) == 0x18, "cached_attribute_float_t size");

    CAttributeManager()
        : m_Providers()
        , m_Receivers()
        , m_iReapplyProvisionParity()
        , m_hOuter()
        , m_ProviderType(0)
        , m_CachedResults()
    {
        m_iReapplyProvisionParity = 0;
        m_bPreventLoopback = false;
        m_iOldReapplyProvisionParity = 0;
    }

    CAttributeManager& operator=(const CAttributeManager& rhs); // src: client.dll:0x8dd910

    virtual void* Schema_DynamicBinding() const; // slot 0
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual ~CAttributeManager(); // slot 5 (+0x28)

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope);

    CUtlVector<CHandle<C_BaseEntity>> m_Providers;         // +0x08
    CUtlVector<CHandle<C_BaseEntity>> m_Receivers;         // +0x20
    CNetworkVariableBase<int32_t> m_iReapplyProvisionParity; // +0x38
    CHandle<C_BaseEntity> m_hOuter;                        // +0x3c
    bool m_bPreventLoopback;                               // +0x40
    uint32_t m_ProviderType;                               // +0x44
    CUtlVector<cached_attribute_float_t> m_CachedResults;  // +0x48
    int32_t m_iOldReapplyProvisionParity;                  // +0x60
};
static_assert(sizeof(CAttributeManager) == 0x68, "CAttributeManager size");

// noinline: forceinline, expanded in op 0 of client.dll:0x8dd730
__forceinline void CAttributeManager::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<CAttributeManager> Fields_t;
    typedef CUtlVector<cached_attribute_float_t> CachedVec_t;
    Fields_t::s_Fields[5].m_pSchemaType = pScope->FindType_DeclaredEnum("attributeprovidertypes_t");
    CSchemaType* pElem = pScope->FindType_DeclaredClass("CAttributeManager::cached_attribute_float_t");
    Fields_t::s_Fields[6].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CachedVec_t), alignof(CachedVec_t),
        sizeof(cached_attribute_float_t), pElem,
        &CSchemaUtlVectorManipulator<CachedVec_t, cached_attribute_float_t>::s_Manipulator);
}

template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<CAttributeManager>(int, void*, const void*);
