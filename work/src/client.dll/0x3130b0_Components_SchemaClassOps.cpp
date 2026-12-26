// src: RTTI .?AVCHitboxComponent@@, .?AVCRenderComponent@@ (both : CEntityComponent; mac552 typeinfo the same base lists);
//      schema CHitboxComponent (sizeof 0x18), CRenderComponent (0xa8) in work/schemas/client.dll.json.
// Schema class ops of two entity components (ops 1..6; binding through the virtual Schema_DynamicBinding of slot 0; op 3
// is `delete` of a class with a non-virtual destructor: null test, destructor, sized free):
//   client.dll:0x3130b0 (252 B) CHitboxComponent: inline constructor (vtable, table index -1), member-wise copy, the
//                     out-of-line destructor client.dll:0x24ccd0.
//   client.dll:0x313830 (480 B) CRenderComponent: out-of-line constructor 0x252630 and copy assignment 0x313a10; the
//                     empty user destructor is expanded in ops 3 / 5 (vtable re-store, interpolated-variable destructor
//                     0x2590a0, callback vector purge).
// The sized free is the out-of-line `operator delete(void*, size_t)`, hence the define below.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualValueClassDeleteOps<CHitboxComponent>(int, void*, const void*);
template void* SchemaVirtualValueClassDeleteOps<CRenderComponent>(int, void*, const void*);
