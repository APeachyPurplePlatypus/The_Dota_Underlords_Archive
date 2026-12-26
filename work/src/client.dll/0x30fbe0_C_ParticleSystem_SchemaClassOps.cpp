// src: RTTI (.?AVC_ParticleSystem@@), str "Vector", "C_BaseEntity", "CHandle", "CUtlSymbolLarge",
//      schema C_ParticleSystem (sizeof 0xb78, base C_BaseModelEntity 0x6e8); client.dll:0x30fbe0 (452 B, 3 chunks)
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_particle_system.h"
#include "source2/schemasystem/schema_class_binding.h"

// src: guess - generated schema class ops for C_ParticleSystem (ops 0, 2..6)
void* C_ParticleSystem_SchemaClassOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;

        CSchemaType* pVec = pScope->FindType_Atomic("Vector", sizeof(Vector), alignof(Vector));
        SchemaClassFieldStorage<C_ParticleSystem>::s_Fields[5].m_pSchemaType =
            pScope->FindType_FixedArray(pVec, 4, sizeof(Vector), alignof(Vector));

        CSchemaType* pU8 = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_UINT8);
        SchemaClassFieldStorage<C_ParticleSystem>::s_Fields[6].m_pSchemaType =
            pScope->FindType_FixedArray(pU8, 4, sizeof(uint8_t), alignof(uint8_t));

        CSchemaType* pEnt = pScope->FindType_DeclaredClass("C_BaseEntity");
        CSchemaType* pHandle = pScope->FindType_AtomicT("CHandle", sizeof(CHandle<C_BaseEntity>), alignof(CHandle<C_BaseEntity>), pEnt);
        SchemaClassFieldStorage<C_ParticleSystem>::s_Fields[7].m_pSchemaType =
            pScope->FindType_FixedArray(pHandle, 64, sizeof(CHandle<C_BaseEntity>), alignof(CHandle<C_BaseEntity>));

        CSchemaType* pSym = pScope->FindType_Atomic("CUtlSymbolLarge", sizeof(CUtlSymbolLarge), alignof(CUtlSymbolLarge));
        SchemaClassFieldStorage<C_ParticleSystem>::s_Fields[11].m_pSchemaType =
            pScope->FindType_FixedArray(pSym, 64, sizeof(CUtlSymbolLarge), alignof(CUtlSymbolLarge));

        return pDst;
    }
    case 2:
        return SchemaClassNew<C_ParticleSystem>();
    case 3:
        delete static_cast<C_ParticleSystem*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<C_ParticleSystem>(pDst);
    case 5:
        static_cast<C_ParticleSystem*>(pDst)->~C_ParticleSystem();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<C_ParticleSystem*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}
