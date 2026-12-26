// src: schema server.dll.json TransitioningLayer_t (0x60); vtable server.dll:0xe2e448
// server.dll:0x3e0600 (203 B): schema class ops (virtual binding of slot 0, trivial destructor) of TransitioningLayer_t. Op 1 calls
// the memberwise copy assignment (0x3e53a0), ops 2 and 4 inline the implicit constructor around that of m_op (0x783800).
#define GAME_DLL
#include "source2/server_sequence_transitioner.h"
#include "source2/schemasystem/schema_class_binding.h"

template void* SchemaVirtualValueClassOps<TransitioningLayer_t>(int, void*, const void*);
