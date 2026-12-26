// src: guess - recursive SSE2 string-token field lookup over data description hash tables
//      (server.dll:0xb37ee0, 341 B, 4-chunk; next to DataDesc_ConvertTextDataToNewKeyValues at 0xb37650).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <emmintrin.h>
#include <stdint.h>

#include "source2/entity_kv_ops_p27.h"
#include "source2/simd_token_map.h"

struct CDataDescFieldEntry {
    uint64_t m_nValue;      // +0x00
    uint64_t m_nFieldDesc;  // +0x08
    uint16_t m_nFlags;      // +0x10
    uint16_t m_nArrayCount; // +0x12
    uint8_t m_nFieldType;   // +0x14
};
static_assert(sizeof(CDataDescFieldEntry) == 0x18, "CDataDescFieldEntry size");

struct CDataDescHashTable;

struct CDataDescBaseEntry {
    uint64_t m_nBaseOffset;                  // +0x00
    const CDataDescHashTable* m_pBaseTable;  // +0x08
};
static_assert(sizeof(CDataDescBaseEntry) == 0x10, "CDataDescBaseEntry size");

struct CDataDescHashTable {
    const char* m_pszName;                   // +0x00
    const __m128i* m_pHashBlocks;            // +0x08
    const CDataDescFieldEntry* m_pFields;    // +0x10
    const void* m_pSchemaBinding;            // +0x18
    const CDataDescBaseEntry* m_pBaseClasses;// +0x20
    uint16_t m_nFieldCount;                  // +0x28
    uint16_t m_nHashBlockCount;              // +0x2A
    uint16_t m_nFlags;                       // +0x2C
    uint16_t m_nBaseClassCount;              // +0x2E

    int FindFieldIndex(uint32_t nKeyHash) const {
        const uint16_t nBlockCount = m_nHashBlockCount;
        const __m128i* pBlock = m_pHashBlocks;
        __m128i vKey = _mm_set1_epi32(static_cast<int>(nKeyHash));
        for (uint16_t i = 0; i < nBlockCount; ++pBlock, ++i) {
            int nMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(vKey, *pBlock)));
            if (nMask != 0) {
                return g_nFirstSetBitOfNibble[nMask] + static_cast<int>(i) * 4;
            }
        }
        return -1;
    }
};

struct CDataDescStringToken {
    uint32_t m_nHashCode;

    explicit CDataDescStringToken(const char* pszKeyName) {
        if (pszKeyName && pszKeyName[0] != '\0') {
            m_nHashCode = ComputeMurmurHash2(pszKeyName, 0x31415926u);
            if (g_bRecordStringTokenDebug) {
                RegisterStringToken(m_nHashCode, pszKeyName, 0, true);
            }
        } else {
            m_nHashCode = 0;
        }
    }
};

bool DataDesc_LookupFieldByName(const char* pszKeyName, const CDataDescHashTable* pTable, uint8_t* pOutFieldType, uint64_t* pOutValue, bool* pOutIsArray) {
    CDataDescStringToken key(pszKeyName);
    int nIndex = pTable->FindFieldIndex(key.m_nHashCode);
    if (nIndex >= 0) {
        const CDataDescFieldEntry& field = pTable->m_pFields[nIndex];
        *pOutFieldType = field.m_nFieldType;
        *pOutValue = field.m_nValue;
        *pOutIsArray = field.m_nArrayCount > 0;
        return true;
    }

    const CDataDescBaseEntry* pBases = pTable->m_pBaseClasses;
    const int nBaseCount = pTable->m_nBaseClassCount;
    for (int i = 0; i < nBaseCount; ++i) {
        if (DataDesc_LookupFieldByName(pszKeyName, pBases[i].m_pBaseTable, pOutFieldType, pOutValue, pOutIsArray)) {
            return true;
        }
    }
    return false;
}
