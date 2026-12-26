// src: disasm (server.dll:0x22f7a0..0x22f931, 401 B, 6 CHAININFO chunks);
//      str "CDACHashMapLarge: Element we're loading is not an array of count two?" @ 0xc99440;
//      LTCG lambda loading one [key, val] array element into CUtlHashMapLarge<uint8_t, uint8_t>.

#include "source2/kv3_transfer_load.h"
#include "source2/tier1/utlhashmaplarge.h"

extern template int CUtlHashMapLarge<uint8_t, uint8_t>::InsertInternal(
    const uint8_t& key, const uint8_t& insert, EUtlHashMapInsertMode eMode);
extern template void CUtlHashMapLarge<uint8_t, uint8_t>::EnsureCapacity(int num);

template <class Fn>
static void ForEachKV3ArrayElement(KeyValues3* pArray, Fn fn) {
    int nCount = pArray->GetArrayElementCount();
    KeyValues3** ppElements = pArray->GetArrayBase();
    for (int i = 0; i < nCount; ++i) {
        fn(i, ppElements[i]);
    }
}

void LoadDACHashMapLarge_U8_U8(CKV3TransferLoadContext* pContext, CUtlHashMapLarge<uint8_t, uint8_t>& map, KeyValues3* pArray) {
    if (pArray->GetType() != KV3_TYPE_ARRAY) {
        pContext->SetError("CDACHashMapLarge: Map we're loading is not an array?");
        return;
    }
    map.EnsureCapacity(pArray->GetArrayElementCount());
    ForEachKV3ArrayElement(pArray, [&](int nIndex, KeyValues3* pValue) {
        (void)nIndex;
        if (pValue->GetType() != KV3_TYPE_ARRAY || pValue->GetArrayElementCount() != 2) {
            pContext->SetError("CDACHashMapLarge: Element we're loading is not an array of count two?");
            return;
        }
        uint8_t key = 0;
        CKV3TransferValHelper<uint8_t>::LoadValue(pContext, key, pValue->GetArrayElementChecked(0));
        uint8_t defaultVal = 0;
        int iNode = map.InsertInternal(key, defaultVal, k_EUtlHashMapInsert_AllowDupes);
        CKV3TransferValHelper<uint8_t>::LoadValue(pContext, map.Element(iNode), pValue->GetArrayElementChecked(1));
    });
}
