// src: RTTI CMsgSortItems
// host.dll 0x006320: CMsgSortItems::New() const, the header-inline wrapper that returns New(NULL).
// With the arena argument a constant NULL, the arena check folds away and the
// function is a plain allocation plus default construction.
//
// The constructor and SharedCtor bodies are the protoc 3.5.1 output for this message
// (work/protos/gen/base_gcmessages.pb.cc, base_gcmessages.proto). They are defined inline
// here so New inlines them the way the shipped code does.
#include <string.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/base_gcmessages.pb.h"

inline CMsgSortItems::CMsgSortItems()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_base_5fgcmessages_2eproto::InitDefaultsCMsgSortItems();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CMsgSortItems)
}

inline void CMsgSortItems::SharedCtor() {
  _cached_size_ = 0;
  sort_type_ = 0u;
}

CMsgSortItems* CMsgSortItems::New(::google::protobuf::Arena* arena) const {
  CMsgSortItems* n = new CMsgSortItems;
  if (arena != NULL) {
    arena->Own(n);
  }
  return n;
}
