// src: FUN_0x033780
// host.dll 0x033780 (327 B): RepeatedPtrFieldBase::MergeFromInnerLoop<RepeatedPtrField<CMsgConVarValue>::TypeHandler>
// protoc 3.5.1 template instance. Element bytes match several generated classes of the same shape
// (see work/notes/host.dll-0x033780.md); CMsgConVarValue is one representative.
// Ctor, SharedCtor and typed MergeFrom are the protoc output (base_gcmessages.pb.cc) inlined here; InitDefaults stays out of line.
#include <string.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/base_gcmessages.pb.h"

inline CMsgConVarValue::CMsgConVarValue()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_base_5fgcmessages_2eproto::InitDefaultsCMsgConVarValue();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CMsgConVarValue)
}

inline void CMsgConVarValue::SharedCtor() {
  _cached_size_ = 0;
  name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  value_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

inline void CMsgConVarValue::MergeFrom(const CMsgConVarValue& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgConVarValue)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_name();
      name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.name_);
    }
    if (cached_has_bits & 0x00000002u) {
      set_has_value();
      value_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.value_);
    }
  }
}

// src: RTTI CMsgConVarValue
void DriveMerge(::google::protobuf::RepeatedPtrField<CMsgConVarValue>* to, const ::google::protobuf::RepeatedPtrField<CMsgConVarValue>& from) {
  to->MergeFrom(from);
}
