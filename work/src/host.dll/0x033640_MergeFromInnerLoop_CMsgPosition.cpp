// src: FUN_0x033640
// host.dll 0x033640 (316 B): RepeatedPtrFieldBase::MergeFromInnerLoop<GenericTypeHandler<E>>
// protoc 3.5.1 template instance (vendor repeated_field.h). Element size 0x20.
// Reached from a typed MergeFrom of the parent message (host.dll 0x01c72b) through its
// second repeated field.
//
// The instance code depends only on the element's size and on how its constructor
// zeroes its fields, not on which message class E is (Merge is an out-of-line call, and
// relocations are masked when comparing). CMsgPosition has the same footprint: its
// SharedCtor zeroes one 8-byte block at +0x18. Other classes that produce identical
// bytes include CSOEconItemEquipped, CMsgUnitMeterDetail and CMsgHistogram_HistogramBucket.
//
// The default constructor, SharedCtor and typed MergeFrom are the protoc output for
// CMsgPosition (work/protos/gen/dac_gamemessages.pb.cc). They are defined inline here,
// in the translation unit that uses them, so the merge loop inlines them the way the
// shipped code does. InitDefaults stays an out-of-line call.
#include <string.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gamemessages.pb.h"

// src: RTTI CMsgPosition
inline CMsgPosition::CMsgPosition()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgPosition();
  }
  SharedCtor();
}

// src: RTTI CMsgPosition
inline void CMsgPosition::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&x_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&y_) -
      reinterpret_cast<char*>(&x_)) + sizeof(y_));
}

// src: RTTI CMsgPosition
inline void CMsgPosition::MergeFrom(const CMsgPosition& from) {
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      x_ = from.x_;
    }
    if (cached_has_bits & 0x00000002u) {
      y_ = from.y_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

// src: FUN_0x01c72b
// Driver for the template instance above: merges a repeated CMsgPosition field the way
// the parent typed MergeFrom does (host.dll 0x01c72b).
void MergeFromRepeatedCMsgPosition(::google::protobuf::RepeatedPtrField<CMsgPosition>* to,
                                   const ::google::protobuf::RepeatedPtrField<CMsgPosition>& from) {
  to->MergeFrom(from);
}
