// src: schema class binding "constraint_axislimit_t" (ops function stored at binding +0x68: work/cal/so1/symmap_server.dll.json,
//      symmap_client.dll.json); struct from the schema (server_phys_hinge.h: 4 floats, 0x10 B).
// Schema class ops (ops 1..6: copy, new, delete + sized free, construct, destruct, static binding) of the hinge axis-limit
// value struct. The same function is linked into both game modules:
//   server.dll:0x6d77c0 (148 B)   client.dll:0x5b9c20 (148 B)
#include "source2/server_phys_hinge.h"
#include "source2/schema_class_ops.h"

template void* SchemaClassBindingOps<constraint_axislimit_t>(int, void*, const void*);
