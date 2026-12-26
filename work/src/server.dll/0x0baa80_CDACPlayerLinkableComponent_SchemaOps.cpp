// src: schema class binding of CDACPlayerLinkableComponent (sizeof 0x20, one field, m_vecParentPlayerSlots +0x08); str
//      "PlayerSlot_t", "CUtlVector". The class is abstract to the schema: only the ops 0 (field types) and 6 (dynamic
//      binding) have a body.
#include "source2/server_gamemodes.h"
#include "source2/schemasystem/schema_class_binding.h"

static inline void RegisterLinkableComponentFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pElement = pScope->FindType_DeclaredClass("PlayerSlot_t");
    SchemaAtomicTypeStorage<CUtlVector<PlayerSlot_t> >::s_pType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<PlayerSlot_t>), alignof(CUtlVector<PlayerSlot_t>), sizeof(PlayerSlot_t), pElement,
        &CSchemaUtlVectorManipulator<CUtlVector<PlayerSlot_t>, PlayerSlot_t>::s_Manipulator);
}

// server.dll:0x0baa80
void* CDACPlayerLinkableComponent_SchemaClassOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 0:
        RegisterLinkableComponentFieldTypes(static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope);
        return pDst;
    case 6:
        return static_cast<CDACPlayerLinkableComponent*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}
