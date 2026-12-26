// src: str and mac552 __PRETTY_FUNCTION__ "static void CKV3TransferValHelper<...>::LoadValue(...)";
//      caller server.dll:0x2ee4ab; reuses source2/kv3_transfer_load.h.
// Explicit instantiation of CKV3TransferValHelper<double, void>::LoadValue (server.dll:0x3798b0, 201 B).

#include "source2/kv3_transfer_load.h"

template void CKV3TransferValHelper<double, void>::LoadValue(
    CKV3TransferLoadContext* pContext, double& out, const KeyValues3* pValue);
