// src: schema DACUnderdlordLoadout (server.dll class binding 0x113db30), CDACUnderlordPickerOfferingState (0x113d610),
//      DACItemSlot (0x113dbe0); str "UnderlordID_t", "ConstDACItemDefPtrAlias".
// Schema class ops of three small DAC value classes (copyable, ops 0..6): explicit instantiations of the shared
// template. Op 0 stores the resolved type of a field into that field's entry of the class's field table.
//   server.dll:0x0b8550 (228 B) DACUnderdlordLoadout
//   server.dll:0x0ba1e0 (228 B) CDACUnderlordPickerOfferingState
//   server.dll:0x0b82e0 (244 B) DACItemSlot
#include "source2/dac_shareddefs.h"
#include "source2/schemasystem/schema_class_binding.h"

inline void DACUnderdlordLoadout::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<DACUnderdlordLoadout>::s_Fields[0].m_pSchemaType = pScope->FindType_DeclaredClass("UnderlordID_t");
}

inline void CDACUnderlordPickerOfferingState::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<CDACUnderlordPickerOfferingState>::s_Fields[0].m_pSchemaType =
        pScope->FindType_DeclaredClass("UnderlordID_t");
}

inline void DACItemSlot::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<DACItemSlot>::s_Fields[0].m_pSchemaType =
        pScope->FindType_Atomic("ConstDACItemDefPtrAlias", sizeof(ConstDACItemDefPtrAlias), alignof(ConstDACItemDefPtrAlias));
}

template void* SchemaClassBindingOpsWithFieldTypes<DACUnderdlordLoadout>(int, void*, const void*);
template void* SchemaClassBindingOpsWithFieldTypes<CDACUnderlordPickerOfferingState>(int, void*, const void*);
template void* SchemaClassBindingOpsWithFieldTypes<DACItemSlot>(int, void*, const void*);
