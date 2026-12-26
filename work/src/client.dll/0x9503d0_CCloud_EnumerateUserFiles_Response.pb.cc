// src: str - steammessages_cloud.steamworkssdk.proto embedded in client.dll.
// Reconstructed parser for repeated CCloud_UserFile files (1) and optional uint32 total_files (2).
#include "../../include/source2/cloud_enumerate_user_files_response.h"
#include <google/protobuf/wire_format.h>
#include <google/protobuf/wire_format_lite_inl.h>

// src: guess - client 0x950ee0 reuses cleared files or allocates a CCloud_UserFile (0x48 bytes).
extern template CCloud_UserFile* google::protobuf::RepeatedPtrField<CCloud_UserFile>::Add();

// src: RTTI - CCloud_EnumerateUserFiles_Response, MessageLite parse slot.
bool CCloud_EnumerateUserFiles_Response::MergePartialFromCodedStream(
    pb::io::CodedInputStream* input) {
    using pb::internal::WireFormatLite;
    for (;;) {
        const auto parsed = input->ReadTagWithCutoffNoLastTag(127u);
        const pb::uint32 tag = parsed.first;
        if (!parsed.second)
            goto handle_unusual;
        switch (WireFormatLite::GetTagFieldNumber(tag)) {
        case 1:
            if (static_cast<pb::uint8>(tag) != 10)
                goto handle_unusual;
            if (!WireFormatLite::ReadMessage(input, files_.Add()))
                return false;
            break;
        case 2:
            if (static_cast<pb::uint8>(tag) != 16)
                goto handle_unusual;
            _has_bits_[0] |= 1u;
            if (!WireFormatLite::ReadPrimitive<pb::uint32, WireFormatLite::TYPE_UINT32>(
                    input, &total_files_))
                return false;
            break;
        default:
        handle_unusual:
            if (tag == 0)
                return true;
            if (!pb::internal::WireFormat::SkipField(
                    input, tag, _internal_metadata_.mutable_unknown_fields()))
                return false;
            break;
        }
    }
}
