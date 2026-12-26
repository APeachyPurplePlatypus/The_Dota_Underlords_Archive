// src: FUN_0x0a8ae0
// host.dll 0x0a8ae0 (327 B): RepeatedPtrFieldBase::MergeFromInnerLoop<RepeatedPtrField<CMsgModifierName_Modifier>::TypeHandler>
// protoc 3.5.1 template instance. Element bytes match several generated classes of the same shape
// (see work/notes/host.dll-0x0a8ae0.md); CMsgModifierName_Modifier is one representative.
// Ctor, SharedCtor and typed MergeFrom are the protoc output (dac_gamemessages.pb.cc) inlined here; InitDefaults stays out of line.
#include <string.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gamemessages.pb.h"

inline CMsgModifierName_Modifier::CMsgModifierName_Modifier()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgModifierName_Modifier();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CMsgModifierName.Modifier)
}

inline void CMsgModifierName_Modifier::SharedCtor() {
  _cached_size_ = 0;
  modifier_name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  modifier_id_ = 0u;
}

inline void CMsgModifierName_Modifier::MergeFrom(const CMsgModifierName_Modifier& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgModifierName.Modifier)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_modifier_name();
      modifier_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.modifier_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      modifier_id_ = from.modifier_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

// src: RTTI CMsgModifierName_Modifier
void DriveMerge(::google::protobuf::RepeatedPtrField<CMsgModifierName_Modifier>* to, const ::google::protobuf::RepeatedPtrField<CMsgModifierName_Modifier>& from) {
  to->MergeFrom(from);
}
