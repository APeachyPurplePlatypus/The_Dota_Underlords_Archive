// src: src/kv3lib/kv3_binary.cpp (`host.dll:0x28ab70` — 106B x3, 3-DLL shared)
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_binary_helpers.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3.h"

#pragma pack(push, 1)
struct KV3BinaryHeaderV1_t {
    uint32_t m_nMagic;       // +0x00 ('VKV\x03' = 0x03564B56)
    KV3ID_t m_Encoding;      // +0x04
    KV3ID_t m_Format;        // +0x14
};
#pragma pack(pop)
static_assert(sizeof(KV3BinaryHeaderV1_t) == 0x24, "KV3BinaryHeaderV1_t size");

bool IsKV3BinaryBuffer(const void* pData, int nBytes, CKV3FormatInfo* pOutFormat) { // src: host.dll:0x28ab70 (106B x3)
    if (!pData || nBytes < (int)sizeof(KV3BinaryHeaderV1_t)) {
        return false;
    }
    const KV3BinaryHeaderV1_t* pHdr = static_cast<const KV3BinaryHeaderV1_t*>(pData);
    if (pHdr->m_nMagic != 0x03564B56u) {
        return false;
    }
    if (!IsKnownKV3BinaryEncoding(pHdr->m_Encoding)) {
        return false;
    }
    if (pOutFormat) {
        KV3ID_t fmtId = pHdr->m_Format;
        pOutFormat->m_pszName = "";
        pOutFormat->m_ID = fmtId;
    }
    return true;
}
