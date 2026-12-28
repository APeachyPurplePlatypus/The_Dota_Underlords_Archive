// src: CResourceNameTable::ReadFromBitBuf(bf_read&);
//      mirror of WriteToBitBuf (server.dll:0xbd0c80); decompresses optional CLZSS payload,
//      reads extension/directory/entry tables, and rebuilds m_FullNameTable / m_pEntries;
//      server.dll:0xbd1360 (1916 B), client.dll:0xbf2df0 (1916 B).
// Canonical recipe: tier1 (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#include "source2/tier1_resource_name_table.h"
#include "source2/tier1/kv3_textparser.h"
#include "source2/usercmd_bitbuf.h"

// src: server.dll:0xbcfc00 / client.dll:0xbf19b0 (tier1_resourcename_fixup.cpp)
bool FixupResourceName(const char* pName, CBufferString* pOut);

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

// server.dll:0xbd1360 / client.dll:0xbf2df0 (1916 B)
bool CResourceNameTable::ReadFromBitBuf(bf_read& inBuf) {
    for (int i = m_nEntryCount - 1; i >= 0; --i) {
        CResourceBaseNameString* pBase = &m_pEntries[i].m_BaseName;
        if (pBase->m_pString) {
            pBase->Purge();
        }
    }
    m_nEntryCount = 0;
    m_FullNameTable.RemoveAll();
    m_DirTable.RemoveAll();
    m_ExtTable.RemoveAll();

    if (inBuf.GetNumBitsLeft() == 0) {
        return true;
    }

    bool bCompressed = inBuf.ReadOneBit() != 0;
    uint32_t nDataBytes = inBuf.ReadUBitLong(24);

    unsigned char* pData;
    if (bCompressed) {
        unsigned char* pRaw = static_cast<unsigned char*>(g_pMemAlloc->Alloc(nDataBytes));
        inBuf.ReadBytes(pRaw, nDataBytes);
        CLZSS lzss(4096);
        uint32_t nActualSize = lzss.GetActualSize(pRaw);
        pData = static_cast<unsigned char*>(g_pMemAlloc->Alloc(nActualSize + 1));
        nDataBytes = lzss.SafeUncompress(pRaw, pData, nActualSize);
        g_pMemAlloc->Free(pRaw);
    } else {
        pData = static_cast<unsigned char*>(g_pMemAlloc->Alloc(nDataBytes));
        inBuf.ReadBytes(pData, nDataBytes);
    }

    bf_read tmpBuf(pData, nDataBytes, -1);

    int nExtCount = static_cast<int>(tmpBuf.ReadUBitLong(16));
    int nExtBits = CalcBitsForCount(nExtCount);
    int nDirCount = static_cast<int>(tmpBuf.ReadUBitLong(16));
    int nDirBits = CalcBitsForCount(nDirCount);
    int nFullCount = static_cast<int>(tmpBuf.ReadUBitLong(16));

    char szTemp[512];
    for (int i = 0; i < nExtCount; ++i) {
        if (!tmpBuf.ReadString(szTemp, sizeof(szTemp))) {
            g_pMemAlloc->Free(pData);
            return false;
        }
        m_ExtTable.AddString(szTemp);
    }
    for (int i = 0; i < nDirCount; ++i) {
        if (!tmpBuf.ReadString(szTemp, sizeof(szTemp))) {
            g_pMemAlloc->Free(pData);
            return false;
        }
        m_DirTable.AddString(szTemp);
    }

    CBufferStringFixed<200> fullName;
    CBufferStringFixed<200> fixedName;
    for (int i = 0; i < nFullCount; ++i) {
        uint16_t nDirId = static_cast<uint16_t>(tmpBuf.ReadUBitLong(nDirBits));
        if (!tmpBuf.ReadString(szTemp, sizeof(szTemp))) {
            g_pMemAlloc->Free(pData);
            return false;
        }
        uint16_t nExtId = static_cast<uint16_t>(tmpBuf.ReadUBitLong(nExtBits));

        fullName.Concat(
            m_DirTable.String(CResourceSymbol(nDirId)),
            szTemp,
            ".",
            m_ExtTable.String(CResourceSymbol(nExtId)),
            nullptr);

        FixupResourceName(fullName.Get(), &fixedName);
        CResourceSymbol sym = m_FullNameTable.AddString(fixedName.Get());
        int nId = sym.m_Id;
        if (m_nEntryCount <= nId) {
            int nNeed = nId + 1;
            if (m_nEntryCount < nNeed) {
                InsertMultipleBefore(m_nEntryCount, nNeed - m_nEntryCount);
            }
        }
        ResourceNameTableEntry_t& entry = m_pEntries[nId];
        entry.m_DirSymbol.m_Id = nDirId;
        entry.m_BaseName = szTemp;
        entry.m_ExtSymbol.m_Id = nExtId;
    }

    g_pMemAlloc->Free(pData);
    return true;
}
