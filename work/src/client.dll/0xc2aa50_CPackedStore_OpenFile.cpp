// Reconstructed Source 2 Translation Unit: vpklib/packedstore.cpp (CPackedStore::OpenFile).
// src: public/vpklib/packedstore.h / vpklib/packedstore.cpp;
//      verified against client.dll:0xc2aa50 (643 B, 4-chunk chain).
// Canonical recipe: area=tier1 (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#include "include/vpklib_packedstore.h"

CPackedStoreFileHandle CPackedStore::OpenFile(const char* pFileName) {
    CBufferStringGrowable<200> sBaseName;
    CBufferStringGrowable<200> sPath;
    CBufferStringGrowable<20> sExt;
    SplitPackedStoreFileName(pFileName, sBaseName, sPath, sExt);

    CPackedStoreFileHandle hRet;
    hRet.m_nFileNumber = -1;
    CPackedStoreFileHeader_t* pHdr = FindFileEntry(sBaseName.Get(), sPath.Get(), sExt.Get(), nullptr, &hRet.m_pDirFileNamePtr);
    if (pHdr) {
        hRet.m_nFileNumber = pHdr->m_nChunkIndex;
        hRet.m_nFileOffset = pHdr->m_nChunkOffset;
        hRet.m_nFileSize = pHdr->m_nPreloadBytes + pHdr->m_nFileSize;
        hRet.m_nCurrentFileOffset = 0;
        if (pHdr->m_nPreloadBytes == 0) {
            hRet.m_pMetaData = nullptr;
        } else {
            const uint8_t* p = reinterpret_cast<const uint8_t*>(&pHdr->m_nChunkIndex);
            while (*reinterpret_cast<const uint16_t*>(p) != 0xffff) {
                p += 10;
            }
            hRet.m_pMetaData = p + 2;
        }
        hRet.m_nMetaDataSize = pHdr->m_nPreloadBytes;
        hRet.m_pHeaderData = pHdr;
        hRet.m_pOwner = this;

        const char* pszBase = sBaseName.Get();
        bool bExcluded = false;
        for (int i = 0; i < m_ExcludedNames.Count(); ++i) {
            if (m_ExcludedIsPrefix[i]) {
                int nLen = static_cast<int>(strlen(m_ExcludedNames[i]));
                if (_V_strncmp(pszBase, m_ExcludedNames[i], nLen) == 0) {
                    bExcluded = true;
                    break;
                }
            }
            if (!m_ExcludedIsPrefix[i] && strcmp(pszBase, m_ExcludedNames[i]) == 0) {
                bExcluded = true;
                break;
            }
        }
        hRet.m_bExcluded = bExcluded;
    } else {
        hRet.m_nFileNumber = -1;
        hRet.m_pOwner = nullptr;
        hRet.m_bExcluded = false;
    }
    return hRet;
}
