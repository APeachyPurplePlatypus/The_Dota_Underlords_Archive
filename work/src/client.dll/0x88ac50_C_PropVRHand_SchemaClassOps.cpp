// src: RTTI .?AVC_PropVRHand@@; schema C_PropVRHand (sizeof 0x1048) in work/schemas/client.dll.json;
//      binding table client.dll:.data+0x6f038 -> ops client.dll:0x88ac50 (476 B, 3 chunks);
//      out-of-line ctor client.dll:0x88ae30;
//      str "C_BaseVRHandAttachment", "CHandle", "CUtlVector", "CInteractionManager", "eLiteralHandType".
//      SchemaVirtualClassOpsWithFieldTypes<C_PropVRHand> (ops 0, 2..6).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/client_prop_vr_hand.h"
#include "source2/schemasystem/schema_class_binding.h"
#include "source2/tier1/utlvector.h"

class C_BaseVRHandAttachment;

class C_PropVRHandOps : public C_PropVRHand {
public:
    C_PropVRHandOps(); // src: client.dll:0x88ae30 (C_PropVRHand::C_PropVRHand)

    // noinline: forceinline, expanded in op 0 of client.dll:0x88ac50
    static __forceinline void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        typedef SchemaClassFieldStorage<C_PropVRHand> Fields_t;
        typedef CUtlVector<CHandle<C_BaseVRHandAttachment>> AttachVec_t;

        CSchemaType* pAttachCls0 = pScope->FindType_DeclaredClass("C_BaseVRHandAttachment");
        Fields_t::s_Fields[0].m_pSchemaType =
            pScope->FindType_AtomicT("CHandle", sizeof(CHandle<C_BaseVRHandAttachment>),
                                     alignof(CHandle<C_BaseVRHandAttachment>), pAttachCls0);

        Fields_t::s_Fields[4].m_pSchemaType = pScope->FindType_DeclaredBuiltin(8);

        CSchemaType* pUint8 = pScope->FindType_DeclaredBuiltin(4);
        Fields_t::s_Fields[5].m_pSchemaType = pScope->FindType_FixedArray(pUint8, 64, 1, 1);

        CSchemaType* pAttachCls6 = pScope->FindType_DeclaredClass("C_BaseVRHandAttachment");
        CSchemaType* pAttachHandle =
            pScope->FindType_AtomicT("CHandle", sizeof(CHandle<C_BaseVRHandAttachment>),
                                     alignof(CHandle<C_BaseVRHandAttachment>), pAttachCls6);
        Fields_t::s_Fields[6].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
            "CUtlVector", sizeof(AttachVec_t), alignof(AttachVec_t),
            sizeof(CHandle<C_BaseVRHandAttachment>), pAttachHandle,
            &CSchemaUtlVectorManipulator<AttachVec_t, CHandle<C_BaseVRHandAttachment>>::s_Manipulator);

        Fields_t::s_Fields[31].m_pSchemaType = pScope->FindType_DeclaredClass("CInteractionManager");
        Fields_t::s_Fields[39].m_pSchemaType = pScope->FindType_DeclaredEnum("eLiteralHandType");
    }
};
static_assert(sizeof(C_PropVRHandOps) == 0x1048, "C_PropVRHand size");

template void* SchemaVirtualClassOpsWithFieldTypes<C_PropVRHandOps>(int, void*, const void*);
