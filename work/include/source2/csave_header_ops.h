#pragma once
// src: RTTI (.?AVCSave@@ in server.dll & client.dll; vtable server.dll:0xef3760);
//      str `"CSaveRestoreBuffer::TokenHash() is COMPLETELY FULL!\n"`;
//      disasm server.dll:0x73ba40 / client.dll:0x6fb090 (CSave::DoWriteAll, 1ch 107 B x2, exact-refs),
//             server.dll:0x73bc60 / client.dll:0x6fb2b0 (CSave::WriteHeader, 7ch 384 B x2, exact-refs);
//      reads frozen source2/csave_block_ops.h & source2/csave_writer.h read-only.
// Source 2 CSave recursive datamap write & token-hash header emission.

#include <stddef.h>
#include <stdint.h>

#include "source2/csave_block_ops.h"

// src: public/datamap.h datamap_t (server.dll:0x73ba40, client.dll:0x6fb090)
struct SaveDataMapDesc_t {
    void* m_pDataDesc;               // +0x00 src: server.dll:0x73ba83
    int32_t m_nDataNumFields;        // +0x08 src: server.dll:0x73ba7f
    const char* m_pszClassName;      // +0x10 src: server.dll:0x73ba8d
    SaveDataMapDesc_t* m_pBaseMap;   // +0x18 src: server.dll:0x73ba55
};
static_assert(offsetof(SaveDataMapDesc_t, m_pBaseMap) == 0x18, "SaveDataMapDesc_t::m_pBaseMap");
