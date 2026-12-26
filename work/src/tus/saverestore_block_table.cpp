// src: disasm server.dll:0x76e980 / client.dll:0x721ca0 (~CSaveBlockTableEntry, 5ch 294 B x2);
//      called by CSaveContextMap cleanup (server.dll:0x76c601, operator delete size 0xa8).
// Reconstructed Source 2 SaveRestore block table entry destructor.
// Compiler: MSVC 14.29.30037 (`--profile valve -- /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/saverestore_block_table.h"

// server.dll:0x76e980 / client.dll:0x721ca0 (5ch, 294 B x2)
CSaveBlockTableEntry::~CSaveBlockTableEntry() {}
