// src: server.dll:0xbd0c80, client.dll:0xbf2710 (1757B, tier1 CResourceNameTable::WriteToBitBuf)
#include "../../include/source2/tier1_resource_name_table.h"

static inline uint32_t SmallestPowerOfTwoGreaterOrEqual(uint32_t x) {
    x -= 1;
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    return x + 1;
}

static inline int CalcBitsForCount(int nCount) {
    int n = static_cast<int>(SmallestPowerOfTwoGreaterOrEqual(static_cast<uint32_t>(nCount)));
    int nBits = 1;
    while ((n >>= 1) > 1) {
        ++nBits;
    }
    return nBits;
}

void CResourceNameTable::WriteToBitBuf(bf_write& outBuf) {
    unsigned char* pScratch = static_cast<unsigned char*>(g_pMemAlloc->Alloc(0x100000));
    bf_write tmpBuf(pScratch, 0x100000, -1);

    int nExtCount = m_ExtTable.GetNumStrings();
    int nExtBits = CalcBitsForCount(nExtCount);
    tmpBuf.WriteUBitLong(nExtCount, 16);

    int nDirCount = m_DirTable.GetNumStrings();
    int nDirBits = CalcBitsForCount(nDirCount);
    tmpBuf.WriteUBitLong(nDirCount, 16);

    int nFullCount = m_FullNameTable.GetNumStrings();
    tmpBuf.WriteUBitLong(nFullCount, 16);

    for (int i = 0; i < nExtCount; ++i) {
        tmpBuf.WriteString(m_ExtTable.String(CResourceSymbol(static_cast<uint16_t>(i))));
    }
    for (int i = 0; i < nDirCount; ++i) {
        tmpBuf.WriteString(m_DirTable.String(CResourceSymbol(static_cast<uint16_t>(i))));
    }
    for (int i = 0; i < nFullCount; ++i) {
        ResourceNameTableEntry_t& entry = m_pEntries[static_cast<uint16_t>(i)];
        tmpBuf.WriteUBitLong(entry.m_DirSymbol.m_Id, nDirBits);
        tmpBuf.WriteString(entry.m_BaseName.Get());
        tmpBuf.WriteUBitLong(entry.m_ExtSymbol.m_Id, nExtBits);
    }

    int nRawBytes = tmpBuf.GetNumBytesWritten();
    tmpBuf.WriteUBitLong(0, 8);

    unsigned int nCompSize = 0;
    CLZSS lzss(4096);
    unsigned char* pComp = lzss.Compress(pScratch, nRawBytes, &nCompSize, false);
    if (!pComp) {
        outBuf.WriteOneBit(0);
        outBuf.WriteUBitLong(nRawBytes, 24);
        outBuf.WriteBytes(pScratch, nRawBytes);
    } else {
        outBuf.WriteOneBit(1);
        outBuf.WriteUBitLong(nCompSize, 24);
        outBuf.WriteBytes(pComp, nCompSize);
        g_pMemAlloc->Free(pComp);
    }
    g_pMemAlloc->Free(pScratch);
}
