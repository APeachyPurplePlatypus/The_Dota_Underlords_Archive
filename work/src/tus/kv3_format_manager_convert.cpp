// src: str `C:\buildworker\dac_rel_win64\build\src\kv3lib\kv3format_manager.cpp` line 0x76;
//      str "No valid format conversion from '%s' to '%s'", "00000000-0000-0000-0000-000000000000";
//      host.dll:0x28bcf0, server.dll:0xb6e0c0, client.dll:0xabaee0 (1,203 B x3 = 3,609 B)
// Reconstructed Source 2 Translation Unit: kv3lib/kv3format_manager.cpp (ConvertFormat)
// Canonical recipe: area=tier1 (`14.29.30148`, `--profile valve`, `/Ob3 /fp:fast`).

#define TIER1_PLACEMENT_NEW
#include "source2/tier0_fastmutex.h"
#include "source2/tier1/utlmemory.h"
#include "source2/tier1/kv3_context.h"

static const char* const kKV3FmtMgrFile = "C:\\buildworker\\dac_rel_win64\\build\\src\\kv3lib\\kv3format_manager.cpp";

struct KV3DeferredConversionNode_t { // guess: name; deferred conversion registration list (host.dll:0x3a8a50)
    const CKV3FormatInfo* m_pSrcFmt;
    const CKV3FormatInfo* m_pDstFmt;
    KV3FormatConversionFn_t m_pfnConvert;
    KV3DeferredConversionNode_t* m_pNext;
};

extern KV3DeferredConversionNode_t* g_pDeferredKV3Conversions; // src: host.dll:0x3a8a50
extern CThreadFastMutex g_DeferredKV3ConversionsMutex;         // src: host.dll:0x3a8a60
extern CKV3FormatInfo g_KV3Format_Generic;                     // src: host.dll:0x39a220

void GetKV3FormatDisplayName(const CKV3FormatInfo* pFmt, CUtlStringKV3* pOut) { // src: inlined into ConvertFormat (host.dll:0x28bf4b..0x28bfdf)
    char szID[37];
    const char* pszName = pFmt->m_pszName;
    if (!pszName || !*pszName) {
        Plat_UUIDToString(&pFmt->m_ID, szID, sizeof(szID));
        if (szID[0]) {
            pszName = szID;
        } else {
            pszName = "00000000-0000-0000-0000-000000000000";
        }
    }
    *pOut = pszName;
}

bool CKV3FormatManager::FindConversionPath( // src: host.dll:0x28c290 (inlined 1 level into ConvertFormat under /Ob3)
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

bool CKV3FormatManager::ConvertFormat( // src: host.dll:0x28bcf0, server.dll:0xb6e0c0, client.dll:0xabaee0 (1,203 B x3)
    KeyValues3* pKV,
    const CKV3FormatInfo& srcFmt,
    const CKV3FormatInfo& dstFmt,
    CUtlStringKV3* pError) {
    if (g_pDeferredKV3Conversions) {
        CAutoLockT<CThreadFastMutex> lock(g_DeferredKV3ConversionsMutex, kKV3FmtMgrFile, 0x76);
        if (g_pDeferredKV3Conversions) {
            for (KV3DeferredConversionNode_t* pNode = g_pDeferredKV3Conversions; pNode; pNode = pNode->m_pNext) {
                RegisterFormatConversion(pNode->m_pSrcFmt, pNode->m_pDstFmt, pNode->m_pfnConvert);
            }
            g_pDeferredKV3Conversions = nullptr;
        }
    }

    if (srcFmt.m_ID == dstFmt.m_ID || dstFmt.m_ID == g_KV3Format_Generic.m_ID) {
        return true;
    }

    CUtlVectorFixedGrowableKV3<CKV3FormatConversion*, 8> vecPath;
    if (!FindConversionPath(vecPath, srcFmt, dstFmt)) {
        if (pError) {
            CUtlStringKV3 sSrc;
            CUtlStringKV3 sDst;
            GetKV3FormatDisplayName(&srcFmt, &sSrc);
            GetKV3FormatDisplayName(&dstFmt, &sDst);
            pError->Format("No valid format conversion from '%s' to '%s'", sSrc.Get(), sDst.Get());
        }
        return false;
    }

    for (int i = 0; i < vecPath.Count(); ++i) {
        CKV3FormatConversion* pConv = vecPath[i];
        CKV3FormatConversionContext ctx(pKV);
        if (pConv->m_pfnConvert(&ctx) != 1) {
            if (pError) {
                *pError = ctx.m_sError;
            }
            return false;
        }
    }

    CKeyValues3Context* pCtx = pKV->GetContext();
    if (pCtx) {
        pCtx->MarkDirty();
    }
    return true;
}
