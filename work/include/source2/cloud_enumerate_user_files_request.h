#pragma once

// src: RTTI - CCloud_EnumerateUserFiles_Request, vftable slot 12.
// src: str - steammessages_cloud.steamworkssdk.proto, DescriptorProto at client RVA 0xec0141.
// Field storage and serialization follow the protoc 3.5.1 Message layout.
#include <google/protobuf/generated_message_util.h>
#include <google/protobuf/message.h>
#include <google/protobuf/metadata.h>

namespace pb = google::protobuf;

class CCloud_EnumerateUserFiles_Request final : public pb::Message {
public:
    static const CCloud_EnumerateUserFiles_Request& default_instance();
    bool has_appid() const { return (_has_bits_[0] & 1u) != 0; }
    bool has_extended_details() const { return ((_has_bits_[0] >> 1) & 1u) != 0; }
    bool has_count() const { return ((_has_bits_[0] >> 2) & 1u) != 0; }
    bool has_start_index() const { return ((_has_bits_[0] >> 3) & 1u) != 0; }
    size_t ByteSizeLong() const override;
    bool MergePartialFromCodedStream(pb::io::CodedInputStream* input) override;
    void Clear() override;
    void CopyFrom(const pb::Message& from) override;
    void MergeFrom(const pb::Message& from) override;
    void MergeFrom(const CCloud_EnumerateUserFiles_Request& from);
    void SerializeWithCachedSizes(pb::io::CodedOutputStream* output) const override;

private:
    pb::internal::InternalMetadataWithArena _internal_metadata_;
    pb::internal::HasBits<1> _has_bits_;
    mutable int _cached_size_;
    pb::uint32 appid_;
    bool extended_details_;
    pb::uint32 count_;
    pb::uint32 start_index_;
};
