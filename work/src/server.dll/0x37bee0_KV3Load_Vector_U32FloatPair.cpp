// src: disasm (server.dll:0x37bee0..0x37c0e4, 516 B, 3 CHAININFO chunks);
//      str "Expected an array with two elements when loading a CUtlPair." @ 0xd3e650;
//      KV3Load_Vector<CUtlPair<uint32_t, float>> calling InsertMultipleBefore (0x379ed0)
//      and CKV3TransferValHelper<float>::LoadValue (0x0c7260).

#include "source2/kv3_transfer_load.h"

template <class T1, class T2>
struct CUtlPair {
    T1 first;
    T2 second;
};

template <>
struct CKV3TransferValHelper<float, void> {
    static void LoadValue(CKV3TransferLoadContext* pContext, float& out, const KeyValues3* pValue);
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

extern template int CUtlVector<CUtlPair<uint32_t, float> >::InsertMultipleBefore(int, int);

template void KV3Load_Vector<CUtlPair<uint32_t, float> >(
    CKV3TransferLoadContext*, const KeyValues3*, CUtlVector<CUtlPair<uint32_t, float> >&,
    KV3LoadHelperBase<CUtlPair<uint32_t, float> >::Type*);
