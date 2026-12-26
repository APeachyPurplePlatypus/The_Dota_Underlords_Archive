// src: RTTI CSOEconItemEquipped
// host.dll 0x006200: CSOEconItemEquipped::New() const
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

inline CSOEconItemEquipped::CSOEconItemEquipped()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_base_5fgcmessages_2eproto::InitDefaultsCSOEconItemEquipped();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CSOEconItemEquipped)
}

inline void CSOEconItemEquipped::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&new_class_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&new_slot_) -
      reinterpret_cast<char*>(&new_class_)) + sizeof(new_slot_));
}

inline CSOEconItemEquipped* CSOEconItemEquipped::New(::google::protobuf::Arena* arena) const {
  CSOEconItemEquipped* n = new CSOEconItemEquipped;
  if (arena != NULL) {
    arena->Own(n);
  }
  return n;
}

CSOEconItemEquipped::~CSOEconItemEquipped() {
  // @@protoc_insertion_point(destructor:CSOEconItemEquipped)
  SharedDtor();
}

void CSOEconItemEquipped::SharedDtor() {
}
