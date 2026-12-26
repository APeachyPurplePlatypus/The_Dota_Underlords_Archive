// src: schema - CPlayer_GetNewSteamAnnouncementState_Response.proto, protoc 3.5.1
#include "CPlayer_GetNewSteamAnnouncementState_Response.pb.h"
#include <google/protobuf/wire_format.h>
#include <google/protobuf/wire_format_lite_inl.h>

size_t CPlayer_GetNewSteamAnnouncementState_Response::ByteSizeLong() const {
    using google::protobuf::internal::WireFormat;
    using google::protobuf::internal::WireFormatLite;

    size_t size = 0;
    if (_internal_metadata_.have_unknown_fields())
        size += WireFormat::ComputeUnknownFieldsSize(_internal_metadata_.unknown_fields());

    if (_has_bits_[0] & 31u) {
        if (has_announcement_headline())
            size += 1 + WireFormatLite::StringSize(announcement_headline());
        if (has_announcement_url())
            size += 1 + WireFormatLite::StringSize(announcement_url());
        if (has_state())
            size += 1 + WireFormatLite::Int32Size(state());
        if (has_time_posted())
            size += 1 + WireFormatLite::UInt32Size(time_posted());
        if (has_announcement_gid()) {
            // Count seven-bit groups, including a single group for zero.
            const auto id = announcement_gid() | 1;
            const auto high = static_cast<google::protobuf::uint32>(id >> 32);
            using google::protobuf::Bits;
            const auto top = high == 0
                ? Bits::Log2FloorNonZero(static_cast<google::protobuf::uint32>(id))
                : Bits::Log2FloorNonZero(high) + 32;
            // For top in [0,63], (9 * top + 73) / 64 equals 1 + top / 7.
            size += 1 + static_cast<size_t>((9 * top + 73) / 64);
        }
    }
    _cached_size_ = google::protobuf::internal::ToCachedSize(size);
    return size;
}
