// src: RTTI - CCloud_UserFile::SerializeWithCachedSizes (protoc 3.5.1).
// src: str - field numbers and types from steammessages_cloud.steamworkssdk.proto.
#include "source2/cloud_user_file.h"
#include <google/protobuf/wire_format.h>
#include <google/protobuf/wire_format_lite_inl.h>

void CCloud_UserFile::SerializeWithCachedSizes(pb::io::CodedOutputStream* output) const {
    using pb::internal::WireFormatLite;
    const pb::uint32 bits = _has_bits_[0];
    if (bits & 0x08u)
        WireFormatLite::WriteUInt32(1, appid_, output);
    if (bits & 0x04u)
        WireFormatLite::WriteUInt64(2, ugcid_, output);
    if (bits & 0x01u)
        WireFormatLite::WriteStringMaybeAliased(3, filename_.GetNoArena(), output);
    if (bits & 0x20u)
        WireFormatLite::WriteUInt64(4, timestamp_, output);
    if (bits & 0x10u)
        WireFormatLite::WriteUInt32(5, file_size_, output);
    if (bits & 0x02u)
        WireFormatLite::WriteStringMaybeAliased(6, url_.GetNoArena(), output);
    if (bits & 0x40u)
        WireFormatLite::WriteFixed64(7, steamid_creator_, output);
    if (_internal_metadata_.have_unknown_fields())
        pb::internal::WireFormat::SerializeUnknownFields(_internal_metadata_.unknown_fields(), output);
}
