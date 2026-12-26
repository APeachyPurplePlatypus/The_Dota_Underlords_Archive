// Reconstructed protobuf method for the shared CCloud_UserFile declaration.
// src: RTTI - CCloud_UserFile::InternalSerializeWithCachedSizesToArray (protoc 3.5.1).
// src: str - field numbers and types from steammessages_cloud.steamworkssdk.proto.
#include "source2/cloud_user_file.h"
#include <google/protobuf/wire_format.h>
#include <google/protobuf/wire_format_lite_inl.h>

pb::uint8* CCloud_UserFile::InternalSerializeWithCachedSizesToArray(
    bool deterministic, pb::uint8* target) const {
    using pb::internal::WireFormatLite;
    const pb::uint32 bits = _has_bits_[0];
    if (bits & 0x08u)
        target = WireFormatLite::WriteUInt32ToArray(1, appid_, target);
    if (bits & 0x04u)
        target = WireFormatLite::WriteUInt64ToArray(2, ugcid_, target);
    if (bits & 0x01u)
        target = WireFormatLite::WriteStringToArray(3, filename_.GetNoArena(), target);
    if (bits & 0x20u)
        target = WireFormatLite::WriteUInt64ToArray(4, timestamp_, target);
    if (bits & 0x10u)
        target = WireFormatLite::WriteUInt32ToArray(5, file_size_, target);
    if (bits & 0x02u)
        target = WireFormatLite::WriteStringToArray(6, url_.GetNoArena(), target);
    if (bits & 0x40u)
        target = WireFormatLite::WriteFixed64ToArray(7, steamid_creator_, target);
    if (_internal_metadata_.have_unknown_fields())
        target = pb::internal::WireFormat::SerializeUnknownFieldsToArray(
            _internal_metadata_.unknown_fields(), target);
    return target;
}
