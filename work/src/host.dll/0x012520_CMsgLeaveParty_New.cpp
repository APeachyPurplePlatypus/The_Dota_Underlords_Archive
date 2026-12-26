// src: RTTI CMsgLeaveParty
// host.dll 0x012520: CMsgLeaveParty::New(::google::protobuf::Arena*) const. It allocates the message,
// then hands it to the arena when one is given.
//
// The constructor and SharedCtor bodies are the protoc 3.5.1 output for this message
// (work/protos/gen/base_gcmessages.pb.cc, base_gcmessages.proto). They are defined inline
// here so New inlines them the way the shipped code does.
#include <string.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/base_gcmessages.pb.h"

inline CMsgLeaveParty::CMsgLeaveParty()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_base_5fgcmessages_2eproto::InitDefaultsCMsgLeaveParty();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CMsgLeaveParty)
}

inline void CMsgLeaveParty::SharedCtor() {
  _cached_size_ = 0;
}

CMsgLeaveParty* CMsgLeaveParty::New(::google::protobuf::Arena* arena) const {
  CMsgLeaveParty* n = new CMsgLeaveParty;
  if (arena != NULL) {
    arena->Own(n);
  }
  return n;
}
