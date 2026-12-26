// src: RTTI CMsgGCToClientPollFileRequest
#include <cstdint>
#include <string>
#include <google/protobuf/message.h>
#include <google/protobuf/unknown_field_set.h>
#include <google/protobuf/generated_message_util.h>
#include <google/protobuf/wire_format_lite.h>
#include <google/protobuf/wire_format.h>

namespace poll_file_request_internal {

// Tagged pointer block: the low bit records whether unknown fields are present.
class MetadataBlock {
 public:
  bool have_unknown_fields() const {
    return (reinterpret_cast<std::uintptr_t>(ptr_) & 1u) != 0;
  }

  const ::google::protobuf::UnknownFieldSet& unknown_fields() const {
    return *reinterpret_cast<const ::google::protobuf::UnknownFieldSet*>(
        reinterpret_cast<std::uintptr_t>(ptr_) &
        ~static_cast<std::uintptr_t>(1));
  }

 private:
  void* ptr_;
};

}  // namespace poll_file_request_internal

class CMsgGCToClientPollFileRequest : public ::google::protobuf::Message {
 public:
  const ::std::string& file_name() const { return file_name_.Get(); }
  ::google::protobuf::uint32 client_version() const { return client_version_; }
  ::google::protobuf::uint32 poll_id() const { return poll_id_; }

  virtual ::google::protobuf::uint8* InternalSerializeWithCachedSizesToArray(
      bool deterministic, ::google::protobuf::uint8* target) const;

 private:
  poll_file_request_internal::MetadataBlock _internal_metadata_;
  ::google::protobuf::internal::HasBits<1> _has_bits_;
  mutable int _cached_size_;
  ::google::protobuf::internal::ArenaStringPtr file_name_;
  ::google::protobuf::uint32 client_version_;
  ::google::protobuf::uint32 poll_id_;
};

::google::protobuf::uint8*
CMsgGCToClientPollFileRequest::InternalSerializeWithCachedSizesToArray(
    bool deterministic, ::google::protobuf::uint8* target) const {
  (void)deterministic;
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void)cached_has_bits;

  cached_has_bits = _has_bits_[0];

  // optional string file_name = 1;
  if (cached_has_bits & 0x00000001u) {
    target = ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->file_name(), target);
  }

  // optional uint32 client_version = 2;
  if (cached_has_bits & 0x00000002u) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(
        2, this->client_version(), target);
  }

  // optional uint32 poll_id = 3;
  if (cached_has_bits & 0x00000004u) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(
        3, this->poll_id(), target);
  }

  if (_internal_metadata_.have_unknown_fields()) {
    target =
        ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
            _internal_metadata_.unknown_fields(), target);
  }

  return target;
}
