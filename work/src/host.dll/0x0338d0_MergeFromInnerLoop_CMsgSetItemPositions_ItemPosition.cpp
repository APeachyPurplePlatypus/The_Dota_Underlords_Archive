// src: FUN_0x0338d0
// host.dll 0x0338d0 (319 B): RepeatedPtrFieldBase::MergeFromInnerLoop<GenericTypeHandler<CMsgSetItemPositions_ItemPosition>>
// protoc 3.5.1 template instance (vendor repeated_field.h). Element size 0x28.
// Reached from CMsgSetItemPositions::MergeFrom (host.dll 0x0214a0) through the
// item_positions field.
//
// The default constructor, SharedCtor and typed MergeFrom are the protoc output
// for this message (work/protos/gen/base_gcmessages.pb.cc). They are defined inline
// here, in the translation unit that uses them, so the merge loop inlines them the
// way the shipped code does. InitDefaults stays an out-of-line call, as in the
// shipped build.
#include <string.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/base_gcmessages.pb.h"

// src: RTTI CMsgSetItemPositions_ItemPosition
inline CMsgSetItemPositions_ItemPosition::CMsgSetItemPositions_ItemPosition()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_base_5fgcmessages_2eproto::InitDefaultsCMsgSetItemPositions_ItemPosition();
  }
  SharedCtor();
}

// src: RTTI CMsgSetItemPositions_ItemPosition
inline void CMsgSetItemPositions_ItemPosition::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&item_id_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&position_) -
      reinterpret_cast<char*>(&item_id_)) + sizeof(position_));
}

// src: RTTI CMsgSetItemPositions_ItemPosition
inline void CMsgSetItemPositions_ItemPosition::MergeFrom(const CMsgSetItemPositions_ItemPosition& from) {
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      item_id_ = from.item_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      position_ = from.position_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

// src: FUN_0x0214a0
// Driver for the template instance above: merges the item_positions field the way
// the netmsg MergeFrom does (host.dll 0x0214a0).
void MergeFromItemPositions(CMsgSetItemPositions* to, const CMsgSetItemPositions& from) {
  to->mutable_item_positions()->MergeFrom(from.item_positions());
}
