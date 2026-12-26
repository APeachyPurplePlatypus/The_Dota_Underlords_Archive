// src: RTTI CSOEconItemEquipped
// host.dll 0x01a460: CSOEconItemEquipped::New(::google::protobuf::Arena*) const. It allocates the
// message, then hands it to the arena when one is given.
//
// The constructor and SharedCtor bodies are the protoc 3.5.1 output for this message
// (work/protos/gen/base_gcmessages.pb.cc, base_gcmessages.proto). They are defined inline
// here so New inlines them the way the shipped code does.
#include <string.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/base_gcmessages.pb.h"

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

CSOEconItemEquipped* CSOEconItemEquipped::New(::google::protobuf::Arena* arena) const {
  CSOEconItemEquipped* n = new CSOEconItemEquipped;
  if (arena != NULL) {
    arena->Own(n);
  }
  return n;
}
