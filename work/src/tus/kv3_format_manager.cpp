// src: str `C:\buildworker\dac_rel_win64\build\src\kv3lib\kv3format_manager.cpp`;
//      host.dll:0x28c1e0, 0x28c290, 0x28c420, 0x28c4c0, 0x28c8f0 (3-DLL shared across host.dll, server.dll, client.dll)
// Reconstructed Source 2 Translation Unit: kv3lib/kv3format_manager.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#define TIER1_PLACEMENT_NEW
#include "../../include/source2/tier1/utlmemory.h"
#include "../../include/source2/tier1/kv3.h"

static const char* const kKV3FmtMgrFile = "C:\\buildworker\\dac_rel_win64\\build\\src\\kv3lib\\kv3format_manager.cpp";

int FindKV3ArrayElementByClass(KeyValues3* pArray, const char* pszClassName) { // src: host.dll:0x28c1e0, server.dll:0xb6e5b0, client.dll:0xabb3d0 (164B x3)
    for (int i = 0; i < pArray->GetArrayElementCount(); ++i) {
        KeyValues3* pElem = pArray->GetArrayElementChecked(i);
        const char* pszElemClass = pElem->GetMemberStringRaw(CKV3MemberName(0x2b234708u, "_class"), "");
        if (strcmp(pszElemClass, pszClassName) == 0) {
            return i;
        }
    }
    return -1;
}

bool CKV3FormatManager::FindConversionPath( // src: host.dll:0x28c290, server.dll:0xb6e660, client.dll:0xabb480 (392B x3)
    CUtlVectorFixedGrowableKV3<CKV3FormatConversion*, 8>& vecPath,
    const CKV3FormatInfo& srcFmt,
    const CKV3FormatInfo& dstFmt) {
    if (srcFmt.m_ID == dstFmt.m_ID) {
        return true;
    }
    for (int i = 0; i < m_vecConversions.Count(); ++i) {
        CKV3FormatConversion* pConv = m_vecConversions[i];
        if (pConv->m_DstFormat.m_ID == dstFmt.m_ID && !pConv->m_bVisited) {
            pConv->m_bVisited = true;
            if (FindConversionPath(vecPath, srcFmt, pConv->m_SrcFormat)) {
                vecPath.AddToTail(pConv);
                pConv->m_bVisited = false;
                return true;
            }
            pConv->m_bVisited = false;
        }
    }
    return false;
}

bool IsKV3ObjectOfClass(const KeyValues3* pKV, const char* pszClassName) { // src: host.dll:0x28c420, server.dll:0xb6e7f0, client.dll:0xabb610 (78B x3)
    const char* pszElemClass = pKV->GetMemberStringRaw(CKV3MemberName(0x2b234708u, "_class"), "");
    return strcmp(pszElemClass, pszClassName) == 0;
}

void CKV3FormatManager::RegisterFormatConversion( // src: host.dll:0x28c4c0, server.dll:0xb6e890, client.dll:0xabb6b0 (1066B x3)
    const CKV3FormatInfo* pSrcFmt,
    const CKV3FormatInfo* pDstFmt,
    KV3FormatConversionFn_t pfnConvert) {
    if (pSrcFmt->m_ID == pDstFmt->m_ID) {
        CUtlStringKV3 sSrc;
        CUtlStringKV3 sDst;
        GetKV3FormatDisplayName(pSrcFmt, &sSrc);
        GetKV3FormatDisplayName(pDstFmt, &sDst);
        UTL_ERROR(kKV3FmtMgrFile, 0x8f, "CKV3FormatManager::RegisterFormatConversion",
            "Cannot register same format from/to a KV3 conversion (from '%s' to '%s')",
            sSrc.Get(), sDst.Get());
    }

    if (V_stricmp_fast(pSrcFmt->m_pszName, pDstFmt->m_pszName) == 0) {
        UTL_ERROR(kKV3FmtMgrFile, 0x94, "CKV3FormatManager::RegisterFormatConversion",
            "Two KV3 format GUIDs with the same human-friendly name ('%s')",
            pSrcFmt->m_pszName);
    }

    for (int i = 0; i < m_vecConversions.Count(); ++i) {
        CKV3FormatConversion* pExisting = m_vecConversions[i];
        if (pExisting->m_SrcFormat.m_ID == pSrcFmt->m_ID && pExisting->m_DstFormat.m_ID == pDstFmt->m_ID) {
            CUtlStringKV3 sSrc;
            CUtlStringKV3 sDst;
            GetKV3FormatDisplayName(pSrcFmt, &sSrc);
            GetKV3FormatDisplayName(pDstFmt, &sDst);
            UTL_ERROR(kKV3FmtMgrFile, 0xa0, "CKV3FormatManager::RegisterFormatConversion",
                "Double-register of KV3 conversion (from '%s' to '%s')",
                sSrc.Get(), sDst.Get());
        }
    }

    CKV3FormatConversion* pConv = new CKV3FormatConversion(pfnConvert, *pSrcFmt, *pDstFmt);
    int idx = m_vecConversions.AddToTail();
    m_vecConversions[idx] = pConv;
}

void SetKV3ObjectClass(KeyValues3* pKV, const char* pszClassName) { // src: host.dll:0x28c8f0, server.dll:0xb6ecc0, client.dll:0xabbae0 (42B x3)
    pKV->SetMemberString(CKV3MemberName(0x2b234708u, "_class"), pszClassName);
}
