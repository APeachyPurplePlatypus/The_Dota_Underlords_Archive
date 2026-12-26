// src: schema sSpiritInfo (server.dll class binding 0x114ee50, sizeof 0x58), sGlaiveInfo (0x1142f30, sizeof 0x20);
//      str "CDAC_NPC".
// Schema class ops of the two per-projectile records of the DAC abilities (copyable value classes, static binding):
// explicit instantiations of the shared templates.
//   server.dll:0x315450 (484 B) sSpiritInfo: op 0 registers `CDAC_NPC*` for fields 5 (pTarget) and 8 (pSpirit);
//                                op 1 copies the five vectors float by float.
//   server.dll:0x1833a0 (556 B) sGlaiveInfo: op 3 is `delete` of a class with a non-trivial destructor (null test,
//                                the CUtlVector destructor, sized free).
// The sized free is the out-of-line `operator delete(void*, size_t)` (server.dll:0xb7f090), hence the define below.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_dac_ability_infos.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void sSpiritInfo::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pTargetClass = pScope->FindType_DeclaredClass("CDAC_NPC");
    SchemaClassFieldStorage<sSpiritInfo>::s_Fields[5].m_pSchemaType = pScope->FindType_Ptr(pTargetClass);
    CSchemaType* pSpiritClass = pScope->FindType_DeclaredClass("CDAC_NPC");
    SchemaClassFieldStorage<sSpiritInfo>::s_Fields[8].m_pSchemaType = pScope->FindType_Ptr(pSpiritClass);
}

template void* SchemaClassBindingOpsWithFieldTypes<sSpiritInfo>(int, void*, const void*);
template void* SchemaClassBindingDeleteOps<sGlaiveInfo>(int, void*, const void*);
