// src: tier1/kv3lib (`host.dll:0x283370` + `0x2833cc` + `0x28341d` [179B x3])
// Reconstructed Source 2 Translation Unit: tier1/kv3_metadata_source.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3_textparser.h"

struct CKV3MetaDataEntry {
    int m_nLine;             // +0x00
    const char* m_pszSource; // +0x08
};
static_assert(sizeof(CKV3MetaDataEntry) == 0x10, "CKV3MetaDataEntry size");

struct CKV3StringHandle {
    const char* m_pszStr;
};

struct CKV3StringPoolMeta {
    CKV3StringHandle AddString(const char* pszStr, int nLen); // src: host.dll:0x27e920
};

struct CKV3ContextMeta;

struct CKV3ValueClusterMeta {
    CKV3ContextMeta* m_pContext;       // +0x00
    uint64_t m_nUsedMask;              // +0x08
    KeyValues3 m_Values[63];           // +0x10
    CKV3MetaDataEntry* m_pMetaData;    // +0x400
    CKV3ValueClusterMeta* m_pNextFree; // +0x408

    CKV3MetaDataEntry* GetMetaForValue(KeyValues3* pVal) {
        if (pVal < m_Values) {
            return nullptr;
        }
        intptr_t nIndex = pVal - m_Values;
        if ((size_t)nIndex >= 63 || (int)nIndex == -1) {
            return nullptr;
        }
        if (!m_pMetaData) {
            return nullptr;
        }
        return &m_pMetaData[(int)nIndex];
    }
};
static_assert(offsetof(CKV3ValueClusterMeta, m_pMetaData) == 0x400, "CKV3ValueClusterMeta::m_pMetaData offset");
static_assert(sizeof(CKV3ValueClusterMeta) == 0x410, "CKV3ValueClusterMeta size");

// Authentic Source 2 CKeyValues3Context layout verified from host.dll:0x27d790 (CKV3ContextBase ctor)
struct CKV3ContextMeta {
    CKV3ContextMeta* m_pOwnerContext;                                  // +0x000
    CUtlBufferRawLayout m_BinaryBuffer;                                // +0x008
    CKV3ValueClusterMeta m_InlineValueCluster;                         // +0x048
    CUtlVectorFixedGrowableKV3<CKV3ValueClusterMeta*, 8> m_vecClusters;// +0x458
    CKV3ValueClusterMeta* m_pFirstFreeValueCluster;                    // +0x4B0
    CUtlVectorFixedGrowableKV3<void*, 4> m_vecArrayClusters;           // +0x4B8
    void* m_pFirstFreeArrayCluster;                                    // +0x4F0
    CUtlVectorFixedGrowableKV3<void*, 4> m_vecTableClusters;           // +0x4F8
    void* m_pFirstFreeTableCluster;                                    // +0x530
    CKV3StringPoolMeta m_StringPool;                                   // +0x538
};
static_assert(offsetof(CKV3ContextMeta, m_InlineValueCluster) == 0x48, "m_InlineValueCluster offset");
static_assert(offsetof(CKV3ContextMeta, m_StringPool) == 0x538, "CKV3ContextMeta::m_StringPool offset");

struct KeyValues3MetaOps : public KeyValues3 {
    CKV3ValueClusterMeta* GetClusterInline() {
        if (m_bStandalone) {
            return nullptr;
        }
        return reinterpret_cast<CKV3ValueClusterMeta*>(this - (m_nClusterIndex + 1));
    }

    void SetSourceLocation(const char* pszFilename, int nLine); // src: host.dll:0x283370 (179B x3)
};

void KeyValues3MetaOps::SetSourceLocation(const char* pszFilename, int nLine) { // src: host.dll:0x283370 (179B x3)
    CKV3ValueClusterMeta* pCluster = GetClusterInline();
    if (!pCluster) {
        return;
    }
    CKV3ContextMeta* pCtx = pCluster->m_pContext;
    CKV3MetaDataEntry* pMeta = pCluster->GetMetaForValue(static_cast<KeyValues3*>(this));
    if (!pMeta) {
        return;
    }
    CKV3StringPoolMeta* pPool = &pCtx->m_StringPool;
    int nLen = pszFilename ? (int)strlen(pszFilename) : 0;
    CKV3StringHandle hStr = pPool->AddString(pszFilename, nLen);
    pMeta->m_pszSource = hStr.m_pszStr;
    pMeta->m_nLine = nLine;
}
