// src: str - steammessages_cloud.steamworkssdk.proto, DescriptorProto at client RVA 0xec0141.
#include "../../include/source2/cloud_enumerate_user_files_request.h"
#include <google/protobuf/wire_format.h>
#include <google/protobuf/wire_format_lite_inl.h>

// src: RTTI - CCloud_EnumerateUserFiles_Request, protobuf MessageLite parser.
bool CCloud_EnumerateUserFiles_Request::MergePartialFromCodedStream(
    pb::io::CodedInputStream* input) {
    using pb::internal::WireFormatLite;
    for (;;) {
        const auto field = input->ReadTagWithCutoffNoLastTag(127u);
        const pb::uint32 tag = field.first;
        if (!field.second)
            goto unusual;
        switch (WireFormatLite::GetTagFieldNumber(tag)) {
            case 1:
                if (static_cast<pb::uint8>(tag) != 8)
                    goto unusual;
                _has_bits_[0] |= 1u;
                if (!WireFormatLite::ReadPrimitive<pb::uint32, WireFormatLite::TYPE_UINT32>(
                        input, &appid_))
                    return false;
                break;
            case 2:
                if (static_cast<pb::uint8>(tag) != 16)
                    goto unusual;
                _has_bits_[0] |= 2u;
                if (!WireFormatLite::ReadPrimitive<bool, WireFormatLite::TYPE_BOOL>(
                        input, &extended_details_))
                    return false;
                break;
            case 3:
                if (static_cast<pb::uint8>(tag) != 24)
                    goto unusual;
                _has_bits_[0] |= 4u;
                if (!WireFormatLite::ReadPrimitive<pb::uint32, WireFormatLite::TYPE_UINT32>(
                        input, &count_))
                    return false;
                break;
            case 4:
                if (static_cast<pb::uint8>(tag) != 32)
                    goto unusual;
                _has_bits_[0] |= 8u;
                if (!WireFormatLite::ReadPrimitive<pb::uint32, WireFormatLite::TYPE_UINT32>(
                        input, &start_index_))
                    return false;
                break;
            default:
            unusual:
                if (!tag)
                    return true;
                if (!pb::internal::WireFormat::SkipField(
                        input, tag, _internal_metadata_.mutable_unknown_fields()))
                    return false;
        }
    }
}
