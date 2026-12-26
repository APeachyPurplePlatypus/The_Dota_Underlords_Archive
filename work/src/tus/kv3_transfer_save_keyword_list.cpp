// Writes a list of unit keywords to KV3
// src: str "CKV3TransferValHelper<enum EUnitKeyword,void>::SaveValue"

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "dac_gamemessages.pb.cc"
#include "source2/kv3_transfer_save_proto_enum.h"

// server.dll:0x375350 (447 B)
template void KV3Save_Member<CUtlVector<EUnitKeyword> >(CKV3TransferSaveContext*, const CKV3MemberName&, const CUtlVector<EUnitKeyword>&);
