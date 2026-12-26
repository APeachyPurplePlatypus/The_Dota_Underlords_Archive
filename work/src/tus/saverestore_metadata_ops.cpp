// src: disasm server.dll:0x76b570 / client.dll:0x71dbe0 (~CSaveMetadataBlock, 7ch 285 B x2),
//             server.dll:0x76c6e0 / client.dll:0x71ee90 (~CUtlVectorKV3<CSaveContextRecord>, 3ch 231 B x2).
// Reconstructed Source 2 SaveRestore metadata block & save-context record vector destructors.
// Compiler: MSVC 14.29.30037 (`--profile valve -- /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/saverestore_metadata_ops.h"

// server.dll:0x76c6e0 / client.dll:0x71ee90 (3ch, 231 B x2)
template CUtlVectorKV3<CSaveContextRecord>::~CUtlVectorKV3();

// server.dll:0x76b570 / client.dll:0x71dbe0 (7ch, 285 B x2)
CSaveMetadataBlock::~CSaveMetadataBlock() {}
