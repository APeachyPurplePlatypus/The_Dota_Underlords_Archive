#pragma once
// The loader of a protobuf enum from the name of its value
// src: str "CKV3TransferValHelper<enum EUnitKeyword,void>::LoadValue", "pValueDesc", "Error parsing Protobuf enum value: %s - %s";
//      assert site ...\\src\\game\\shared\\dac\\dac_shareddefs.h line 581 (server.dll:0xc995d8)
// Include the generated message source or header of the enum first.

#include "google/protobuf/descriptor.h"
#include "google/protobuf/generated_enum_reflection.h"
#include "kv3_transfer_load.h"
#include "kv3_transfer_save.h"
#include "tier0/dbg.h"

template <class TProtoEnum>
struct CKV3TransferValHelper<TProtoEnum, typename std::enable_if<google::protobuf::is_proto_enum<TProtoEnum>::value>::type> {
    static void LoadValue(CKV3TransferLoadContext* pContext, TProtoEnum& out, const KeyValues3* pValue) {
        const google::protobuf::EnumDescriptor* pEnumDesc = google::protobuf::GetEnumDescriptor<TProtoEnum>();
        CUtlString strValue;
        KV3Load_String(pValue, &strValue);
        const google::protobuf::EnumValueDescriptor* pValueDesc = pEnumDesc->FindValueByName(strValue.Get());
        AssertAt(pValueDesc, "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\dac\\dac_shareddefs.h", 581);
        if (!pValueDesc)
            pContext->SetError("Error parsing Protobuf enum value: %s - %s", pEnumDesc->name().c_str(), strValue.Get());
        else
            out = static_cast<TProtoEnum>(pValueDesc->number());
    }

    // src: str "CKV3TransferValHelper<enum EUnitKeyword,void>::SaveValue", "Error parsing Protobuf enum value: %s - %u"; line 561 (server.dll:0xc99610)
    static void SaveValue(CKV3TransferSaveContext* pContext, const TProtoEnum& value, KeyValues3* pValue) {
        const google::protobuf::EnumDescriptor* pEnumDesc = google::protobuf::GetEnumDescriptor<TProtoEnum>();
        const google::protobuf::EnumValueDescriptor* pValueDesc = pEnumDesc->FindValueByNumber(value);
        AssertAt(pValueDesc, "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\dac\\dac_shareddefs.h", 561);
        if (!pValueDesc)
            pContext->SetError("Error parsing Protobuf enum value: %s - %u", pEnumDesc->name().c_str(), value);
        else
            pValue->SetString(pValueDesc->name().c_str());
    }
};
