// src: RTTI (.?AV?$CStackAnnotation@PEAVCEntityInstance@@PEAV1@PEAUEntityIOOutputDesc_t@@PEAV?$CVariantBase@VCVariantDefaultAllocator@@@@MXXXX@@);
//      schema (CEntityInstance +0x10 m_pEntity, CEntityIdentity +0x18 m_name, +0x20 m_designerName via entity_common.h);
//      str ("%s : \"%s\"[%s]", "%s : <NULL>", "%s : \"%s\"", "%s : <conversion failure>", "%s : <void>", "%s : %f");
//      disasm server.dll:0xb351d0 / client.dll:0xa6bac0 (395 B x2).
// Reconstructed Source 2 entity2 CStackAnnotation<...>::Format instantiation.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/entity2_stack_annotation.h"

// server.dll:0xb351d0 / client.dll:0xa6bac0 (395 B x2)
template class CStackAnnotation<
    CEntityInstance*,
    CEntityInstance*,
    EntityIOOutputDesc_t*,
    CVariantBase<CVariantDefaultAllocator>*,
    float>;
