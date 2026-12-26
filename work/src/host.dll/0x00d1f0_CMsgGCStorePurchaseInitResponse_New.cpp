// src: RTTI CMsgGCStorePurchaseInitResponse
// host.dll 0x00d1f0: CMsgGCStorePurchaseInitResponse::New(::google::protobuf::Arena*)
//
// The constructor and SharedCtor bodies are the protoc 3.5.1 output for this
// message (work/protos/gen/base_gcmessages.pb.cc, base_gcmessages.proto). They are
// defined inline here, in the translation unit that uses them, so New inlines them
// the way the shipped code does. The allocation goes through the tier0 allocator.
#include <string.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/base_gcmessages.pb.h"

inline CMsgGCStorePurchaseInitResponse::CMsgGCStorePurchaseInitResponse()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_base_5fgcmessages_2eproto::InitDefaultsCMsgGCStorePurchaseInitResponse();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CMsgGCStorePurchaseInitResponse)
}

inline void CMsgGCStorePurchaseInitResponse::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&txn_id_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&result_) -
      reinterpret_cast<char*>(&txn_id_)) + sizeof(result_));
}

CMsgGCStorePurchaseInitResponse* CMsgGCStorePurchaseInitResponse::New(::google::protobuf::Arena* arena) const {
  CMsgGCStorePurchaseInitResponse* n = new CMsgGCStorePurchaseInitResponse;
  if (arena != NULL) {
    arena->Own(n);
  }
  return n;
}
