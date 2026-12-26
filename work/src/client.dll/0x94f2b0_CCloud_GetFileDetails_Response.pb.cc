// src: RTTI - CCloud_GetFileDetails_Response::MergePartialFromCodedStream.
// src: str - reconstructed part of steammessages_cloud.steamworkssdk.pb.cc.
// The user file defaults initializer installs the same vtable and empty string
// in both ArenaStringPtr fields as the constructor used by mutable_details().
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/cloud_get_file_details_response.h"
#include <google/protobuf/wire_format.h>
#include <google/protobuf/wire_format_lite_inl.h>

bool CCloud_GetFileDetails_Response::MergePartialFromCodedStream(pb::io::CodedInputStream* input) {
    for (;;) {
        std::pair<pb::uint32, bool> p = input->ReadTagWithCutoffNoLastTag(127u);
        pb::uint32 tag = p.first;
        if (!p.second)
            goto handle_unusual;
        switch (pb::internal::WireFormatLite::GetTagFieldNumber(tag)) {
        case 1:
            if (static_cast<pb::uint8>(tag) != 10)
                goto handle_unusual;
            if (!pb::internal::WireFormatLite::ReadMessage(input, mutable_details()))
                return false;
            break;
        default:
        handle_unusual:
            if (tag == 0)
                return true;
            if (!pb::internal::WireFormat::SkipField(input, tag, _internal_metadata_.mutable_unknown_fields()))
                return false;
        }
    }
}
