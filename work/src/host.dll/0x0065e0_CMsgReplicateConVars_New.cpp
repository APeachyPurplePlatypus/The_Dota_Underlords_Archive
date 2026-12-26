// src: RTTI CMsgReplicateConVars
// host.dll 0x0065e0: CMsgReplicateConVars::New() const, the header-inline wrapper that returns New(NULL).
// With the arena argument a constant NULL, the arena check folds away and the
// function is a plain allocation plus default construction.
//
// The constructor and SharedCtor bodies are the protoc 3.5.1 output for this message
// (work/protos/gen/base_gcmessages.pb.cc, base_gcmessages.proto). They are defined inline
// here so New inlines them the way the shipped code does.
#include <string.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/base_gcmessages.pb.h"

inline CMsgReplicateConVars::CMsgReplicateConVars()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_base_5fgcmessages_2eproto::InitDefaultsCMsgReplicateConVars();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CMsgReplicateConVars)
}

inline void CMsgReplicateConVars::SharedCtor() {
  _cached_size_ = 0;
}

CMsgReplicateConVars* CMsgReplicateConVars::New(::google::protobuf::Arena* arena) const {
  CMsgReplicateConVars* n = new CMsgReplicateConVars;
  if (arena != NULL) {
    arena->Own(n);
  }
  return n;
}
