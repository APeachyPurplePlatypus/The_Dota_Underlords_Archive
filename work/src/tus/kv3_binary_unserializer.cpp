// src: host.dll:0x28a060 (LoadKV3BinaryV1), 0x28b230 (CKV3BinaryV2Unserializer::ReadStringTable)
//      str "No Buffer", "Unexpected end of file", "Bad header: invalid binary marker",
//          "Bad header: unrecognized encoding id", "Bad header: invalid compression header",
//          "Decompression failure", "Invalid compressed buffer size" (3-DLL shared KV3 binary unserializers)
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_binary_unserializer.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/utlbuffer.h"
#include "../../include/source2/tier1/kv3.h"

inline bool CKV3BinaryUnserializerV1::CheckRemaining(uint32_t nBytes) {
    if (static_cast<uint32_t>(m_pBuf->GetBytesRemaining()) < nBytes) {
        if (m_pError) {
            *m_pError = "Unexpected end of file";
        }
        return false;
    }
    return true;
}

bool LoadKV3BinaryV1( // src: host.dll:0x28a060 (947B x3, 5-chunk)
    KeyValues3* pKV,
    CUtlStringKV3* pError,
    CUtlBuffer* pBuf,
    const CKV3FormatInfo& dstFmt,
    const char* pszKV3Name) {
    (void)pszKV3Name;
    if (!pBuf || !pBuf->Base()) {
        if (pError) {
            *pError = "No Buffer";
        }
        return false;
    }

    CUtlBuffer tempBuf;
    CKeyValues3Context* pCtx = pKV->GetContext();
    CUtlBuffer* pWorkBuf = pCtx ? KV3Context_GetBinaryBuffer(pCtx) : &tempBuf;

    bool bSuccess = false;
    CKV3BinaryUnserializerV1 unser(pError, pWorkBuf != &tempBuf);
    unser.m_pBuf = pBuf;

    if (!unser.CheckRemaining(4u)) {
        return false;
    }
    if (pBuf->GetUnsignedInt() != 0x03564B56u) {
        *pError = "Bad header: invalid binary marker";
        return false;
    }

    KV3ID_t encId = g_KV3ID_Null;
    KV3ID_t fmtId = g_KV3ID_Null;
    if (!unser.CheckRemaining(32u)) {
        return false;
    }
    pBuf->Get(&encId, 16);
    pBuf->Get(&fmtId, 16);
    if (!IsKnownKV3BinaryEncoding(encId)) {
        *pError = "Bad header: unrecognized encoding id";
        return false;
    }

    if (encId == g_KV3Encoding_BinaryBC1) {
        int nRem = pBuf->GetBytesRemaining();
        uint32_t nUncompSize = 0;
        const uint8_t* pComp = nullptr;
        if (static_cast<uint32_t>(nRem) < 4u ||
            (pComp = static_cast<const uint8_t*>(pBuf->PeekGet()),
             nUncompSize = (((((static_cast<uint32_t>(pComp[3] & 0x7F) << 8) | pComp[2]) << 8) | pComp[1]) << 8) | pComp[0],
             nUncompSize == 0)) {
            *pError = "Bad header: invalid compression header";
            return false;
        }
        pWorkBuf->EnsureCapacity(pWorkBuf->TellPut() + static_cast<int>(nUncompSize));
        uint32_t nDecomp = DecompressLZSS(
            static_cast<const uint8_t*>(pBuf->PeekGet()), static_cast<uint32_t>(nRem),
            static_cast<uint8_t*>(pWorkBuf->PeekPut()), nUncompSize);
        if (nDecomp != nUncompSize) {
            *pError = "Decompression failure";
            return false;
        }
        pWorkBuf->SeekPut(CUtlBuffer::SEEK_CURRENT, static_cast<int>(nUncompSize));
    } else if (encId == g_KV3Encoding_BinaryLZ4) {
        int nUncompSize = pBuf->GetInt();
        if (nUncompSize <= 0) {
            *pError = "Invalid compressed buffer size";
            return false;
        }
        int nRem = pBuf->GetBytesRemaining();
        pWorkBuf->EnsureCapacity(pWorkBuf->TellPut() + nUncompSize);
        int nDecomp = LZ4_decompress_safe(
            static_cast<const char*>(pBuf->PeekGet()),
            static_cast<char*>(pWorkBuf->PeekPut()),
            nRem, nUncompSize);
        if (nDecomp != nUncompSize) {
            *pError = "Decompression failure";
            return false;
        }
        pWorkBuf->SeekPut(CUtlBuffer::SEEK_CURRENT, nDecomp);
    } else {
        int nTotalPut = pBuf->TellPut();
        const void* pBase = pBuf->Base();
        pWorkBuf->Clear();
        if (nTotalPut != 0) {
            pWorkBuf->EnsureCapacity(nTotalPut);
            pWorkBuf->Put(pBase, nTotalPut);
        }
        pWorkBuf->SeekGet(CUtlBuffer::SEEK_HEAD, pBuf->TellGet());
        pWorkBuf->SeekPut(CUtlBuffer::SEEK_HEAD, pBuf->TellPut());
    }

    unser.m_pBuf = pWorkBuf;
    bSuccess = unser.UnserializeRoot(pKV, fmtId, dstFmt);
    return bSuccess;
}

void CKV3BinaryV2Unserializer::ReadStringTable() { // src: host.dll:0x28b230 (741B x3, 3-chunk)
    const uint32_t* pEnd = m_pIntsEnd;
    const uint32_t* p = m_pIntsCur;
    int nCount = static_cast<int>(*p);
    ++p;
    if (p > pEnd) {
        p = pEnd;
        m_bError = true;
        nCount = 0;
    }
    m_pIntsCur = p;

    m_vecStrings.EnsureCapacity(nCount);
    m_vecStringHashes.EnsureCapacity(nCount);
    for (int i = 0; i < nCount; ++i) {
        if (m_bError) {
            break;
        }
        const char* pStr = reinterpret_cast<const char*>(m_pTypesCur);
        uint32_t nLen = static_cast<uint32_t>(strlen(pStr)) + 1;
        uint32_t nAvail = static_cast<uint32_t>(m_pTypesEnd - m_pTypesCur);
        m_bError = nLen > nAvail;
        const uint8_t* pNext = m_pTypesCur + nLen;
        m_pTypesCur = (pNext < m_pTypesEnd) ? pNext : m_pTypesEnd;
        m_vecStrings.AddToTail(pStr);
        m_vecStringHashes.AddToTail(0u);
    }
}
