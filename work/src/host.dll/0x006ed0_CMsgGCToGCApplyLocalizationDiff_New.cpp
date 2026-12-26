// src: RTTI CMsgGCToGCApplyLocalizationDiff
// host.dll 0x006ed0: CMsgGCToGCApplyLocalizationDiff::New() const
//
// The constructor, SharedCtor, New(Arena*) and destructor bodies are the protoc
// 3.5.1 output for this message, copied verbatim. The constructor, SharedCtor and
// New(Arena*) are inline here so the header's New() inlines them, as the shipped
// code does. The destructor is the key function that emits the vtable (which
// references New()). InitDefaults stays an external call.
#include "../../protos/tier0_new.h"
#include "../../protos/gen/base_gcmessages.pb.h"
#include <algorithm>
#include <google/protobuf/stubs/common.h>
#include <google/protobuf/stubs/port.h>
#include <google/protobuf/stubs/once.h>
#include <google/protobuf/io/coded_stream.h>
#include <google/protobuf/wire_format_lite_inl.h>
#include <google/protobuf/descriptor.h>
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>
#include <google/protobuf/wire_format.h>

inline CMsgGCToGCApplyLocalizationDiff::CMsgGCToGCApplyLocalizationDiff()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_base_5fgcmessages_2eproto::InitDefaultsCMsgGCToGCApplyLocalizationDiff();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CMsgGCToGCApplyLocalizationDiff)
}

inline void CMsgGCToGCApplyLocalizationDiff::SharedCtor() {
  _cached_size_ = 0;
  packed_diff_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  language_ = 0u;
}

inline CMsgGCToGCApplyLocalizationDiff* CMsgGCToGCApplyLocalizationDiff::New(::google::protobuf::Arena* arena) const {
  CMsgGCToGCApplyLocalizationDiff* n = new CMsgGCToGCApplyLocalizationDiff;
  if (arena != NULL) {
    arena->Own(n);
  }
  return n;
}

CMsgGCToGCApplyLocalizationDiff::~CMsgGCToGCApplyLocalizationDiff() {
  // @@protoc_insertion_point(destructor:CMsgGCToGCApplyLocalizationDiff)
  SharedDtor();
}

void CMsgGCToGCApplyLocalizationDiff::SharedDtor() {
  packed_diff_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}
