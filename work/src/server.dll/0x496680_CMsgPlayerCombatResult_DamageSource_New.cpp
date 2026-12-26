// src: RTTI CMsgPlayerCombatResult_DamageSource
// server.dll 0x496680: CMsgPlayerCombatResult_DamageSource::New(::google::protobuf::Arena*)
//
// The constructor and SharedCtor bodies are the protoc 3.5.1 output for this message
// (work/protos/gen/dac_gamemessages.pb.cc). They are defined inline here so New
// inlines them the way the shipped code does.
#include <string.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gamemessages.pb.h"

namespace protobuf_dac_5fgamemessages_2eproto {
inline void InitDefaultsCMsgPlayerCombatResult_DamageSource() {
  static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
  ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgPlayerCombatResult_DamageSourceImpl);
}
}  // namespace protobuf_dac_5fgamemessages_2eproto

inline CMsgPlayerCombatResult_DamageSource::CMsgPlayerCombatResult_DamageSource()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgPlayerCombatResult_DamageSource();
  }
  SharedCtor();
  // @@protoc_insertion_point(constructor:CMsgPlayerCombatResult.DamageSource)
}

inline void CMsgPlayerCombatResult_DamageSource::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&type_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&damage_dealt_) -
      reinterpret_cast<char*>(&type_)) + sizeof(damage_dealt_));
}

CMsgPlayerCombatResult_DamageSource* CMsgPlayerCombatResult_DamageSource::New(::google::protobuf::Arena* arena) const {
  CMsgPlayerCombatResult_DamageSource* n = new CMsgPlayerCombatResult_DamageSource;
  if (arena != NULL) {
    arena->Own(n);
  }
  return n;
}
