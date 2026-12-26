// src: schema CDACUnitState (server.dll class binding 0x113d860, 0x50 B, 19 fields);
//      str "DACBoardPosition_t", "ConstDACUnitDefPtrAlias"
// server.dll:0x0b8640 (412 B) schema class ops of CDACUnitState (copyable value class, ops 0..6).
#include "source2/dac_unit_state.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void CDACUnitState::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaAtomicTypeStorage<DACBoardPosition_t>::s_pType = pScope->FindType_DeclaredClass("DACBoardPosition_t");
    SchemaAtomicTypeStorage<ConstDACUnitDefPtrAlias>::s_pType =
        pScope->FindType_Atomic("ConstDACUnitDefPtrAlias", sizeof(ConstDACUnitDefPtrAlias), alignof(ConstDACUnitDefPtrAlias));
}

template void* SchemaClassBindingOpsWithFieldTypes<CDACUnitState>(int, void*, const void*);
