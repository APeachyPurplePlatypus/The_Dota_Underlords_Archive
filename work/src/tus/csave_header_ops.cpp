// src: RTTI (.?AVCSave@@ in server.dll & client.dll; vtable server.dll:0xef3760);
//      str `"CSaveRestoreBuffer::TokenHash() is COMPLETELY FULL!\n"`;
//      disasm server.dll:0x73ba40 / client.dll:0x6fb090 (CSave::DoWriteAll, 1ch 107 B x2, exact-refs),
//             server.dll:0x73bc60 / client.dll:0x6fb2b0 (CSave::WriteHeader, 7ch 384 B x2, exact-refs).
// Reconstructed Source 2 CSave recursive datamap write & token-hash header emission.
// Compiler: MSVC 14.29.30037 (`--profile valve -- /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/csave_header_ops.h"

static inline uint32_t HashSaveToken(const char* pszToken) {
    uint32_t hash = 0;
    while (*pszToken) {
        hash = _rotr(hash, 4) ^ static_cast<uint32_t>(static_cast<int32_t>(*pszToken));
        ++pszToken;
    }
    return hash;
}

// server.dll:0x73ba40 / client.dll:0x6fb090 (1ch, 107 B x2, exact-refs)
int32_t CSave::DoWriteAll(const void* pLeafObject, SaveDataMapDesc_t* pLeafMap, SaveDataMapDesc_t* pCurMap) {
    if (pCurMap->m_pBaseMap) {
        if (!DoWriteAll(pLeafObject, pLeafMap, pCurMap->m_pBaseMap)) {
            return 0;
        }
    }
    return WriteFields(pCurMap->m_pszClassName, pLeafObject, pLeafMap, pCurMap->m_pDataDesc, pCurMap->m_nDataNumFields);
}

// server.dll:0x73bc60 / client.dll:0x6fb2b0 (7ch, 384 B x2, exact-refs)
void CSave::WriteHeader(const char* pname, int32_t size) {
    CSaveRestoreData* pData = m_pSaveData;
    uint32_t hash = HashSaveToken(pname);
    uint16_t start = static_cast<uint16_t>(hash % static_cast<uint32_t>(pData->m_nTokenCount));
    uint16_t token = 0;
    int32_t tokenCount = pData->m_nTokenCount;
    bool bFound = false;
    for (int32_t i = 0; i < tokenCount; ++i) {
        int32_t idx = start + i;
        if (idx >= tokenCount) {
            idx -= tokenCount;
        }
        const char* pszEntry = pData->m_pTokens[idx];
        if (!pszEntry || strcmp(pname, pszEntry) == 0) {
            pData->m_pTokens[idx] = const_cast<char*>(pname);
            token = static_cast<uint16_t>(idx);
            bFound = true;
            break;
        }
    }
    if (!bFound) {
        Warning("CSaveRestoreBuffer::TokenHash() is COMPLETELY FULL!\n");
        token = 0;
    }
    uint16_t shortSize = static_cast<uint16_t>(size);
    CSaveHeaderWriter::WriteData(&shortSize, sizeof(shortSize));
    CSaveHeaderWriter::WriteData(&token, sizeof(token));
}
