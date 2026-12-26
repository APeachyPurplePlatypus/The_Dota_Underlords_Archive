// src: RTTI - CCloud_EnumerateUserFiles_Request, vftable slot 12.
// src: str - steammessages_cloud.steamworkssdk.proto, DescriptorProto at client RVA 0xec0141.
// Field storage and serialization follow the protoc 3.5.1 Message layout.
#include "../../include/source2/cloud_enumerate_user_files_request.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>
#include <google/protobuf/wire_format.h>
#include <google/protobuf/wire_format_lite_inl.h>

void CCloud_EnumerateUserFiles_Request::SerializeWithCachedSizes(
    pb::io::CodedOutputStream* output) const {
    using pb::internal::WireFormatLite;
    const pb::uint32 cached_has_bits = _has_bits_[0];
    if (cached_has_bits & 1u)
        WireFormatLite::WriteUInt32(1, appid_, output);
    if (cached_has_bits & 2u)
        WireFormatLite::WriteBool(2, extended_details_, output);
    if (cached_has_bits & 4u)
        WireFormatLite::WriteUInt32(3, count_, output);
    if (cached_has_bits & 8u)
        WireFormatLite::WriteUInt32(4, start_index_, output);

    if (_internal_metadata_.have_unknown_fields())
        pb::internal::WireFormat::SerializeUnknownFields(
            _internal_metadata_.unknown_fields(), output);
}

// src: RTTI - CCloud_EnumerateUserFiles_Request, protobuf Message::MergeFrom.
void CCloud_EnumerateUserFiles_Request::MergeFrom(const pb::Message& from) {
    const auto* source =
        pb::internal::DynamicCastToGenerated<const CCloud_EnumerateUserFiles_Request>(&from);
    if (source == nullptr)
        pb::internal::ReflectionOps::Merge(from, this);
    else
        MergeFrom(*source);
}

void CCloud_EnumerateUserFiles_Request::MergeFrom(const CCloud_EnumerateUserFiles_Request& from) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    const pb::uint32 cached_has_bits = from._has_bits_[0];
    if (cached_has_bits & 0xfu) {
        if (cached_has_bits & 1u)
            appid_ = from.appid_;
        if (cached_has_bits & 2u)
            extended_details_ = from.extended_details_;
        if (cached_has_bits & 4u)
            count_ = from.count_;
        if (cached_has_bits & 8u)
            start_index_ = from.start_index_;
        _has_bits_[0] |= cached_has_bits;
    }
}

// src: schema - protoc groups the four scalar fields into one clear range.
void CCloud_EnumerateUserFiles_Request::Clear() {
    if (_has_bits_[0] & 0xfu) {
        ::memset(&appid_, 0, reinterpret_cast<char*>(&start_index_) +
                 sizeof(start_index_) - reinterpret_cast<char*>(&appid_));
    }
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}

// src: RTTI - CCloud_EnumerateUserFiles_Request, protobuf Message::CopyFrom.
void CCloud_EnumerateUserFiles_Request::CopyFrom(const pb::Message& from) {
    if (&from == this)
        return;
    Clear();
    MergeFrom(from);
}

// src: RTTI - CCloud_EnumerateUserFiles_Request, protobuf Message::ByteSizeLong.
size_t CCloud_EnumerateUserFiles_Request::ByteSizeLong() const {
    using pb::internal::WireFormatLite;
    size_t total_size = 0;
    if (_internal_metadata_.have_unknown_fields())
        total_size += pb::internal::WireFormat::ComputeUnknownFieldsSize(
            _internal_metadata_.unknown_fields());

    if (_has_bits_[0] & 0xfu) {
        if (has_appid())
            total_size += 1 + WireFormatLite::UInt32Size(appid_);
        if (has_extended_details())
            total_size += 1 + 1;
        if (has_count())
            total_size += 1 + WireFormatLite::UInt32Size(count_);
        if (has_start_index())
            total_size += 1 + WireFormatLite::UInt32Size(start_index_);
    }
    _cached_size_ = pb::internal::ToCachedSize(total_size);
    return total_size;
}
