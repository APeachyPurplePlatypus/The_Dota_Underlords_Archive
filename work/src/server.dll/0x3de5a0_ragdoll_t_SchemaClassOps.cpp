// src: str "ragdollelement_t", "CUtlVector", schema ragdoll_t (sizeof 0x38, rva 0x115f410),
//      ragdollelement_t (sizeof 0x28); server.dll:0x3de5a0 (584 B, 5 chunks)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/game_vector_element_types.h"
#include "source2/tier1_containers.h"
#include "source2/schemasystem/schema_class_binding.h"

template <> CUtlVector<ragdollelement_t>& CUtlVector<ragdollelement_t>::operator=(const CUtlVector<ragdollelement_t>& other); // src: server.dll:0x3de8c0
template <> int CUtlVector<int32_t>::InsertMultipleBefore(int elem, int num); // src: server.dll:0x0c3150

struct ragdoll_t {
    ~ragdoll_t(); // src: server.dll:0x3de7f0

    CUtlVector<ragdollelement_t> list; // +0x00
    CUtlVector<int32_t> boneIndex;     // +0x18
    bool allowStretch;                 // +0x30
    bool unused;                       // +0x31

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pElem = pScope->FindType_DeclaredClass("ragdollelement_t");
        SchemaClassFieldStorage<ragdoll_t>::s_Fields[0].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector",
                sizeof(CUtlVector<ragdollelement_t>),
                alignof(CUtlVector<ragdollelement_t>),
                sizeof(ragdollelement_t),
                pElem,
                &CSchemaUtlVectorManipulator<CUtlVector<ragdollelement_t>, ragdollelement_t>::s_Manipulator);
    }
};
static_assert(offsetof(ragdoll_t, boneIndex) == 0x18, "ragdoll_t::boneIndex");
static_assert(offsetof(ragdoll_t, allowStretch) == 0x30, "ragdoll_t::allowStretch");
static_assert(sizeof(ragdoll_t) == 0x38, "ragdoll_t size");

template void* SchemaClassBindingDeleteOpsWithFieldTypes<ragdoll_t>(int, void*, const void*);
