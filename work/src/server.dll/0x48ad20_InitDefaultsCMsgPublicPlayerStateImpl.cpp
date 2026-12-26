// src: str - generated_protodac/win64/dac_gamemessages.pb.cc
// Generated default instance and its six once guards from dac_gamemessages.proto.
#include "dac_gamemessages.pb.h"

class CMsgPublicPlayerStateDefaultTypeInternal {
 public:
  ::google::protobuf::internal::ExplicitlyConstructed<CMsgPublicPlayerState>
      _instance;
  ::google::protobuf::uint32 opponent_player_slot_;
  ::google::protobuf::uint32 opponent_neutral_wave_;
} _CMsgPublicPlayerState_default_instance_;

void CMsgPublicPlayerState::InitAsDefaultInstance() {
  ::_CMsgPublicPlayerState_default_instance_.opponent_player_slot_ = 0u;
  ::_CMsgPublicPlayerState_default_instance_.opponent_neutral_wave_ = 0u;
  ::_CMsgPublicPlayerState_default_instance_._instance.get_mutable()->board_buddy_ = const_cast< ::CMsgBoardBuddy*>(
      ::CMsgBoardBuddy::internal_default_instance());
}

namespace protobuf_dac_5fgamemessages_2eproto {

void InitDefaultsCMsgItemSlot() {
  static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
  ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgItemSlotImpl);
}

void InitDefaultsCMsgUnit() {
  static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
  ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgUnitImpl);
}

void InitDefaultsCMsgSynergy() {
  static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
  ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSynergyImpl);
}

void InitDefaultsCMsgPublicPlayerState_LoadoutItem() {
  static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
  ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgPublicPlayerState_LoadoutItemImpl);
}

void InitDefaultsCMsgBoardBuddy() {
  static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
  ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgBoardBuddyImpl);
}

void InitDefaultsCMsgMapProp() {
  static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
  ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgMapPropImpl);
}

void InitDefaultsCMsgPublicPlayerStateImpl() {
  ::google::protobuf::internal::VerifyVersion(
      GOOGLE_PROTOBUF_VERSION, GOOGLE_PROTOBUF_MIN_LIBRARY_VERSION,
      R"(C:\buildworker\dac_rel_win64\build\src\game\server\generated_protodac\win64\dac_gamemessages.pb.cc)");

#ifdef GOOGLE_PROTOBUF_ENFORCE_UNIQUENESS
  ::google::protobuf::internal::InitProtobufDefaultsForceUnique();
#else
  ::google::protobuf::internal::InitProtobufDefaults();
#endif  // GOOGLE_PROTOBUF_ENFORCE_UNIQUENESS
  protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgItemSlot();
  protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgUnit();
  protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgSynergy();
  protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgPublicPlayerState_LoadoutItem();
  protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgBoardBuddy();
  protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgMapProp();
  {
    void* ptr = &::_CMsgPublicPlayerState_default_instance_;
    new (ptr) ::CMsgPublicPlayerState();
    ::google::protobuf::internal::OnShutdownDestroyMessage(ptr);
  }
  ::CMsgPublicPlayerState::InitAsDefaultInstance();
}

}  // namespace protobuf_dac_5fgamemessages_2eproto
