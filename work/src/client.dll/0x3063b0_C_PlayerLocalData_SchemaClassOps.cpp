// src: RTTI .?AUC_PlayerLocalData@@; schema C_PlayerLocalData (sizeof 0x1e8) in work/schemas/client.dll.json; str
//      "audioparams_t", "C_PostProcessingVolume", "CHandle", "CUtlVector".
// client.dll:0x3063b0 (476 B): schema class ops of C_PlayerLocalData (ops 0..6). Constructor (owner argument defaulted to
// null), copy assignment and the non-virtual destructor are out of line; op 0 registers the two area-bit arrays, the
// audio parameters and the post-processing volume handles (fields 1, 2, 24, 25); op 6 is the virtual binding of slot 0.
// The sized free is the out-of-line `operator delete(void*, size_t)`, hence the define below.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

class C_PostProcessingVolume;

inline void C_PlayerLocalData::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<C_PlayerLocalData> Fields_t;
    CSchemaType* pAreaBit = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_UINT8);
    Fields_t::s_Fields[1].m_pSchemaType = pScope->FindType_FixedArray(pAreaBit, 32, sizeof(uint8_t), alignof(uint8_t));
    CSchemaType* pPortalBit = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_UINT8);
    Fields_t::s_Fields[2].m_pSchemaType = pScope->FindType_FixedArray(pPortalBit, 24, sizeof(uint8_t), alignof(uint8_t));
    Fields_t::s_Fields[24].m_pSchemaType = pScope->FindType_DeclaredClass("audioparams_t");
    CSchemaType* pVolume = pScope->FindType_DeclaredClass("C_PostProcessingVolume");
    CSchemaType* pHandle = pScope->FindType_AtomicT("CHandle", sizeof(CHandle<C_PostProcessingVolume>),
                                                    alignof(CHandle<C_PostProcessingVolume>), pVolume);
    Fields_t::s_Fields[25].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<CHandle<C_PostProcessingVolume> >), alignof(CUtlVector<CHandle<C_PostProcessingVolume> >),
        sizeof(CHandle<C_PostProcessingVolume>), pHandle,
        &CSchemaUtlVectorManipulator<CUtlVector<CHandle<C_PostProcessingVolume> >, CHandle<C_PostProcessingVolume> >::s_Manipulator);
}

template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<C_PlayerLocalData>(int, void*, const void*);
