// src: RTTI CMsgGCToGCApplyLocalizationDiff
// host.dll 0x0287e0: CMsgGCToGCApplyLocalizationDiff::New(::google::protobuf::Arena*) const
//
// The constructor, SharedCtor and New bodies are the protoc 3.5.1 output for this
// message, copied verbatim. The constructor and SharedCtor are defined inline in this
// translation unit so New inlines them, the way the shipped code does. InitDefaults
// stays an external call (its definition is not in this TU).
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

CMsgGCToGCApplyLocalizationDiff* CMsgGCToGCApplyLocalizationDiff::New(::google::protobuf::Arena* arena) const {
  CMsgGCToGCApplyLocalizationDiff* n = new CMsgGCToGCApplyLocalizationDiff;
  if (arena != NULL) {
    arena->Own(n);
  }
  return n;
}
