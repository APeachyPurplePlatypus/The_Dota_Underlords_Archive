// src: RTTI PublishedFileDetails_Preview, published_file_details.proto
#include "published_file_details.pb.h"
#include <google/protobuf/wire_format.h>
#include <google/protobuf/wire_format_lite_inl.h>

size_t PublishedFileDetails_Preview::ByteSizeLong() const {
    using google::protobuf::internal::WireFormat;
    using google::protobuf::internal::WireFormatLite;
    using google::protobuf::Bits;

    size_t total = 0;
    if (_internal_metadata_.have_unknown_fields())
        total += WireFormat::ComputeUnknownFieldsSize(_internal_metadata_.unknown_fields());

    // Each of the six fields has a one-byte tag.
    if (_has_bits_[0] & 63u) {
        if (has_url())
            total += 1 + WireFormatLite::StringSize(url());
        if (has_filename())
            total += 1 + WireFormatLite::StringSize(filename());
        if (has_youtubevideoid())
            total += 1 + WireFormatLite::StringSize(youtubevideoid());
        if (has_previewid()) {
            // Protobuf 3.5.1 VarintSize64 uses the highest set bit to count
            // seven-bit groups. Setting the low bit also handles zero.
            const auto value = previewid() | 1;
            const unsigned high = static_cast<unsigned>(value >> 32);
            const unsigned highestBit = high == 0
                ? Bits::Log2FloorNonZero(static_cast<unsigned>(value))
                : 32 + Bits::Log2FloorNonZero(high);
            total += 1 + static_cast<size_t>((highestBit * 9 + 73) / 64);
        }
        if (has_sortorder())
            total += 1 + WireFormatLite::UInt32Size(sortorder());
        if (has_size())
            total += 1 + WireFormatLite::UInt32Size(size());
    }

    GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
    _cached_size_ = google::protobuf::internal::ToCachedSize(total);
    GOOGLE_SAFE_CONCURRENT_WRITES_END();
    return total;
}
