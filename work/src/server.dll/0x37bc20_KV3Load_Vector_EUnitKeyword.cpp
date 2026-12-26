// src: disasm server.dll:0x37bc20 (KV3Load_Vector<EUnitKeyword>, 313 B, 5 chunks);
//      calls out-of-line CUtlVector<EUnitKeyword>::InsertMultipleBefore (server.dll:0xc3150)
//      and CKV3TransferValHelper<EUnitKeyword, void>::LoadValue (server.dll:0xc5d50).
#include "source2/kv3_transfer_load.h"

enum EUnitKeyword : int32_t;

template <> struct CKV3TransferValHelper<EUnitKeyword, void> : KV3LoadStructHelper<EUnitKeyword> {
    static void LoadValue(CKV3TransferLoadContext* pContext, EUnitKeyword& out, const KeyValues3* pValue);
};

extern template int CUtlVector<EUnitKeyword>::InsertMultipleBefore(int, int);

template void KV3Load_Vector<EUnitKeyword>(
    CKV3TransferLoadContext*, const KeyValues3*, CUtlVector<EUnitKeyword>&, KV3LoadHelperBase<EUnitKeyword>::Type*);
