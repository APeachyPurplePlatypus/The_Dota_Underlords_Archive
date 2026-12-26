// src: schema - CPublishedFile_Subscribe_Request.proto, protoc 3.5.1
#include "CPublishedFile_Subscribe_Request.pb.h"
#include <google/protobuf/wire_format.h>
#include <google/protobuf/wire_format_lite_inl.h>

size_t CPublishedFile_Subscribe_Request::ByteSizeLong() const {
    using google::protobuf::internal::WireFormat;
    using google::protobuf::internal::WireFormatLite;

    size_t size = 0;
    if (_internal_metadata_.have_unknown_fields())
        size += WireFormat::ComputeUnknownFieldsSize(_internal_metadata_.unknown_fields());

    if (_has_bits_[0] & 15u) {
        if (has_publishedfileid()) {
            // A uint64 varint uses one byte per seven bits, including one for zero.
            const auto id = publishedfileid() | 1;
            const auto high = static_cast<google::protobuf::uint32>(id >> 32);
            using google::protobuf::Bits;
            const auto top = high == 0
                ? Bits::Log2FloorNonZero(static_cast<google::protobuf::uint32>(id))
                : Bits::Log2FloorNonZero(high) + 32;
            // For top in [0,63], (9 * top + 73) / 64 equals 1 + top / 7.
            size += 1 + static_cast<size_t>((9 * top + 73) / 64);
        }
        if (has_list_type())
            size += 1 + WireFormatLite::UInt32Size(list_type());
        if (has_appid())
            size += 1 + WireFormatLite::Int32Size(appid());
        if (has_notify_client())
            size += 2;
    }
    _cached_size_ = google::protobuf::internal::ToCachedSize(size);
    return size;
}
