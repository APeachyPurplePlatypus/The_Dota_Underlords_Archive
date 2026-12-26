// server.dll:0x1885c0: schema class ops (ops 0, 2..6) of CDAC_Ability_Weaver_Shukuchi
// src: schema class binding of the same name (its class ops member points here); str "CDAC_NPC", "CUtlVector"
#include "source2/server_dac_ability_weaver_shukuchi.h"
#include "source2/schemasystem/schema_class_binding.h"

class CDAC_NPC;

inline void CDAC_Ability_Weaver_Shukuchi::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<CDAC_Ability_Weaver_Shukuchi> Fields_t;
    CSchemaType* pClass = pScope->FindType_DeclaredClass("CDAC_NPC");
    CSchemaType* pNPC = pScope->FindType_Ptr(pClass);
    Fields_t::s_Fields[2].m_pSchemaType = pScope->FindType_AtomicCollectionOfT(
        "CUtlVector", sizeof(CUtlVector<CDAC_NPC*>), alignof(CUtlVector<CDAC_NPC*>), sizeof(CDAC_NPC*), pNPC,
        &CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>::s_Manipulator);
}

template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Weaver_Shukuchi>(int, void*, const void*);
