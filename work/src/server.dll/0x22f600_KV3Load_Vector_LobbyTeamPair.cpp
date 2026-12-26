// src: disasm (server.dll:0x22f600..0x22f79d, 413 B, 3 CHAININFO chunks);
//      str "Expected an array with two elements when loading a CUtlPair." @ 0xd3e650;
//      KV3Load_Vector<CUtlPair<EDACLobbyTeam, EDACLobbyTeam>> calling InsertMultipleBefore (0xc3650)
//      and CKV3TransferValHelper<EDACLobbyTeam>::LoadValue (0xc2070).

#include "source2/kv3_transfer_load.h"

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

extern template int CUtlVector<CUtlPair<EDACLobbyTeam, EDACLobbyTeam> >::InsertMultipleBefore(int, int);

template void KV3Load_Vector<CUtlPair<EDACLobbyTeam, EDACLobbyTeam> >(
    CKV3TransferLoadContext*, const KeyValues3*, CUtlVector<CUtlPair<EDACLobbyTeam, EDACLobbyTeam> >&,
    KV3LoadHelperBase<CUtlPair<EDACLobbyTeam, EDACLobbyTeam> >::Type*);
