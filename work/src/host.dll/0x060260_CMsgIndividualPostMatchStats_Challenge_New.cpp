// src: RTTI CMsgIndividualPostMatchStats_Challenge
// host.dll 0x060260: CMsgIndividualPostMatchStats_Challenge::New(::google::protobuf::Arena*) const
//
// The constructor, SharedCtor and New bodies are the protoc 3.5.1 output for this
// message, copied verbatim. The constructor and SharedCtor are defined inline in this
// translation unit so New inlines them, the way the shipped code does. InitDefaults
// stays an external call (its definition is not in this TU).
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gamemessages.pb.h"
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

inline CMsgIndividualPostMatchStats_Challenge::CMsgIndividualPostMatchStats_Challenge()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgIndividualPostMatchStats_Challenge();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CMsgIndividualPostMatchStats.Challenge)
}

inline void CMsgIndividualPostMatchStats_Challenge::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&slot_id_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&claimed_) -
      reinterpret_cast<char*>(&slot_id_)) + sizeof(claimed_));
}

CMsgIndividualPostMatchStats_Challenge* CMsgIndividualPostMatchStats_Challenge::New(::google::protobuf::Arena* arena) const {
  CMsgIndividualPostMatchStats_Challenge* n = new CMsgIndividualPostMatchStats_Challenge;
  if (arena != NULL) {
    arena->Own(n);
  }
  return n;
}
