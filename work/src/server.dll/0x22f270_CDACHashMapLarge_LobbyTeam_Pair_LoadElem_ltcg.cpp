// src: disasm (server.dll:0x22f270..0x22f442, 466 B, 4 CHAININFO chunks);
//      str "CDACHashMapLarge: Element we're loading is not an array of count two?" @ 0xc99440;
//      str "Expected an array with two elements when loading a CUtlPair." @ 0xd3e650;
//      LTCG lambda loading one [EDACLobbyTeam, CUtlPair<uint8_t, uint8_t>] array element.

#include "source2/kv3_transfer_load.h"
#include "source2/tier1/utlhashmaplarge.h"

enum EDACLobbyTeam : int32_t;

template <class T1, class T2>
struct CUtlPair {
    T1 first;
    T2 second;
};

template <>
struct CKV3TransferValHelper<EDACLobbyTeam, void> {
    static void LoadValue(CKV3TransferLoadContext* pContext, EDACLobbyTeam& out, const KeyValues3* pValue);
};

template <class T1, class T2>
struct CKV3TransferValHelper<CUtlPair<T1, T2>, void> {
    static void LoadValue(CKV3TransferLoadContext* pContext, CUtlPair<T1, T2>& out, const KeyValues3* pValue) {
        if (pValue->GetType() != KV3_TYPE_ARRAY || pValue->GetArrayElementCount() != 2) {
            pContext->SetError("Expected an array with two elements when loading a CUtlPair.");
            return;
        }
        const KeyValues3* pFirst = const_cast<KeyValues3*>(pValue)->GetArrayElementChecked(0);
        CKV3TransferValHelper<T1>::LoadValue(pContext, out.first, pFirst);
        const KeyValues3* pSecond = const_cast<KeyValues3*>(pValue)->GetArrayElementChecked(1);
        CKV3TransferValHelper<T2>::LoadValue(pContext, out.second, pSecond);
    }
};

typedef CUtlPair<uint8_t, uint8_t> U8Pair_t;

extern template int CUtlHashMapLarge<EDACLobbyTeam, U8Pair_t>::InsertInternal(
    const EDACLobbyTeam& key, const U8Pair_t& insert, EUtlHashMapInsertMode eMode);
extern template void CUtlHashMapLarge<EDACLobbyTeam, U8Pair_t>::EnsureCapacity(int num);

template <class Fn>
static void ForEachKV3ArrayElement(KeyValues3* pArray, Fn fn) {
    int nCount = pArray->GetArrayElementCount();
    KeyValues3** ppElements = pArray->GetArrayBase();
    for (int i = 0; i < nCount; ++i) {
        fn(i, ppElements[i]);
    }
}

void LoadDACHashMapLarge_LobbyTeam_U8Pair(CKV3TransferLoadContext* pContext, CUtlHashMapLarge<EDACLobbyTeam, U8Pair_t>& map, KeyValues3* pArray) {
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
        EDACLobbyTeam key;
        CKV3TransferValHelper<EDACLobbyTeam>::LoadValue(pContext, key, pValue->GetArrayElementChecked(0));
        U8Pair_t defaultVal = { 0, 0 };
        int iNode = map.InsertInternal(key, defaultVal, k_EUtlHashMapInsert_AllowDupes);
        CKV3TransferValHelper<U8Pair_t>::LoadValue(pContext, map.Element(iNode), pValue->GetArrayElementChecked(1));
    });
}
