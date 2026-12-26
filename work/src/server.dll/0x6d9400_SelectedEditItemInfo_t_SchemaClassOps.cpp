// src: str "SosEditItemInfo_t", "CUtlVector", schema SelectedEditItemInfo_t (sizeof 0x18, rva 0x1173090),
//      SosEditItemInfo_t (sizeof 0x30); server.dll:0x6d9400 (576 B, 5 chunks)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1_containers.h"
#include "source2/schemasystem/schema_class_binding.h"

struct SosEditItemInfo_t {
    uint32_t itemType;           // +0x00
    CUtlString itemName;         // +0x08
    CUtlString itemTypeName;     // +0x10
    uint64_t m_nSubType;         // +0x18
    CUtlString itemKVString;     // +0x20
    float itemPosX;              // +0x28
    float itemPosY;              // +0x2c

    SosEditItemInfo_t() : m_nSubType(0) {}
};
static_assert(sizeof(SosEditItemInfo_t) == 0x30, "SosEditItemInfo_t size");

template <> void CUtlVector<SosEditItemInfo_t>::SetCountNonDestructively(int count); // src: server.dll:0x6d9730
template <> CUtlVector<SosEditItemInfo_t>::~CUtlVector();                            // src: server.dll:0x6d9640

struct SelectedEditItemInfo_t {
    CUtlVector<SosEditItemInfo_t> m_EditItems; // +0x00

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pElem = pScope->FindType_DeclaredClass("SosEditItemInfo_t");
        SchemaClassFieldStorage<SelectedEditItemInfo_t>::s_Fields[0].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector",
                sizeof(CUtlVector<SosEditItemInfo_t>),
                alignof(CUtlVector<SosEditItemInfo_t>),
                sizeof(SosEditItemInfo_t),
                pElem,
                &CSchemaUtlVectorManipulator<CUtlVector<SosEditItemInfo_t>, SosEditItemInfo_t>::s_Manipulator);
    }
};
static_assert(sizeof(SelectedEditItemInfo_t) == 0x18, "SelectedEditItemInfo_t size");

template void* SchemaClassBindingDeleteOpsWithFieldTypes<SelectedEditItemInfo_t>(int, void*, const void*);
