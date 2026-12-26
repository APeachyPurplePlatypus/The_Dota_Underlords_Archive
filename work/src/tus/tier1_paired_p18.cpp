// Reconstructed Source 2 Translation Unit: tier1/tier1_paired_p18.cpp (Phase 18 Milestone 3)
// src: public/tier1/utlstring.h, public/tier1/utlsymbol.h, public/tier1/utlmemory.h;
//      verified across BOTH server.dll and client.dll:
//        - CUtlHeaderArray::SetCount (server:0xbcd750, client:0xbe3c30; 4ch, 205 B x2)
//        - CUtlStringAppendOps::operator+= (server:0xbdcb50, client:0xbf68f0; 3ch, 190 B x2)
//        - CUtlStringAppendOps::Append (server:0xbdccd0, client:0xbf6b10; 177 B x2)
//        - CUtlStringAppendOps::IsEqual_CaseInsensitive (server:0xbdd660, client:0xbf7530; 94 B x2)
//        - CResponseSymbolTables::RemoveAll (server:0xbd0bd0, client:0xbf2660; 3ch, 173 B x2).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include /Iwork/include/source2`,
//                   0 `/d2`, 0 `/fp:fast`, 0 `/Ob3`).

#include "source2/tier1_paired_p18.h"

void CUtlHeaderArray::SetCount(int nCount) {
    if (nCount != 0) {
        int nCur = m_pData ? m_pData->m_nCount : 0;
        if (nCount > nCur) {
            size_t nBytes = static_cast<size_t>(nCount) * 8 + 8;
            if (!m_pData) {
                m_pData = static_cast<CUtlHeaderArrayBuf*>(g_pMemAlloc->Alloc(nBytes));
                m_pData->m_nCount = 0;
            } else if (nBytes > static_cast<IMemAllocSizedP18*>(g_pMemAlloc)->GetSize(m_pData)) {
                m_pData = static_cast<CUtlHeaderArrayBuf*>(g_pMemAlloc->Realloc(m_pData, static_cast<int>(nBytes)));
            }
        }
        m_pData->m_nCount = nCount;
    } else {
        if (m_pData) {
            g_pMemAlloc->Free(m_pData);
            m_pData = nullptr;
        }
    }
}

CUtlStringAppendOps& CUtlStringAppendOps::operator+=(const CUtlStringAppendOps& rhs) {
    int nLen1 = Length();
    int nLen2 = rhs.Length();
    if (nLen2 != 0) {
        SetLengthExact(static_cast<uint32_t>(nLen1 + nLen2));
        memcpy(m_pString + nLen1, rhs.m_pString, nLen2);
    }
    return *this;
}

void CUtlStringAppendOps::Append(const char* pchAddition) {
    int nLen1 = Length();
    int nLen2 = static_cast<int>(strlen(pchAddition));
    int nNewLen = nLen1 + nLen2;
    if (nNewLen != 0) {
        SetLengthExact(static_cast<uint32_t>(nNewLen));
        memcpy(m_pString + nLen1, pchAddition, nLen2);
    }
}

bool CUtlStringAppendOps::IsEqual_CaseInsensitive(const char* pSrc) const {
    if (!pSrc)
        return Length() == 0;
    return V_stricmp_fast(Get(), pSrc) == 0;
}

void CResponseSymbolTables::RemoveAll() {
    for (int i = m_Size; --i >= 0;) {
        m_pMemory[i].~ResponseSymbolEntry_t();
    }
    m_Size = 0;
    if ((m_nGrowSize & 0xc0000000) == 0) {
        if (m_pMemory) {
            g_pMemAlloc->Free(m_pMemory);
            m_pMemory = nullptr;
        }
        m_nAllocationCount = 0;
    }
    m_SymA.RemoveAll();
    m_SymB.RemoveAll();
    m_SymC.RemoveAll();
}
