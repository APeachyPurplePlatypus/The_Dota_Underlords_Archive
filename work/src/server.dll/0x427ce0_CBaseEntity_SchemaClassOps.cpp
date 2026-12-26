// src: RTTI (.?AVCBaseEntity@@), str "CBodyComponent", "CNetworkTransmitComponent", "thinkfunc_t",
//      "ResponseContext_t", "MoveCollide_t", "CNetworkVelocityVector", "gender_t",
//      schema CBaseEntity (sizeof 0x440); server.dll:0x427ce0 (524 B, 3 chunks)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"
#include "source2/entity_thinkfunc.h"
#include "source2/schemasystem/schema_class_binding.h"

struct ResponseContext_t {
    CUtlSymbolLarge m_iszName;
    CUtlSymbolLarge m_iszValue;
    float m_fExpirationTime;
};
static_assert(sizeof(ResponseContext_t) == 0x18, "ResponseContext_t size");

template <typename T>
struct SchemaFieldRegistrar;

template <>
struct SchemaFieldRegistrar<CBaseEntity> {
    static void Register(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pBody = pScope->FindType_DeclaredClass("CBodyComponent");
        SchemaClassFieldStorage<CBaseEntity>::s_Fields[0].m_pSchemaType = pScope->FindType_Ptr(pBody);

        SchemaClassFieldStorage<CBaseEntity>::s_Fields[1].m_pSchemaType =
            pScope->FindType_DeclaredClass("CNetworkTransmitComponent");

        CSchemaType* pThink = pScope->FindType_DeclaredClass("thinkfunc_t");
        SchemaClassFieldStorage<CBaseEntity>::s_Fields[2].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector",
                sizeof(CUtlVector<thinkfunc_t>),
                alignof(CUtlVector<thinkfunc_t>),
                sizeof(thinkfunc_t),
                pThink,
                &CSchemaUtlVectorManipulator<CUtlVector<thinkfunc_t>, thinkfunc_t>::s_Manipulator);

        CSchemaType* pResp = pScope->FindType_DeclaredClass("ResponseContext_t");
        SchemaClassFieldStorage<CBaseEntity>::s_Fields[8].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector",
                sizeof(CUtlVector<ResponseContext_t>),
                alignof(CUtlVector<ResponseContext_t>),
                sizeof(ResponseContext_t),
                pResp,
                &CSchemaUtlVectorManipulator<CUtlVector<ResponseContext_t>, ResponseContext_t>::s_Manipulator);

        SchemaClassFieldStorage<CBaseEntity>::s_Fields[16].m_pSchemaType =
            pScope->FindType_DeclaredEnum("MoveCollide_t");

        SchemaClassFieldStorage<CBaseEntity>::s_Fields[42].m_pSchemaType =
            pScope->FindType_DeclaredClass("CNetworkVelocityVector");

        SchemaClassFieldStorage<CBaseEntity>::s_Fields[52].m_pSchemaType =
            pScope->FindType_DeclaredEnum("gender_t");

        SchemaClassFieldStorage<CBaseEntity>::s_Fields[65].m_pSchemaType =
            pScope->FindType_Bitfield();
    }
};

template <typename T>
void* SchemaVirtualClassOpsWithRegistrar(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;
        SchemaFieldRegistrar<T>::Register(pScope);
        return pDst;
    }
    case 2:
        return SchemaClassNew<T>();
    case 3:
        delete static_cast<T*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<T>(pDst);
    case 5:
        static_cast<T*>(pDst)->~T();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<T*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}

template void* SchemaVirtualClassOpsWithRegistrar<CBaseEntity>(int, void*, const void*);
