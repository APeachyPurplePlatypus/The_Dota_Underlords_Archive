// src: client.dll 0x96aef0, RTTI CPublishedFile_GetDetails_Request, protoc 3.5.1 CopyFrom(Message).
#include "publishedfile_get_details_request.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

// The repeated ID merge is instantiated out of line in the client.
extern template void google::protobuf::RepeatedField<google::protobuf::uint64>::MergeFrom(
    const google::protobuf::RepeatedField<google::protobuf::uint64>&);

void CPublishedFile_GetDetails_Request::CopyFrom(const ::google::protobuf::Message& from) {
  if (&from == this) return;

  publishedfileids_.Clear();
  if (_has_bits_[0] & 63u) {
    ::memset(&includetags_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&short_description_) -
        reinterpret_cast<char*>(&includetags_)) + sizeof(short_description_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();

  const CPublishedFile_GetDetails_Request* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CPublishedFile_GetDetails_Request>(
          &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    _internal_metadata_.MergeFrom(source->_internal_metadata_);
    publishedfileids_.MergeFrom(source->publishedfileids_);
    const auto cached_has_bits = source->_has_bits_[0];
    if (cached_has_bits & 63u) {
      if (cached_has_bits & 0x00000001u) {
        includetags_ = source->includetags_;
      }
      if (cached_has_bits & 0x00000002u) {
        includeadditionalpreviews_ = source->includeadditionalpreviews_;
      }
      if (cached_has_bits & 0x00000004u) {
        includechildren_ = source->includechildren_;
      }
      if (cached_has_bits & 0x00000008u) {
        includekvtags_ = source->includekvtags_;
      }
      if (cached_has_bits & 0x00000010u) {
        includevotes_ = source->includevotes_;
      }
      if (cached_has_bits & 0x00000020u) {
        short_description_ = source->short_description_;
      }
      _has_bits_[0] |= cached_has_bits;
    }
  }
}
