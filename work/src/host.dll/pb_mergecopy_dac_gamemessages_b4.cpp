// src: RTTI (protoc 3.5.1 dac_gamemessages.proto MergeFrom/CopyFrom batch 4)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gamemessages.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CMsgPrivatePlayerState_ItemChoiceReward::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgPrivatePlayerState.ItemChoiceReward)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  choices_.Clear();
  reward_id_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgPrivatePlayerState_ItemChoiceReward::MergeFrom(const CMsgPrivatePlayerState_ItemChoiceReward& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgPrivatePlayerState.ItemChoiceReward)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  choices_.MergeFrom(from.choices_);
  if (from.has_reward_id()) {
    set_reward_id(from.reward_id());
  }
}

void CMsgPrivatePlayerState_ItemChoiceReward::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgPrivatePlayerState.ItemChoiceReward)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgPrivatePlayerState_ItemChoiceReward* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgPrivatePlayerState_ItemChoiceReward>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgPrivatePlayerState.ItemChoiceReward)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgPrivatePlayerState.ItemChoiceReward)
    MergeFrom(*source);
  }
}

void CMsgPrivatePlayerState_ItemChoiceReward::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgPrivatePlayerState.ItemChoiceReward)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgPublicPostMatchStats::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgPublicPostMatchStats)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  players_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&match_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&game_mode_) -
        reinterpret_cast<char*>(&match_id_)) + sizeof(game_mode_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgPublicPostMatchStats::MergeFrom(const CMsgPublicPostMatchStats& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgPublicPostMatchStats)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  players_.MergeFrom(from.players_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      match_id_ = from.match_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      game_mode_ = from.game_mode_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgPublicPostMatchStats::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgPublicPostMatchStats)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgPublicPostMatchStats* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgPublicPostMatchStats>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgPublicPostMatchStats)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgPublicPostMatchStats)
    MergeFrom(*source);
  }
}

void CMsgPublicPostMatchStats::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgPublicPostMatchStats)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgPublicPostMatchStats_PlayerInfo::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgPublicPostMatchStats.PlayerInfo)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  rounds_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!persona_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*persona_name_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 254u) {
    ::memset(&player_slot_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&lobby_team_) -
        reinterpret_cast<char*>(&player_slot_)) + sizeof(lobby_team_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgPublicPostMatchStats_PlayerInfo::MergeFrom(const CMsgPublicPostMatchStats_PlayerInfo& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgPublicPostMatchStats.PlayerInfo)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  rounds_.MergeFrom(from.rounds_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_persona_name();
      persona_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.persona_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      player_slot_ = from.player_slot_;
    }
    if (cached_has_bits & 0x00000004u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      is_human_player_ = from.is_human_player_;
    }
    if (cached_has_bits & 0x00000010u) {
      mmr_level_ = from.mmr_level_;
    }
    if (cached_has_bits & 0x00000020u) {
      global_leaderboard_rank_ = from.global_leaderboard_rank_;
    }
    if (cached_has_bits & 0x00000040u) {
      final_position_ = from.final_position_;
    }
    if (cached_has_bits & 0x00000080u) {
      lobby_team_ = from.lobby_team_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgPublicPostMatchStats_PlayerInfo::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgPublicPostMatchStats.PlayerInfo)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgPublicPostMatchStats_PlayerInfo* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgPublicPostMatchStats_PlayerInfo>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgPublicPostMatchStats.PlayerInfo)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgPublicPostMatchStats.PlayerInfo)
    MergeFrom(*source);
  }
}

void CMsgPublicPostMatchStats_PlayerInfo::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgPublicPostMatchStats.PlayerInfo)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgPublicPostMatchStats_PlayerPerRoundInfo::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgPublicPostMatchStats.PlayerPerRoundInfo)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  units_.Clear();
  synergies_.Clear();
  item_slots_.Clear();
  underlord_selected_talents_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 63u) {
    ::memset(&gold_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&net_worth_) -
        reinterpret_cast<char*>(&gold_)) + sizeof(net_worth_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgPublicPostMatchStats_PlayerPerRoundInfo::MergeFrom(const CMsgPublicPostMatchStats_PlayerPerRoundInfo& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgPublicPostMatchStats.PlayerPerRoundInfo)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  units_.MergeFrom(from.units_);
  synergies_.MergeFrom(from.synergies_);
  item_slots_.MergeFrom(from.item_slots_);
  underlord_selected_talents_.MergeFrom(from.underlord_selected_talents_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 63u) {
    if (cached_has_bits & 0x00000001u) {
      gold_ = from.gold_;
    }
    if (cached_has_bits & 0x00000002u) {
      health_ = from.health_;
    }
    if (cached_has_bits & 0x00000004u) {
      level_ = from.level_;
    }
    if (cached_has_bits & 0x00000008u) {
      wins_ = from.wins_;
    }
    if (cached_has_bits & 0x00000010u) {
      losses_ = from.losses_;
    }
    if (cached_has_bits & 0x00000020u) {
      net_worth_ = from.net_worth_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgPublicPostMatchStats_PlayerPerRoundInfo::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgPublicPostMatchStats.PlayerPerRoundInfo)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgPublicPostMatchStats_PlayerPerRoundInfo* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgPublicPostMatchStats_PlayerPerRoundInfo>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgPublicPostMatchStats.PlayerPerRoundInfo)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgPublicPostMatchStats.PlayerPerRoundInfo)
    MergeFrom(*source);
  }
}

void CMsgPublicPostMatchStats_PlayerPerRoundInfo::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgPublicPostMatchStats.PlayerPerRoundInfo)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgRecordLocalBotStats::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRecordLocalBotStats)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!serialized_msg_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*serialized_msg_.UnsafeRawStringPointer())->clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgRecordLocalBotStats::MergeFrom(const CMsgRecordLocalBotStats& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgRecordLocalBotStats)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_serialized_msg()) {
    set_has_serialized_msg();
    serialized_msg_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.serialized_msg_);
  }
}

void CMsgRecordLocalBotStats::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRecordLocalBotStats)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRecordLocalBotStats* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRecordLocalBotStats>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRecordLocalBotStats)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRecordLocalBotStats)
    MergeFrom(*source);
  }
}

void CMsgRecordLocalBotStats::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRecordLocalBotStats)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgRoundCombat::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRoundCombat)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  snapshots_.Clear();
  events_.Clear();
  meter_snapshots_.Clear();
  combat_highlights_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 127u) {
    ::memset(&round_number_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&mirrored_) -
        reinterpret_cast<char*>(&round_number_)) + sizeof(mirrored_));
  }
  clear_opponent();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgRoundCombat::MergeFrom(const CMsgRoundCombat& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgRoundCombat)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  snapshots_.MergeFrom(from.snapshots_);
  events_.MergeFrom(from.events_);
  meter_snapshots_.MergeFrom(from.meter_snapshots_);
  combat_highlights_.MergeFrom(from.combat_highlights_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 127u) {
    if (cached_has_bits & 0x00000001u) {
      round_number_ = from.round_number_;
    }
    if (cached_has_bits & 0x00000002u) {
      combat_duration_ = from.combat_duration_;
    }
    if (cached_has_bits & 0x00000004u) {
      combat_intro_duration_ = from.combat_intro_duration_;
    }
    if (cached_has_bits & 0x00000008u) {
      added_time_before_results_ = from.added_time_before_results_;
    }
    if (cached_has_bits & 0x00000010u) {
      result_ = from.result_;
    }
    if (cached_has_bits & 0x00000020u) {
      player_player_slot_ = from.player_player_slot_;
    }
    if (cached_has_bits & 0x00000040u) {
      mirrored_ = from.mirrored_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  switch (from.opponent_case()) {
    case kOpponentPlayerSlot: {
      set_opponent_player_slot(from.opponent_player_slot());
      break;
    }
    case kOpponentNeutralWave: {
      set_opponent_neutral_wave(from.opponent_neutral_wave());
      break;
    }
    case OPPONENT_NOT_SET: {
      break;
    }
  }
}

void CMsgRoundCombat::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRoundCombat)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRoundCombat* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRoundCombat>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRoundCombat)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRoundCombat)
    MergeFrom(*source);
  }
}

void CMsgRoundCombat::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRoundCombat)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgRoundCombatGlobal::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRoundCombatGlobal)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  combat_player_slot_to_events_.Clear();
  round_number_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgRoundCombatGlobal::MergeFrom(const CMsgRoundCombatGlobal& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgRoundCombatGlobal)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  combat_player_slot_to_events_.MergeFrom(from.combat_player_slot_to_events_);
  if (from.has_round_number()) {
    set_round_number(from.round_number());
  }
}

void CMsgRoundCombatGlobal::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRoundCombatGlobal)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRoundCombatGlobal* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRoundCombatGlobal>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRoundCombatGlobal)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRoundCombatGlobal)
    MergeFrom(*source);
  }
}

void CMsgRoundCombatGlobal::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRoundCombatGlobal)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRoundCombatGlobal.CombatPlayerSlotToEventsEntry)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(value_ != NULL);
    value_->Clear();
  }
  key_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry::MergeFrom(const CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgRoundCombatGlobal.CombatPlayerSlotToEventsEntry)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_value()->::CMsgRoundCombatGlobal_EventList::MergeFrom(from.value());
    }
    if (cached_has_bits & 0x00000002u) {
      key_ = from.key_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRoundCombatGlobal.CombatPlayerSlotToEventsEntry)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRoundCombatGlobal.CombatPlayerSlotToEventsEntry)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRoundCombatGlobal.CombatPlayerSlotToEventsEntry)
    MergeFrom(*source);
  }
}

void CMsgRoundCombatGlobal_CombatPlayerSlotToEventsEntry::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRoundCombatGlobal.CombatPlayerSlotToEventsEntry)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToClientChatMsg::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToClientChatMsg)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!custom_text_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*custom_text_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 254u) {
    ::memset(&player_slot_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&board_spray_y_) -
        reinterpret_cast<char*>(&player_slot_)) + sizeof(board_spray_y_));
  }
  sprayed_board_player_slot_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToClientChatMsg::MergeFrom(const CMsgServerToClientChatMsg& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToClientChatMsg)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_custom_text();
      custom_text_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.custom_text_);
    }
    if (cached_has_bits & 0x00000002u) {
      player_slot_ = from.player_slot_;
    }
    if (cached_has_bits & 0x00000004u) {
      message_id_ = from.message_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      notification_id_ = from.notification_id_;
    }
    if (cached_has_bits & 0x00000010u) {
      chat_type_ = from.chat_type_;
    }
    if (cached_has_bits & 0x00000020u) {
      board_spray_id_ = from.board_spray_id_;
    }
    if (cached_has_bits & 0x00000040u) {
      board_spray_x_ = from.board_spray_x_;
    }
    if (cached_has_bits & 0x00000080u) {
      board_spray_y_ = from.board_spray_y_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 0x00000100u) {
    set_sprayed_board_player_slot(from.sprayed_board_player_slot());
  }
}

void CMsgServerToClientChatMsg::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToClientChatMsg)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToClientChatMsg* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToClientChatMsg>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToClientChatMsg)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToClientChatMsg)
    MergeFrom(*source);
  }
}

void CMsgServerToClientChatMsg::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToClientChatMsg)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToClientClickMsg::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToClientClickMsg)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 63u) {
    ::memset(&click_type_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&click_z_) -
        reinterpret_cast<char*>(&click_type_)) + sizeof(click_z_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToClientClickMsg::MergeFrom(const CMsgServerToClientClickMsg& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToClientClickMsg)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 63u) {
    if (cached_has_bits & 0x00000001u) {
      click_type_ = from.click_type_;
    }
    if (cached_has_bits & 0x00000002u) {
      source_player_slot_ = from.source_player_slot_;
    }
    if (cached_has_bits & 0x00000004u) {
      target_player_slot_ = from.target_player_slot_;
    }
    if (cached_has_bits & 0x00000008u) {
      click_x_ = from.click_x_;
    }
    if (cached_has_bits & 0x00000010u) {
      click_y_ = from.click_y_;
    }
    if (cached_has_bits & 0x00000020u) {
      click_z_ = from.click_z_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServerToClientClickMsg::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToClientClickMsg)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToClientClickMsg* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToClientClickMsg>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToClientClickMsg)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToClientClickMsg)
    MergeFrom(*source);
  }
}

void CMsgServerToClientClickMsg::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToClientClickMsg)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToClientNotificationChanged::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToClientNotificationChanged)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  subtypes_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&notification_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&upvotes_) -
        reinterpret_cast<char*>(&notification_id_)) + sizeof(upvotes_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToClientNotificationChanged::MergeFrom(const CMsgServerToClientNotificationChanged& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToClientNotificationChanged)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  subtypes_.MergeFrom(from.subtypes_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      notification_id_ = from.notification_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      upvotes_ = from.upvotes_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServerToClientNotificationChanged::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToClientNotificationChanged)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToClientNotificationChanged* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToClientNotificationChanged>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToClientNotificationChanged)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToClientNotificationChanged)
    MergeFrom(*source);
  }
}

void CMsgServerToClientNotificationChanged::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToClientNotificationChanged)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToClientNotificationChanged_UpvoteSubtype::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToClientNotificationChanged.UpvoteSubtype)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&upvotes_) -
        reinterpret_cast<char*>(&item_id_)) + sizeof(upvotes_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToClientNotificationChanged_UpvoteSubtype::MergeFrom(const CMsgServerToClientNotificationChanged_UpvoteSubtype& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToClientNotificationChanged.UpvoteSubtype)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      item_id_ = from.item_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      upvotes_ = from.upvotes_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServerToClientNotificationChanged_UpvoteSubtype::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToClientNotificationChanged.UpvoteSubtype)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToClientNotificationChanged_UpvoteSubtype* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToClientNotificationChanged_UpvoteSubtype>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToClientNotificationChanged.UpvoteSubtype)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToClientNotificationChanged.UpvoteSubtype)
    MergeFrom(*source);
  }
}

void CMsgServerToClientNotificationChanged_UpvoteSubtype::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToClientNotificationChanged.UpvoteSubtype)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToClientTeammateDuosMessage::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToClientTeammateDuosMessage)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&teammate_slot_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&target_id_) -
        reinterpret_cast<char*>(&teammate_slot_)) + sizeof(target_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToClientTeammateDuosMessage::MergeFrom(const CMsgServerToClientTeammateDuosMessage& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToClientTeammateDuosMessage)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      teammate_slot_ = from.teammate_slot_;
    }
    if (cached_has_bits & 0x00000002u) {
      message_type_ = from.message_type_;
    }
    if (cached_has_bits & 0x00000004u) {
      target_type_ = from.target_type_;
    }
    if (cached_has_bits & 0x00000008u) {
      target_id_ = from.target_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServerToClientTeammateDuosMessage::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToClientTeammateDuosMessage)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToClientTeammateDuosMessage* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToClientTeammateDuosMessage>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToClientTeammateDuosMessage)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToClientTeammateDuosMessage)
    MergeFrom(*source);
  }
}

void CMsgServerToClientTeammateDuosMessage::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToClientTeammateDuosMessage)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgShopItem::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgShopItem)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  keywords_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&unit_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&will_combine_three_stars_) -
        reinterpret_cast<char*>(&unit_id_)) + sizeof(will_combine_three_stars_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgShopItem::MergeFrom(const CMsgShopItem& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgShopItem)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  keywords_.MergeFrom(from.keywords_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      unit_id_ = from.unit_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      gold_cost_ = from.gold_cost_;
    }
    if (cached_has_bits & 0x00000004u) {
      will_combine_two_stars_ = from.will_combine_two_stars_;
    }
    if (cached_has_bits & 0x00000008u) {
      wanted_legendary_ = from.wanted_legendary_;
    }
    if (cached_has_bits & 0x00000010u) {
      will_combine_three_stars_ = from.will_combine_three_stars_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgShopItem::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgShopItem)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgShopItem* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgShopItem>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgShopItem)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgShopItem)
    MergeFrom(*source);
  }
}

void CMsgShopItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgShopItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgSynergy::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgSynergy)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&keyword_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&bench_additional_unique_unit_count_) -
        reinterpret_cast<char*>(&keyword_)) + sizeof(bench_additional_unique_unit_count_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgSynergy::MergeFrom(const CMsgSynergy& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgSynergy)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      keyword_ = from.keyword_;
    }
    if (cached_has_bits & 0x00000002u) {
      unique_unit_count_ = from.unique_unit_count_;
    }
    if (cached_has_bits & 0x00000004u) {
      bench_additional_unique_unit_count_ = from.bench_additional_unique_unit_count_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgSynergy::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgSynergy)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgSynergy* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgSynergy>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgSynergy)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgSynergy)
    MergeFrom(*source);
  }
}

void CMsgSynergy::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgSynergy)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgTurboBucket::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgTurboBucket)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  keywords_.Clear();
  unit_ids_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgTurboBucket::MergeFrom(const CMsgTurboBucket& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgTurboBucket)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  keywords_.MergeFrom(from.keywords_);
  unit_ids_.MergeFrom(from.unit_ids_);
}

void CMsgTurboBucket::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgTurboBucket)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgTurboBucket* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgTurboBucket>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgTurboBucket)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgTurboBucket)
    MergeFrom(*source);
  }
}

void CMsgTurboBucket::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgTurboBucket)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgUnderlordPickerOffering::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnderlordPickerOffering)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&underlord_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&build_id_) -
        reinterpret_cast<char*>(&underlord_id_)) + sizeof(build_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgUnderlordPickerOffering::MergeFrom(const CMsgUnderlordPickerOffering& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnderlordPickerOffering)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      underlord_id_ = from.underlord_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      build_id_ = from.build_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgUnderlordPickerOffering::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnderlordPickerOffering)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnderlordPickerOffering* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnderlordPickerOffering>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnderlordPickerOffering)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnderlordPickerOffering)
    MergeFrom(*source);
  }
}

void CMsgUnderlordPickerOffering::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnderlordPickerOffering)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgUnit::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnit)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  keywords_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(position_ != NULL);
    position_->Clear();
  }
  if (cached_has_bits & 254u) {
    ::memset(&entindex_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&duel_bonus_damage_) -
        reinterpret_cast<char*>(&entindex_)) + sizeof(duel_bonus_damage_));
  }
  if (cached_has_bits & 65280u) {
    ::memset(&unit_cap_cost_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&float_kill_count_) -
        reinterpret_cast<char*>(&unit_cap_cost_)) + sizeof(float_kill_count_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgUnit::MergeFrom(const CMsgUnit& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnit)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  keywords_.MergeFrom(from.keywords_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_position()->::CMsgPosition::MergeFrom(from.position());
    }
    if (cached_has_bits & 0x00000002u) {
      entindex_ = from.entindex_;
    }
    if (cached_has_bits & 0x00000004u) {
      unit_id_ = from.unit_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      rank_ = from.rank_;
    }
    if (cached_has_bits & 0x00000010u) {
      gold_value_ = from.gold_value_;
    }
    if (cached_has_bits & 0x00000020u) {
      kill_count_ = from.kill_count_;
    }
    if (cached_has_bits & 0x00000040u) {
      kill_streak_ = from.kill_streak_;
    }
    if (cached_has_bits & 0x00000080u) {
      duel_bonus_damage_ = from.duel_bonus_damage_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 65280u) {
    if (cached_has_bits & 0x00000100u) {
      unit_cap_cost_ = from.unit_cap_cost_;
    }
    if (cached_has_bits & 0x00000200u) {
      is_summoned_ = from.is_summoned_;
    }
    if (cached_has_bits & 0x00000400u) {
      is_placeable_item_ = from.is_placeable_item_;
    }
    if (cached_has_bits & 0x00000800u) {
      bot_ignore_ = from.bot_ignore_;
    }
    if (cached_has_bits & 0x00001000u) {
      can_move_to_bench_ = from.can_move_to_bench_;
    }
    if (cached_has_bits & 0x00002000u) {
      can_be_sold_ = from.can_be_sold_;
    }
    if (cached_has_bits & 0x00004000u) {
      recommended_for_placement_ = from.recommended_for_placement_;
    }
    if (cached_has_bits & 0x00008000u) {
      float_kill_count_ = from.float_kill_count_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgUnit::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnit)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnit* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnit>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnit)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnit)
    MergeFrom(*source);
  }
}

void CMsgUnit::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnit)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgUnitAbilityCooldown::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnitAbilityCooldown)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&ability_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&cooldown_ratio_) -
        reinterpret_cast<char*>(&ability_id_)) + sizeof(cooldown_ratio_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgUnitAbilityCooldown::MergeFrom(const CMsgUnitAbilityCooldown& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnitAbilityCooldown)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      ability_id_ = from.ability_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      cooldown_ratio_ = from.cooldown_ratio_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgUnitAbilityCooldown::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnitAbilityCooldown)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnitAbilityCooldown* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnitAbilityCooldown>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnitAbilityCooldown)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnitAbilityCooldown)
    MergeFrom(*source);
  }
}

void CMsgUnitAbilityCooldown::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnitAbilityCooldown)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgUnitMeterDamageDealt::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnitMeterDamageDealt)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&total_damage_dealt_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&item_damage_dealt_) -
        reinterpret_cast<char*>(&total_damage_dealt_)) + sizeof(item_damage_dealt_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgUnitMeterDamageDealt::MergeFrom(const CMsgUnitMeterDamageDealt& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnitMeterDamageDealt)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      total_damage_dealt_ = from.total_damage_dealt_;
    }
    if (cached_has_bits & 0x00000002u) {
      spell_damage_dealt_ = from.spell_damage_dealt_;
    }
    if (cached_has_bits & 0x00000004u) {
      attack_damage_dealt_ = from.attack_damage_dealt_;
    }
    if (cached_has_bits & 0x00000008u) {
      item_damage_dealt_ = from.item_damage_dealt_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgUnitMeterDamageDealt::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnitMeterDamageDealt)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnitMeterDamageDealt* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnitMeterDamageDealt>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnitMeterDamageDealt)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnitMeterDamageDealt)
    MergeFrom(*source);
  }
}

void CMsgUnitMeterDamageDealt::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnitMeterDamageDealt)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgUnitMeterDamageTaken::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnitMeterDamageTaken)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&total_damage_taken_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&pure_damage_taken_) -
        reinterpret_cast<char*>(&total_damage_taken_)) + sizeof(pure_damage_taken_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgUnitMeterDamageTaken::MergeFrom(const CMsgUnitMeterDamageTaken& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnitMeterDamageTaken)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      total_damage_taken_ = from.total_damage_taken_;
    }
    if (cached_has_bits & 0x00000002u) {
      physical_damage_taken_ = from.physical_damage_taken_;
    }
    if (cached_has_bits & 0x00000004u) {
      magical_damage_taken_ = from.magical_damage_taken_;
    }
    if (cached_has_bits & 0x00000008u) {
      pure_damage_taken_ = from.pure_damage_taken_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgUnitMeterDamageTaken::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnitMeterDamageTaken)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnitMeterDamageTaken* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnitMeterDamageTaken>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnitMeterDamageTaken)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnitMeterDamageTaken)
    MergeFrom(*source);
  }
}

void CMsgUnitMeterDamageTaken::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnitMeterDamageTaken)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgUnitMeterDetail::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnitMeterDetail)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&value_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&id_) -
        reinterpret_cast<char*>(&value_)) + sizeof(id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgUnitMeterDetail::MergeFrom(const CMsgUnitMeterDetail& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnitMeterDetail)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      value_ = from.value_;
    }
    if (cached_has_bits & 0x00000002u) {
      id_ = from.id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgUnitMeterDetail::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnitMeterDetail)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnitMeterDetail* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnitMeterDetail>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnitMeterDetail)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnitMeterDetail)
    MergeFrom(*source);
  }
}

void CMsgUnitMeterDetail::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnitMeterDetail)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgUnitPosition::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnitPosition)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&x_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&z_) -
        reinterpret_cast<char*>(&x_)) + sizeof(z_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgUnitPosition::MergeFrom(const CMsgUnitPosition& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnitPosition)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      x_ = from.x_;
    }
    if (cached_has_bits & 0x00000002u) {
      y_ = from.y_;
    }
    if (cached_has_bits & 0x00000004u) {
      z_ = from.z_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgUnitPosition::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnitPosition)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnitPosition* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnitPosition>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnitPosition)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnitPosition)
    MergeFrom(*source);
  }
}

void CMsgUnitPosition::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnitPosition)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgUnitPositionAndFacing::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUnitPositionAndFacing)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&x_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&yaw_) -
        reinterpret_cast<char*>(&x_)) + sizeof(yaw_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgUnitPositionAndFacing::MergeFrom(const CMsgUnitPositionAndFacing& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgUnitPositionAndFacing)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      x_ = from.x_;
    }
    if (cached_has_bits & 0x00000002u) {
      y_ = from.y_;
    }
    if (cached_has_bits & 0x00000004u) {
      z_ = from.z_;
    }
    if (cached_has_bits & 0x00000008u) {
      yaw_ = from.yaw_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgUnitPositionAndFacing::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUnitPositionAndFacing)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUnitPositionAndFacing* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUnitPositionAndFacing>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUnitPositionAndFacing)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUnitPositionAndFacing)
    MergeFrom(*source);
  }
}

void CMsgUnitPositionAndFacing::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUnitPositionAndFacing)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void DungeonActionCard::Clear() {
// @@protoc_insertion_point(message_clear_start:DungeonActionCard)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  card_id_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void DungeonActionCard::MergeFrom(const DungeonActionCard& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:DungeonActionCard)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_card_id()) {
    set_card_id(from.card_id());
  }
}

void DungeonActionCard::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:DungeonActionCard)
  GOOGLE_DCHECK_NE(&from, this);
  const DungeonActionCard* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const DungeonActionCard>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:DungeonActionCard)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:DungeonActionCard)
    MergeFrom(*source);
  }
}

void DungeonActionCard::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:DungeonActionCard)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
