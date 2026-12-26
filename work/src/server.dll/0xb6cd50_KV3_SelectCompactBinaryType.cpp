// src: guess - selects compact KV3 binary v2 encoding type for a KeyValues3 value
//      (server.dll:0xb6cd50, 440 B; kv3lib binary serializer type compaction).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include "source2/tier1/kv3.h"

uint64_t KV3_GetUInt64(const KeyValues3* pKV); // src: server.dll:0xb5f770 (KeyValues3::GetUInt64() const)

static inline int64_t KV3_GetInt64Inline(const KeyValues3* pValue) {
    uint8_t nType = pValue->GetType();
    if (nType == 2) return pValue->m_bValue;
    if (nType == 3) return pValue->m_nInt64;
    if (nType == 4) return static_cast<int64_t>(pValue->m_nValue);
    if (nType == 5) return static_cast<int64_t>(pValue->m_flDouble);
    if (nType == 6) return V_atoi64(pValue->GetString(""));
    return 0;
}

int KV3_SelectCompactBinaryType(int eType, KeyValues3* pKV) {
    switch (eType) {
    case 2:
        eType = pKV->GetBool() ? 13 : 14;
        break;
    case 3: {
        int64_t nVal = KV3_GetInt64Inline(pKV);
        if (nVal == static_cast<int32_t>(nVal)) {
            eType = 11;
        }
        if (nVal == 0) {
            eType = 15;
        }
        if (nVal == 1) {
            eType = 16;
        }
        break;
    }
    case 4: {
        uint64_t uVal = KV3_GetUInt64(pKV);
        if (uVal == static_cast<uint32_t>(uVal)) {
            eType = 12;
        }
        if (uVal == 0) {
            eType = 15;
        }
        if (uVal == 1) {
            eType = 16;
        }
        break;
    }
    case 5: {
        double flVal = pKV->GetDouble();
        if (flVal == 0.0) {
            eType = 17;
        } else if (flVal == 1.0) {
            eType = 18;
        }
        break;
    }
    case 8: {
        int nCount = pKV->GetArrayElementCount();
        if (nCount > 0) {
            uint8_t eFirstType = pKV->GetArrayElementChecked(0)->GetType();
            uint16_t nFirstFlags = static_cast<uint16_t>(pKV->GetArrayElementChecked(0)->m_nFlags);
            bool bSame = true;
            for (int i = 1; i < nCount; ++i) {
                const KeyValues3* pElem = pKV->GetArrayElementChecked(i);
                if (pElem->GetType() != eFirstType || static_cast<uint16_t>(pElem->m_nFlags) != nFirstFlags) {
                    bSame = false;
                    break;
                }
            }
            if (bSame) {
                eType = 10;
            }
        }
        break;
    }
    default:
        break;
    }
    return eType;
}
