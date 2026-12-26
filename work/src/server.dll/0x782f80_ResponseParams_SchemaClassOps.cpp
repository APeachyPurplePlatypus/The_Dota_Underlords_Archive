// src: schema ResponseParams (server.dll, sizeof 0x20: odds, flags, soundlevel, m_pFollowup + four float16 intervals);
//      public Source SDK game/shared/response_types.h (constructor), mathlib/compressed_vector.h (float16).
// server.dll:0x782f80 (580 B) schema class ops of the value class ResponseParams (ops 1..6, static binding): ops 2 and 4
// carry the SDK constructor (flags, odds = 100, six interval halves, soundlevel, the predelay halves, m_pFollowup).
// server.dll:0x6e3dd0 (366 B) float16_with_assign::operator=(const float&), the out-of-line copy the constructor calls.
#include "source2/response_types.h"
#include "source2/schema_class_ops.h"

template void* SchemaClassBindingOps<ResponseParams>(int, void*, const void*);
