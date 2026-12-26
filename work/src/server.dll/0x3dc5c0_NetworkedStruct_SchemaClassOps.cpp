// src: schema CEffectData (server.dll class binding 0x115dd30), TonemapParameters_t (0x115faa0); constructors
//      server.dll:0x3a3400 / 0x3df3b0, copy assignments 0x3dc680 / 0x3ddf20.
// Schema class ops of two embedded networked structs (copyable value classes without field types, ops 1..6; the
// constructor and the assignment are out of line): explicit instantiations of the shared template.
//   server.dll:0x3dc5c0 (188 B) CEffectData
//   server.dll:0x3dde60 (188 B) TonemapParameters_t
#include "source2/effect_dispatch_data.h"
#include "source2/tonemap_parameters.h"
#include "source2/schema_class_ops.h"

template void* SchemaClassBindingOps<CEffectData>(int, void*, const void*);
template void* SchemaClassBindingOps<TonemapParameters_t>(int, void*, const void*);
