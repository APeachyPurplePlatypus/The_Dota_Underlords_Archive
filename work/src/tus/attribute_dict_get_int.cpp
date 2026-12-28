// src: server.dll:0x435f10, client.dll:0x5ddf50 (324 B x2 = 648 B, 0 relocs);
//      called by CEntityAttrHolder_ClearAttributeByName (server.dll:0xb18d50, client.dll:0xa67e50)
//      and sibling of EntityGetAttributeIntValue / EntityHasAttribute (work/src/tus/entity_attribute_values.cpp).
// Canonical recipe: tier1 (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include),
// matching work/src/tus/entity_attribute_values.cpp.

#include <stdint.h>

#include "source2/saverestore_ops_p20.h"

// guess: names (matching work/src/tus/entity_attribute_values.cpp)
enum : uint32_t {
    ATTRIBUTE_KEY_TOKEN_MASK = 0x07ffffff,
    ATTRIBUTE_KEY_TYPE_INT = 0u << 27,
    ATTRIBUTE_KEY_TYPE_FLOAT = 1u << 27,
    ATTRIBUTE_KEY_TYPE_BOOL = 2u << 27,
    ATTRIBUTE_KEY_IN_TABLE = 1u << 31,
};

int CAttributeDict::GetIntValue(uint32_t nKey, int nDefaultValue, bool* pbMissing) {
    uint32_t nMaskedKey = nKey & ATTRIBUTE_KEY_TOKEN_MASK;
    bool bLocalMissing = true;
    if (!pbMissing)
        pbMissing = &bLocalMissing;

    for (CAttributeDict* pDict = this; pDict; ) {
        const AttrDictEntry_t* pEntry = nullptr;
        int nMask = pDict->m_List.m_nBlockCapacity - 1;
        int nFirst = nMask & nMaskedKey & ATTRIBUTE_KEY_TOKEN_MASK;
        for (AttrDictBlock_t* pBlock = pDict->m_List.m_pHead; pBlock; pBlock = pBlock->m_pNext) {
            int i = nFirst;
            do {
                AttrDictEntry_t& entry = pBlock->m_aItems[i];
                if (((entry.m_nKey ^ nMaskedKey) & ATTRIBUTE_KEY_TOKEN_MASK) == 0) {
                    pEntry = &entry;
                    break;
                }
                if (entry.m_nKey == pDict->m_List.m_nEmptyKey) {
                    if (!pBlock->m_pNext)
                        pBlock = nullptr;
                    break;
                }
                i = (i + 1) & nMask;
            } while (i != nFirst);
            if (pEntry || !pBlock)
                break;
        }

        struct {
            union {
                int m_nValue;
                float m_flValue;
                uint32_t m_nBits;
            } m_Val;
            uint32_t m_nKey;
        } result;

        if (pEntry) {
            if (pbMissing)
                *pbMissing = false;
            result.m_nKey = pEntry->m_nKey;
            result.m_Val.m_nBits = pEntry->m_nValue;
        } else {
            if (pbMissing)
                *pbMissing = true;
            result.m_Val.m_nBits = 0;
        }

        if (*pbMissing) {
            pDict = pDict->m_pNext;
        } else {
            if (result.m_nKey & ATTRIBUTE_KEY_IN_TABLE)
                return *reinterpret_cast<const int*>(m_nTailState + result.m_Val.m_nBits);
            if (result.m_nKey == nMaskedKey)
                return result.m_Val.m_nValue;
            switch (result.m_nKey & ~ATTRIBUTE_KEY_TOKEN_MASK) {
            case ATTRIBUTE_KEY_TYPE_INT:
            case ATTRIBUTE_KEY_TYPE_BOOL:
                return result.m_Val.m_nValue;
            case ATTRIBUTE_KEY_TYPE_FLOAT:
                return static_cast<int>(result.m_Val.m_flValue);
            }
            *pbMissing = true;
        }
    }
    return nDefaultValue;
}
