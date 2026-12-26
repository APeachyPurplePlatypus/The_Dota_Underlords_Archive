// src: RTTI .?AVCFlexCycler@@, .?AVCFlexExpresserShim@@, .?AVCFlexExpresser@@; schema class bindings of the same names
//      (ops function at binding +0x68: work/cal/so1/symmap_server.dll.json); SDK genericactor.cpp / flex_expresser.cpp.
// Schema class ops (ops 2..6) of the CFlexCycler line (base constructor CBaseFlex() server.dll:0x7e6de0):
//   server.dll:0x43bc40 (194 B) CFlexCycler   0x44e870 (194 B) CFlexExpresserShim   0x44e950 (221 B) CFlexExpresser
#include "source2/server_entities.h"
#include "source2/server_flex_expresser.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualClassOps<CFlexCycler>(int, void*, const void*);
template void* SchemaVirtualClassOps<CFlexExpresserShim>(int, void*, const void*);
template void* SchemaVirtualClassOps<CFlexExpresser>(int, void*, const void*);
