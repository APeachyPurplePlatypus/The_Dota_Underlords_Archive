// src: RTTI CMsgApplyStrangePart
// host.dll 0x018cc0: CMsgApplyStrangePart::New(::google::protobuf::Arena*) const. It allocates the message,
// then hands it to the arena when one is given.
//
// The constructor and SharedCtor bodies are the protoc 3.5.1 output for this message
// (work/protos/gen/base_gcmessages.pb.cc, base_gcmessages.proto). They are defined inline
// here so New inlines them the way the shipped code does.
#include <string.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/base_gcmessages.pb.h"

inline CMsgApplyStrangePart::CMsgApplyStrangePart()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_base_5fgcmessages_2eproto::InitDefaultsCMsgApplyStrangePart();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CMsgApplyStrangePart)
}

inline void CMsgApplyStrangePart::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&strange_part_item_id_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&item_item_id_) -
      reinterpret_cast<char*>(&strange_part_item_id_)) + sizeof(item_item_id_));
}

CMsgApplyStrangePart* CMsgApplyStrangePart::New(::google::protobuf::Arena* arena) const {
  CMsgApplyStrangePart* n = new CMsgApplyStrangePart;
  if (arena != NULL) {
    arena->Own(n);
  }
  return n;
}
