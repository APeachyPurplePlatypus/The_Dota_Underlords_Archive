// src: RTTI .?AVC_DACGameRulesProxy@@; schema class binding C_DACGameRulesProxy (sizeof 0x4e0, m_pGameRules);
//      str "C_SingleplayRules"
// client.dll:0x69bae0 (404 B) schema class ops of C_DACGameRulesProxy (ops 0, 2..6). Op 0 registers the type of the
// one templated field: a pointer to the declared class C_SingleplayRules.
#include "source2/client_dac_gamerules_proxy.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void C_DACGameRulesProxy::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    CSchemaType* pClass = pScope->FindType_DeclaredClass("C_SingleplayRules");
    SchemaAtomicTypeStorage<C_SingleplayRules*>::s_pType = pScope->FindType_Ptr(pClass);
}

template void* SchemaVirtualClassOpsWithFieldTypes<C_DACGameRulesProxy>(int, void*, const void*);
