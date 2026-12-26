#pragma once
// src: disasm server.dll:0x76b570 / client.dll:0x71dbe0 (~CSaveMetadataBlock, 7ch 285 B x2),
//             server.dll:0x76c6e0 / client.dll:0x71ee90 (~CUtlVectorKV3<CSaveContextRecord>, 3ch 231 B x2);
//      reads merged source2/saverestore_symbol_tables.h read-only.
// Source 2 SaveRestore metadata block & save-context record vector cleanup.

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/saverestore_symbol_tables.h"

// src: server.dll:0x76b591..0x76b5ba (0x50-byte metadata entry inside CSaveMetadataBlock::m_vecRecords)
struct CSaveMetadataRecord {
    CUtlStringSave m_sKey;     // +0x00 src: server.dll:0x76b5a7
    int64_t m_nTypeId;         // +0x08
    int64_t m_nOffset;         // +0x10
    int64_t m_nSize;           // +0x18
    int64_t m_nFlags;          // +0x20
    int64_t m_nVersion;        // +0x28
    int64_t m_nSchemaHash;     // +0x30
    int64_t m_nCount;          // +0x38
    int64_t m_nUserData;       // +0x40
    int64_t m_nReserved;       // +0x48
};
static_assert(sizeof(CSaveMetadataRecord) == 0x50, "CSaveMetadataRecord size");

// src: server.dll:0x76b570..0x76b68d, client.dll:0x71dbe0..0x71dcfd
struct CSaveMetadataBlock {
    int64_t m_nHeaderId;                             // +0x00
    CUtlStringSave m_sMapName;                       // +0x08 src: server.dll:0x76b66f
    CUtlStringSave m_sComment;                       // +0x10 src: server.dll:0x76b65f
    CUtlStringSave m_sLandmark;                      // +0x18 src: server.dll:0x76b64f
    CUtlStringSave m_sBuildTag;                      // +0x20 src: server.dll:0x76b63f
    CUtlStringSave m_sGameMode;                      // +0x28 src: server.dll:0x76b62f
    CUtlStringSave m_sSaveSubDir;                    // +0x30 src: server.dll:0x76b61a
    int64_t m_nTimestamp;                            // +0x38
    CUtlVectorKV3<CSaveMetadataRecord> m_vecRecords; // +0x40..+0x58 src: server.dll:0x76b574

    ~CSaveMetadataBlock(); // server.dll:0x76b570, client.dll:0x71dbe0 (7ch, 285 B x2)
};
static_assert(offsetof(CSaveMetadataBlock, m_vecRecords) == 0x40, "CSaveMetadataBlock::m_vecRecords");
static_assert(sizeof(CSaveMetadataBlock) == 0x58, "CSaveMetadataBlock size");
