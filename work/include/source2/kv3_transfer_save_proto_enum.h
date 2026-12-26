#pragma once
// The saver of a protobuf enum: it writes the name of the value
// src: str "CKV3TransferValHelper<enum EUnitKeyword,void>::SaveValue", "pValueDesc", "Error parsing Protobuf enum value: %s - %u"
// Include the generated message source or header of the enum first.

#include "google/protobuf/descriptor.h"
#include "google/protobuf/generated_enum_reflection.h"
#include "kv3_transfer_load_proto_enum.h"
#include "kv3_transfer_save.h"

template <class TProtoEnum>
inline typename std::enable_if<google::protobuf::is_proto_enum<TProtoEnum>::value>::type KV3Save_Value(CKV3TransferSaveContext* pContext, KeyValues3* pValue, const TProtoEnum& value) {
    CKV3TransferValHelper<TProtoEnum, void>::SaveValue(pContext, value, pValue);
}
