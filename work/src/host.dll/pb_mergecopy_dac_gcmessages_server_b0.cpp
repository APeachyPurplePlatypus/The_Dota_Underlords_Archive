// src: RTTI (protoc 3.5.1 dac_gcmessages_server.proto MergeFrom/CopyFrom batch 0)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gcmessages_server.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CMsgGCToServerAddSpectator::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToServerAddSpectator)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&lobby_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&account_to_spectate_) -
        reinterpret_cast<char*>(&lobby_id_)) + sizeof(account_to_spectate_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToServerAddSpectator::MergeFrom(const CMsgGCToServerAddSpectator& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToServerAddSpectator)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      lobby_id_ = from.lobby_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      account_to_spectate_ = from.account_to_spectate_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToServerAddSpectator::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToServerAddSpectator)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToServerAddSpectator* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToServerAddSpectator>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToServerAddSpectator)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToServerAddSpectator)
    MergeFrom(*source);
  }
}

void CMsgGCToServerAddSpectator::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToServerAddSpectator)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToServerAddSpectatorResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToServerAddSpectatorResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&result_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&account_to_spectate_) -
        reinterpret_cast<char*>(&result_)) + sizeof(account_to_spectate_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToServerAddSpectatorResponse::MergeFrom(const CMsgGCToServerAddSpectatorResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToServerAddSpectatorResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      result_ = from.result_;
    }
    if (cached_has_bits & 0x00000002u) {
      account_to_spectate_ = from.account_to_spectate_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToServerAddSpectatorResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToServerAddSpectatorResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToServerAddSpectatorResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToServerAddSpectatorResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToServerAddSpectatorResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToServerAddSpectatorResponse)
    MergeFrom(*source);
  }
}

void CMsgGCToServerAddSpectatorResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToServerAddSpectatorResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToServerAllocateForMatch::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToServerAllocateForMatch)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  match_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToServerAllocateForMatch::MergeFrom(const CMsgGCToServerAllocateForMatch& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToServerAllocateForMatch)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_match_id()) {
    set_match_id(from.match_id());
  }
}

void CMsgGCToServerAllocateForMatch::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToServerAllocateForMatch)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToServerAllocateForMatch* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToServerAllocateForMatch>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToServerAllocateForMatch)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToServerAllocateForMatch)
    MergeFrom(*source);
  }
}

void CMsgGCToServerAllocateForMatch::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToServerAllocateForMatch)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToServerAllocateForMatchResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToServerAllocateForMatchResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  success_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToServerAllocateForMatchResponse::MergeFrom(const CMsgGCToServerAllocateForMatchResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToServerAllocateForMatchResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_success()) {
    set_success(from.success());
  }
}

void CMsgGCToServerAllocateForMatchResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToServerAllocateForMatchResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToServerAllocateForMatchResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToServerAllocateForMatchResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToServerAllocateForMatchResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToServerAllocateForMatchResponse)
    MergeFrom(*source);
  }
}

void CMsgGCToServerAllocateForMatchResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToServerAllocateForMatchResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToServerCancelAllocateForMatch::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToServerCancelAllocateForMatch)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  match_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToServerCancelAllocateForMatch::MergeFrom(const CMsgGCToServerCancelAllocateForMatch& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToServerCancelAllocateForMatch)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_match_id()) {
    set_match_id(from.match_id());
  }
}

void CMsgGCToServerCancelAllocateForMatch::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToServerCancelAllocateForMatch)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToServerCancelAllocateForMatch* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToServerCancelAllocateForMatch>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToServerCancelAllocateForMatch)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToServerCancelAllocateForMatch)
    MergeFrom(*source);
  }
}

void CMsgGCToServerCancelAllocateForMatch::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToServerCancelAllocateForMatch)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToServerRequestPing::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToServerRequestPing)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToServerRequestPing::MergeFrom(const CMsgGCToServerRequestPing& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToServerRequestPing)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgGCToServerRequestPing::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToServerRequestPing)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToServerRequestPing* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToServerRequestPing>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToServerRequestPing)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToServerRequestPing)
    MergeFrom(*source);
  }
}

void CMsgGCToServerRequestPing::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToServerRequestPing)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToServerUpdateConsoleCommands::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToServerUpdateConsoleCommands)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  console_commands_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToServerUpdateConsoleCommands::MergeFrom(const CMsgGCToServerUpdateConsoleCommands& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToServerUpdateConsoleCommands)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  console_commands_.MergeFrom(from.console_commands_);
}

void CMsgGCToServerUpdateConsoleCommands::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToServerUpdateConsoleCommands)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToServerUpdateConsoleCommands* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToServerUpdateConsoleCommands>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToServerUpdateConsoleCommands)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToServerUpdateConsoleCommands)
    MergeFrom(*source);
  }
}

void CMsgGCToServerUpdateConsoleCommands::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToServerUpdateConsoleCommands)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgMatchDisconnection::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgMatchDisconnection)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&reconnect_delay_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(reconnect_delay_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgMatchDisconnection::MergeFrom(const CMsgMatchDisconnection& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgMatchDisconnection)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      disconnect_time_ = from.disconnect_time_;
    }
    if (cached_has_bits & 0x00000004u) {
      connection_state_ = from.connection_state_;
    }
    if (cached_has_bits & 0x00000008u) {
      reason_code_ = from.reason_code_;
    }
    if (cached_has_bits & 0x00000010u) {
      reconnect_delay_ = from.reconnect_delay_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgMatchDisconnection::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgMatchDisconnection)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgMatchDisconnection* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgMatchDisconnection>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgMatchDisconnection)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgMatchDisconnection)
    MergeFrom(*source);
  }
}

void CMsgMatchDisconnection::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgMatchDisconnection)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgMatchSignoutData_CombatStats::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgMatchSignoutData_CombatStats)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  combat_rounds_.Clear();
  final_places_.Clear();
  match_mmr_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgMatchSignoutData_CombatStats::MergeFrom(const CMsgMatchSignoutData_CombatStats& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgMatchSignoutData_CombatStats)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  combat_rounds_.MergeFrom(from.combat_rounds_);
  final_places_.MergeFrom(from.final_places_);
  if (from.has_match_mmr()) {
    set_match_mmr(from.match_mmr());
  }
}

void CMsgMatchSignoutData_CombatStats::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgMatchSignoutData_CombatStats)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgMatchSignoutData_CombatStats* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgMatchSignoutData_CombatStats>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgMatchSignoutData_CombatStats)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgMatchSignoutData_CombatStats)
    MergeFrom(*source);
  }
}

void CMsgMatchSignoutData_CombatStats::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgMatchSignoutData_CombatStats)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgMatchSignoutData_CombatStats_CombatRound::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgMatchSignoutData_CombatStats.CombatRound)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  player_elements_.Clear();
  opponent_elements_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 255u) {
    ::memset(&round_number_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&player_level_) -
        reinterpret_cast<char*>(&round_number_)) + sizeof(player_level_));
  }
  if (cached_has_bits & 7936u) {
    ::memset(&player_rerolls_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&player_bonus_gold_) -
        reinterpret_cast<char*>(&player_rerolls_)) + sizeof(player_bonus_gold_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgMatchSignoutData_CombatStats_CombatRound::MergeFrom(const CMsgMatchSignoutData_CombatStats_CombatRound& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgMatchSignoutData_CombatStats.CombatRound)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  player_elements_.MergeFrom(from.player_elements_);
  opponent_elements_.MergeFrom(from.opponent_elements_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      round_number_ = from.round_number_;
    }
    if (cached_has_bits & 0x00000002u) {
      player_damage_ = from.player_damage_;
    }
    if (cached_has_bits & 0x00000004u) {
      combat_duration_s_ = from.combat_duration_s_;
    }
    if (cached_has_bits & 0x00000008u) {
      player_won_ = from.player_won_;
    }
    if (cached_has_bits & 0x00000010u) {
      player_slot_ = from.player_slot_;
    }
    if (cached_has_bits & 0x00000020u) {
      opponent_slot_ = from.opponent_slot_;
    }
    if (cached_has_bits & 0x00000040u) {
      player_starting_life_ = from.player_starting_life_;
    }
    if (cached_has_bits & 0x00000080u) {
      player_level_ = from.player_level_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 7936u) {
    if (cached_has_bits & 0x00000100u) {
      player_rerolls_ = from.player_rerolls_;
    }
    if (cached_has_bits & 0x00000200u) {
      player_gold_ = from.player_gold_;
    }
    if (cached_has_bits & 0x00000400u) {
      player_interest_gold_ = from.player_interest_gold_;
    }
    if (cached_has_bits & 0x00000800u) {
      player_streak_gold_ = from.player_streak_gold_;
    }
    if (cached_has_bits & 0x00001000u) {
      player_bonus_gold_ = from.player_bonus_gold_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgMatchSignoutData_CombatStats_CombatRound::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgMatchSignoutData_CombatStats.CombatRound)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgMatchSignoutData_CombatStats_CombatRound* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgMatchSignoutData_CombatStats_CombatRound>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgMatchSignoutData_CombatStats.CombatRound)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgMatchSignoutData_CombatStats.CombatRound)
    MergeFrom(*source);
  }
}

void CMsgMatchSignoutData_CombatStats_CombatRound::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgMatchSignoutData_CombatStats.CombatRound)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgMatchSignoutData_CombatStats_FinalPlaces::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgMatchSignoutData_CombatStats.FinalPlaces)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&player_slot_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&underlord_id_) -
        reinterpret_cast<char*>(&player_slot_)) + sizeof(underlord_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgMatchSignoutData_CombatStats_FinalPlaces::MergeFrom(const CMsgMatchSignoutData_CombatStats_FinalPlaces& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgMatchSignoutData_CombatStats.FinalPlaces)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      player_slot_ = from.player_slot_;
    }
    if (cached_has_bits & 0x00000002u) {
      final_place_ = from.final_place_;
    }
    if (cached_has_bits & 0x00000004u) {
      elimination_time_s_ = from.elimination_time_s_;
    }
    if (cached_has_bits & 0x00000008u) {
      elimination_round_ = from.elimination_round_;
    }
    if (cached_has_bits & 0x00000010u) {
      underlord_id_ = from.underlord_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgMatchSignoutData_CombatStats_FinalPlaces::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgMatchSignoutData_CombatStats.FinalPlaces)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgMatchSignoutData_CombatStats_FinalPlaces* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgMatchSignoutData_CombatStats_FinalPlaces>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgMatchSignoutData_CombatStats.FinalPlaces)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgMatchSignoutData_CombatStats.FinalPlaces)
    MergeFrom(*source);
  }
}

void CMsgMatchSignoutData_CombatStats_FinalPlaces::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgMatchSignoutData_CombatStats.FinalPlaces)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgMatchSignoutData_Disconnections::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgMatchSignoutData_Disconnections)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  disconnections_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgMatchSignoutData_Disconnections::MergeFrom(const CMsgMatchSignoutData_Disconnections& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgMatchSignoutData_Disconnections)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  disconnections_.MergeFrom(from.disconnections_);
}

void CMsgMatchSignoutData_Disconnections::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgMatchSignoutData_Disconnections)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgMatchSignoutData_Disconnections* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgMatchSignoutData_Disconnections>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgMatchSignoutData_Disconnections)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgMatchSignoutData_Disconnections)
    MergeFrom(*source);
  }
}

void CMsgMatchSignoutData_Disconnections::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgMatchSignoutData_Disconnections)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgMatchSignoutData_PerformanceStats::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgMatchSignoutData_PerformanceStats)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 255u) {
    ::memset(&start_memory_bytes_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&sent_bytes_) -
        reinterpret_cast<char*>(&start_memory_bytes_)) + sizeof(sent_bytes_));
  }
  if (cached_has_bits & 3840u) {
    ::memset(&received_bytes_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&replay_size_bytes_) -
        reinterpret_cast<char*>(&received_bytes_)) + sizeof(replay_size_bytes_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgMatchSignoutData_PerformanceStats::MergeFrom(const CMsgMatchSignoutData_PerformanceStats& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgMatchSignoutData_PerformanceStats)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      start_memory_bytes_ = from.start_memory_bytes_;
    }
    if (cached_has_bits & 0x00000002u) {
      peak_memory_bytes_ = from.peak_memory_bytes_;
    }
    if (cached_has_bits & 0x00000004u) {
      end_memory_bytes_ = from.end_memory_bytes_;
    }
    if (cached_has_bits & 0x00000008u) {
      total_update_time_ms_ = from.total_update_time_ms_;
    }
    if (cached_has_bits & 0x00000010u) {
      total_match_time_ms_ = from.total_match_time_ms_;
    }
    if (cached_has_bits & 0x00000020u) {
      sent_messages_ = from.sent_messages_;
    }
    if (cached_has_bits & 0x00000040u) {
      received_messages_ = from.received_messages_;
    }
    if (cached_has_bits & 0x00000080u) {
      sent_bytes_ = from.sent_bytes_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 3840u) {
    if (cached_has_bits & 0x00000100u) {
      received_bytes_ = from.received_bytes_;
    }
    if (cached_has_bits & 0x00000200u) {
      max_update_time_micros_ = from.max_update_time_micros_;
    }
    if (cached_has_bits & 0x00000400u) {
      num_updates_ = from.num_updates_;
    }
    if (cached_has_bits & 0x00000800u) {
      replay_size_bytes_ = from.replay_size_bytes_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgMatchSignoutData_PerformanceStats::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgMatchSignoutData_PerformanceStats)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgMatchSignoutData_PerformanceStats* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgMatchSignoutData_PerformanceStats>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgMatchSignoutData_PerformanceStats)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgMatchSignoutData_PerformanceStats)
    MergeFrom(*source);
  }
}

void CMsgMatchSignoutData_PerformanceStats::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgMatchSignoutData_PerformanceStats)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgPlayerSignoutData_ChatStats::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgPlayerSignoutData_ChatStats)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&yo_count_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&combat_line_count_) -
        reinterpret_cast<char*>(&yo_count_)) + sizeof(combat_line_count_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgPlayerSignoutData_ChatStats::MergeFrom(const CMsgPlayerSignoutData_ChatStats& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgPlayerSignoutData_ChatStats)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      yo_count_ = from.yo_count_;
    }
    if (cached_has_bits & 0x00000002u) {
      chat_line_count_ = from.chat_line_count_;
    }
    if (cached_has_bits & 0x00000004u) {
      combat_line_count_ = from.combat_line_count_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgPlayerSignoutData_ChatStats::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgPlayerSignoutData_ChatStats)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgPlayerSignoutData_ChatStats* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgPlayerSignoutData_ChatStats>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgPlayerSignoutData_ChatStats)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgPlayerSignoutData_ChatStats)
    MergeFrom(*source);
  }
}

void CMsgPlayerSignoutData_ChatStats::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgPlayerSignoutData_ChatStats)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgPlayerSignoutData_EventGrantProgress::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgPlayerSignoutData_EventGrantProgress)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  currencies_.Clear();
  challenges_.Clear();
  event_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgPlayerSignoutData_EventGrantProgress::MergeFrom(const CMsgPlayerSignoutData_EventGrantProgress& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgPlayerSignoutData_EventGrantProgress)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  currencies_.MergeFrom(from.currencies_);
  challenges_.MergeFrom(from.challenges_);
  if (from.has_event_id()) {
    set_event_id(from.event_id());
  }
}

void CMsgPlayerSignoutData_EventGrantProgress::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgPlayerSignoutData_EventGrantProgress)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgPlayerSignoutData_EventGrantProgress* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgPlayerSignoutData_EventGrantProgress>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgPlayerSignoutData_EventGrantProgress)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgPlayerSignoutData_EventGrantProgress)
    MergeFrom(*source);
  }
}

void CMsgPlayerSignoutData_EventGrantProgress::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgPlayerSignoutData_EventGrantProgress)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgPlayerSignoutData_EventGrantProgress_Challenge::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgPlayerSignoutData_EventGrantProgress.Challenge)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&slot_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&progress_) -
        reinterpret_cast<char*>(&slot_id_)) + sizeof(progress_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgPlayerSignoutData_EventGrantProgress_Challenge::MergeFrom(const CMsgPlayerSignoutData_EventGrantProgress_Challenge& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgPlayerSignoutData_EventGrantProgress.Challenge)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      slot_id_ = from.slot_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      sequence_id_ = from.sequence_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      progress_ = from.progress_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgPlayerSignoutData_EventGrantProgress_Challenge::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgPlayerSignoutData_EventGrantProgress.Challenge)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgPlayerSignoutData_EventGrantProgress_Challenge* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgPlayerSignoutData_EventGrantProgress_Challenge>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgPlayerSignoutData_EventGrantProgress.Challenge)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgPlayerSignoutData_EventGrantProgress.Challenge)
    MergeFrom(*source);
  }
}

void CMsgPlayerSignoutData_EventGrantProgress_Challenge::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgPlayerSignoutData_EventGrantProgress.Challenge)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgPlayerSignoutData_EventGrantProgress_Currency::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgPlayerSignoutData_EventGrantProgress.Currency)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&currency_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&grant_) -
        reinterpret_cast<char*>(&currency_id_)) + sizeof(grant_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgPlayerSignoutData_EventGrantProgress_Currency::MergeFrom(const CMsgPlayerSignoutData_EventGrantProgress_Currency& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgPlayerSignoutData_EventGrantProgress.Currency)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      currency_id_ = from.currency_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      grant_ = from.grant_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgPlayerSignoutData_EventGrantProgress_Currency::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgPlayerSignoutData_EventGrantProgress.Currency)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgPlayerSignoutData_EventGrantProgress_Currency* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgPlayerSignoutData_EventGrantProgress_Currency>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgPlayerSignoutData_EventGrantProgress.Currency)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgPlayerSignoutData_EventGrantProgress.Currency)
    MergeFrom(*source);
  }
}

void CMsgPlayerSignoutData_EventGrantProgress_Currency::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgPlayerSignoutData_EventGrantProgress.Currency)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgPlayerSignoutData_MMRUpdate::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgPlayerSignoutData_MMRUpdate)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  opponents_.Clear();
  final_place_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgPlayerSignoutData_MMRUpdate::MergeFrom(const CMsgPlayerSignoutData_MMRUpdate& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgPlayerSignoutData_MMRUpdate)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  opponents_.MergeFrom(from.opponents_);
  if (from.has_final_place()) {
    set_final_place(from.final_place());
  }
}

void CMsgPlayerSignoutData_MMRUpdate::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgPlayerSignoutData_MMRUpdate)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgPlayerSignoutData_MMRUpdate* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgPlayerSignoutData_MMRUpdate>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgPlayerSignoutData_MMRUpdate)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgPlayerSignoutData_MMRUpdate)
    MergeFrom(*source);
  }
}

void CMsgPlayerSignoutData_MMRUpdate::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgPlayerSignoutData_MMRUpdate)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgPlayerSignoutData_MMRUpdate_Opponent::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgPlayerSignoutData_MMRUpdate.Opponent)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&place_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&mmr_level_score_) -
        reinterpret_cast<char*>(&place_)) + sizeof(mmr_level_score_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgPlayerSignoutData_MMRUpdate_Opponent::MergeFrom(const CMsgPlayerSignoutData_MMRUpdate_Opponent& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgPlayerSignoutData_MMRUpdate.Opponent)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      place_ = from.place_;
    }
    if (cached_has_bits & 0x00000002u) {
      mmr_ = from.mmr_;
    }
    if (cached_has_bits & 0x00000004u) {
      uncertainty_ = from.uncertainty_;
    }
    if (cached_has_bits & 0x00000008u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000010u) {
      mmr_level_score_ = from.mmr_level_score_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgPlayerSignoutData_MMRUpdate_Opponent::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgPlayerSignoutData_MMRUpdate.Opponent)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgPlayerSignoutData_MMRUpdate_Opponent* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgPlayerSignoutData_MMRUpdate_Opponent>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgPlayerSignoutData_MMRUpdate.Opponent)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgPlayerSignoutData_MMRUpdate.Opponent)
    MergeFrom(*source);
  }
}

void CMsgPlayerSignoutData_MMRUpdate_Opponent::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgPlayerSignoutData_MMRUpdate.Opponent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgPlayerSignoutData_MatchStats::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgPlayerSignoutData_MatchStats)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  match_stats_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgPlayerSignoutData_MatchStats::MergeFrom(const CMsgPlayerSignoutData_MatchStats& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgPlayerSignoutData_MatchStats)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  match_stats_.MergeFrom(from.match_stats_);
}

void CMsgPlayerSignoutData_MatchStats::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgPlayerSignoutData_MatchStats)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgPlayerSignoutData_MatchStats* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgPlayerSignoutData_MatchStats>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgPlayerSignoutData_MatchStats)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgPlayerSignoutData_MatchStats)
    MergeFrom(*source);
  }
}

void CMsgPlayerSignoutData_MatchStats::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgPlayerSignoutData_MatchStats)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgPlayerSignoutData_MatchStats_MatchStat::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgPlayerSignoutData_MatchStats.MatchStat)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&stat_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&value_) -
        reinterpret_cast<char*>(&stat_id_)) + sizeof(value_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgPlayerSignoutData_MatchStats_MatchStat::MergeFrom(const CMsgPlayerSignoutData_MatchStats_MatchStat& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgPlayerSignoutData_MatchStats.MatchStat)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      stat_id_ = from.stat_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      value_ = from.value_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgPlayerSignoutData_MatchStats_MatchStat::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgPlayerSignoutData_MatchStats.MatchStat)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgPlayerSignoutData_MatchStats_MatchStat* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgPlayerSignoutData_MatchStats_MatchStat>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgPlayerSignoutData_MatchStats.MatchStat)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgPlayerSignoutData_MatchStats.MatchStat)
    MergeFrom(*source);
  }
}

void CMsgPlayerSignoutData_MatchStats_MatchStat::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgPlayerSignoutData_MatchStats.MatchStat)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgPlayerSignoutData_TeamUpdate::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgPlayerSignoutData_TeamUpdate)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&other_team_member_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&final_place_) -
        reinterpret_cast<char*>(&other_team_member_)) + sizeof(final_place_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgPlayerSignoutData_TeamUpdate::MergeFrom(const CMsgPlayerSignoutData_TeamUpdate& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgPlayerSignoutData_TeamUpdate)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      other_team_member_ = from.other_team_member_;
    }
    if (cached_has_bits & 0x00000002u) {
      final_place_ = from.final_place_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgPlayerSignoutData_TeamUpdate::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgPlayerSignoutData_TeamUpdate)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgPlayerSignoutData_TeamUpdate* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgPlayerSignoutData_TeamUpdate>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgPlayerSignoutData_TeamUpdate)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgPlayerSignoutData_TeamUpdate)
    MergeFrom(*source);
  }
}

void CMsgPlayerSignoutData_TeamUpdate::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgPlayerSignoutData_TeamUpdate)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerCrashSentinelFile::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerCrashSentinelFile)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(game_info_ != NULL);
    game_info_->Clear();
  }
  if (cached_has_bits & 254u) {
    ::memset(&server_steam_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&saved_time_) -
        reinterpret_cast<char*>(&server_steam_id_)) + sizeof(saved_time_));
  }
  if (cached_has_bits & 1792u) {
    ::memset(&server_version_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&instance_id_) -
        reinterpret_cast<char*>(&server_version_)) + sizeof(instance_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerCrashSentinelFile::MergeFrom(const CMsgServerCrashSentinelFile& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerCrashSentinelFile)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_game_info()->::CMsgServerCrashSentinelFile_GameInfo::MergeFrom(from.game_info());
    }
    if (cached_has_bits & 0x00000002u) {
      server_steam_id_ = from.server_steam_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      version_ = from.version_;
    }
    if (cached_has_bits & 0x00000008u) {
      server_public_ip_addr_ = from.server_public_ip_addr_;
    }
    if (cached_has_bits & 0x00000010u) {
      server_port_ = from.server_port_;
    }
    if (cached_has_bits & 0x00000020u) {
      server_cluster_ = from.server_cluster_;
    }
    if (cached_has_bits & 0x00000040u) {
      pid_ = from.pid_;
    }
    if (cached_has_bits & 0x00000080u) {
      saved_time_ = from.saved_time_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 1792u) {
    if (cached_has_bits & 0x00000100u) {
      server_version_ = from.server_version_;
    }
    if (cached_has_bits & 0x00000200u) {
      server_private_ip_addr_ = from.server_private_ip_addr_;
    }
    if (cached_has_bits & 0x00000400u) {
      instance_id_ = from.instance_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServerCrashSentinelFile::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerCrashSentinelFile)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerCrashSentinelFile* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerCrashSentinelFile>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerCrashSentinelFile)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerCrashSentinelFile)
    MergeFrom(*source);
  }
}

void CMsgServerCrashSentinelFile::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerCrashSentinelFile)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToGCAbandonMatch::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToGCAbandonMatch)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  players_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 255u) {
    ::memset(&server_steam_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&server_version_) -
        reinterpret_cast<char*>(&server_steam_id_)) + sizeof(server_version_));
  }
  if (cached_has_bits & 3840u) {
    ::memset(&pid_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&private_ip_address_) -
        reinterpret_cast<char*>(&pid_)) + sizeof(private_ip_address_));
    reason_code_ = 1;
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToGCAbandonMatch::MergeFrom(const CMsgServerToGCAbandonMatch& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToGCAbandonMatch)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  players_.MergeFrom(from.players_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      server_steam_id_ = from.server_steam_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      lobby_id_ = from.lobby_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      additional_data_ = from.additional_data_;
    }
    if (cached_has_bits & 0x00000008u) {
      match_id_ = from.match_id_;
    }
    if (cached_has_bits & 0x00000010u) {
      cluster_id_ = from.cluster_id_;
    }
    if (cached_has_bits & 0x00000020u) {
      public_ip_address_ = from.public_ip_address_;
    }
    if (cached_has_bits & 0x00000040u) {
      port_ = from.port_;
    }
    if (cached_has_bits & 0x00000080u) {
      server_version_ = from.server_version_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 3840u) {
    if (cached_has_bits & 0x00000100u) {
      pid_ = from.pid_;
    }
    if (cached_has_bits & 0x00000200u) {
      instance_id_ = from.instance_id_;
    }
    if (cached_has_bits & 0x00000400u) {
      private_ip_address_ = from.private_ip_address_;
    }
    if (cached_has_bits & 0x00000800u) {
      reason_code_ = from.reason_code_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServerToGCAbandonMatch::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToGCAbandonMatch)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToGCAbandonMatch* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToGCAbandonMatch>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToGCAbandonMatch)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToGCAbandonMatch)
    MergeFrom(*source);
  }
}

void CMsgServerToGCAbandonMatch::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToGCAbandonMatch)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToGCAbandonMatchResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToGCAbandonMatchResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToGCAbandonMatchResponse::MergeFrom(const CMsgServerToGCAbandonMatchResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToGCAbandonMatchResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgServerToGCAbandonMatchResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToGCAbandonMatchResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToGCAbandonMatchResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToGCAbandonMatchResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToGCAbandonMatchResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToGCAbandonMatchResponse)
    MergeFrom(*source);
  }
}

void CMsgServerToGCAbandonMatchResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToGCAbandonMatchResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
