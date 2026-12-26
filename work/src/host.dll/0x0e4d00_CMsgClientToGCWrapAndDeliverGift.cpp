// src: RTTI CMsgClientToGCWrapAndDeliverGift
#include <google/protobuf/message.h>
#include <google/protobuf/metadata.h>
#include <google/protobuf/generated_message_util.h>
#include <google/protobuf/wire_format.h>
#include <google/protobuf/wire_format_lite.h>
#include <google/protobuf/unknown_field_set.h>

namespace google {
namespace protobuf {
namespace internal {

// Protobuf 3.5.1 helper used by generated serializers to emit preserved
// unknown fields. The wire_format.h header in this tree declares WireFormat
// without it, so declare the prototype the generated code calls.
uint8* InternalSerializeUnknownFieldsToArray(
    const UnknownFieldSet& unknown_fields, uint8* target);

}  // namespace internal
}  // namespace protobuf
}  // namespace google

class CMsgClientToGCWrapAndDeliverGift : public ::google::protobuf::Message {
 public:
  ::google::protobuf::uint64 item_id() const { return item_id_; }
  ::google::protobuf::uint32 give_to_account_id() const {
    return give_to_account_id_;
  }
  const std::string& gift_message() const { return gift_message_.Get(); }

  uint8_t* InternalSerializeWithCachedSizesToArray(
      bool deterministic, uint8_t* target) const;

 private:
  ::google::protobuf::internal::InternalMetadataWithArena _internal_metadata_;
  ::google::protobuf::internal::HasBits<1> _has_bits_;
  ::google::protobuf::internal::ArenaStringPtr gift_message_;
  ::google::protobuf::uint64 item_id_;
  ::google::protobuf::uint32 give_to_account_id_;
  mutable int _cached_size_;
};

uint8_t* CMsgClientToGCWrapAndDeliverGift::
    InternalSerializeWithCachedSizesToArray(bool deterministic,
                                            uint8_t* target) const {
  (void)deterministic;

  const ::google::protobuf::uint32 cached_has_bits = _has_bits_[0];

  if (cached_has_bits & 0x00000002u) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(
        1, this->item_id(), target);
  }

  if (cached_has_bits & 0x00000004u) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(
        2, this->give_to_account_id(), target);
  }

  if (cached_has_bits & 0x00000001u) {
    target = ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->gift_message(), target);
  }

  if (_internal_metadata_.have_unknown_fields()) {
    target = ::google::protobuf::internal::
        InternalSerializeUnknownFieldsToArray(_internal_metadata_.unknown_fields(),
                                              target);
  }

  return target;
}
