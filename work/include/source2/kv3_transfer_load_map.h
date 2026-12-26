#pragma once
// The KV3 loaders of pairs and of hash maps: a map is an array of pairs, each an array of the key and the value
// src: str "CDACHashMapLarge: Map we're loading is not an array?", "Expected an array with two elements when loading a CUtlPair.";
//      server.dll:0x22e7b0, 0x22f450, 0x22f600. guess: the other names

#include "kv3_transfer_load.h"
#include "tier1/utlhashmaplarge.h"
#include "tier1/utlpair.h"

inline bool KV3Load_IsPair(const KeyValues3* pValue) { return pValue->GetType() == KV3_TYPE_ARRAY && pValue->GetArrayElementCount() == 2; }

template <class T1, class T2> struct CKV3TransferValHelper<CUtlPair<T1, T2>, void> {
    static void LoadValue(CKV3TransferLoadContext* pContext, CUtlPair<T1, T2>& out, const KeyValues3* pValue) {
        if (KV3Load_IsPair(pValue)) {
            CKV3TransferValHelper<T1>::LoadValue(pContext, out.first, const_cast<KeyValues3*>(pValue)->GetArrayElementChecked(0));
            CKV3TransferValHelper<T2>::LoadValue(pContext, out.second, const_cast<KeyValues3*>(pValue)->GetArrayElementChecked(1));
        } else {
            pContext->SetError("Expected an array with two elements when loading a CUtlPair.");
        }
    }
};

template <class TFunction> inline void KV3Load_ForEachArrayElement(const KeyValues3* pArray, const TFunction& function) {
    int nCount = pArray->GetArrayElementCount();
    KeyValues3** ppElements = const_cast<KeyValues3*>(pArray)->GetArrayBase();
    for (int i = 0; i < nCount; i++)
        function(i, ppElements[i]);
}

template <class K, class T> void KV3Load_Map(CKV3TransferLoadContext* pContext, const KeyValues3* pValue, CUtlHashMapLarge<K, T>& map) {
    if (pValue->GetType() != KV3_TYPE_ARRAY) {
        pContext->SetError("CDACHashMapLarge: Map we're loading is not an array?");
    } else {
        map.EnsureCapacity(pValue->GetArrayElementCount());
        KV3Load_ForEachArrayElement(pValue, [&pContext, &map](int nElement, KeyValues3* pPair) {
            if (KV3Load_IsPair(pPair)) {
                K key;
                CKV3TransferValHelper<K>::LoadValue(pContext, key, pPair->GetArrayElementChecked(0));
                int iMap = map.InsertInternal(key, T(), k_EUtlHashMapInsert_AllowDupes);
                CKV3TransferValHelper<T>::LoadValue(pContext, map.Element(iMap), pPair->GetArrayElementChecked(1));
            } else {
                pContext->SetError("CDACHashMapLarge: Element we're loading is not an array of count two?");
            }
        });
    }
}
template <class K, class T> struct CKV3TransferValHelper<CUtlHashMapLarge<K, T>, void> {
    static void LoadValue(CKV3TransferLoadContext* pContext, CUtlHashMapLarge<K, T>& out, const KeyValues3* pValue) { KV3Load_Map(pContext, pValue, out); }
};
