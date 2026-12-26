// src: RTTI CMsgKickFromParty
// host.dll 0x012040: CMsgKickFromParty::New(::google::protobuf::Arena*) const. It allocates the message,
// then hands it to the arena when one is given.
//
// The constructor and SharedCtor bodies are the protoc 3.5.1 output for this message
// (work/protos/gen/base_gcmessages.pb.cc, base_gcmessages.proto). They are defined inline
// here so New inlines them the way the shipped code does.
#include <string.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/base_gcmessages.pb.h"

inline CMsgKickFromParty::CMsgKickFromParty()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_base_5fgcmessages_2eproto::InitDefaultsCMsgKickFromParty();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CMsgKickFromParty)
}

inline void CMsgKickFromParty::SharedCtor() {
  _cached_size_ = 0;
  steam_id_ = GOOGLE_ULONGLONG(0);
}

CMsgKickFromParty* CMsgKickFromParty::New(::google::protobuf::Arena* arena) const {
  CMsgKickFromParty* n = new CMsgKickFromParty;
  if (arena != NULL) {
    arena->Own(n);
  }
  return n;
}
