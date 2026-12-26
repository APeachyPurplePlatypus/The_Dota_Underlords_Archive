// src: host.dll:0x2827e0 (KeyValues3::InitType, 385 B 5-chunk CHAININFO, 3-DLL shared, MSVC 14.16)
// Source 2 Tier1 KeyValues3 type-specific initialization for arrays, tables, and packed double/int arrays.

#include "kv3_core_common.h"

void KeyValues3::InitType() {
    switch ((uint8_t)m_nTypeEx) {
        case 8: {
            CKeyValues3Context* pCtx = GetContext();
            CKV3Array* pArr = pCtx ? pCtx->AllocArray(&pCtx->m_pActiveArrayCluster, &pCtx->m_vecArrayClusters) : new CKV3Array();
            m_nValue = (uint64_t)pArr;
            break;
        }
        case 9: {
            CKeyValues3Context* pCtx = GetContext();
            CKV3Table* pTbl = pCtx ? pCtx->AllocTable(&pCtx->m_pActiveTableCluster, &pCtx->m_vecTableClusters) : new CKV3Table(-1);
            m_nValue = (uint64_t)pTbl;
            break;
        }
        case 0x48:
        case 0x58: {
            m_bHasMeta = 0;
            m_nArraySubType = 0;
            m_nValue = 0;
            break;
        }
        default:
            break;
    }
}
