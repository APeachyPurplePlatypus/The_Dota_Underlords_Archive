// src: RTTI (protoc 3.5.1 dac_gcmessages_server.proto MergeFrom/CopyFrom batch 1)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gcmessages_server.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CMsgServerCrashSentinelFile_GameInfo::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerCrashSentinelFile.GameInfo)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  client_account_ids_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&match_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&server_state_) -
        reinterpret_cast<char*>(&match_id_)) + sizeof(server_state_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerCrashSentinelFile_GameInfo::MergeFrom(const CMsgServerCrashSentinelFile_GameInfo& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerCrashSentinelFile.GameInfo)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  client_account_ids_.MergeFrom(from.client_account_ids_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      match_id_ = from.match_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      lobby_id_ = from.lobby_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      server_state_ = from.server_state_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServerCrashSentinelFile_GameInfo::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerCrashSentinelFile.GameInfo)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerCrashSentinelFile_GameInfo* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerCrashSentinelFile_GameInfo>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerCrashSentinelFile.GameInfo)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerCrashSentinelFile.GameInfo)
    MergeFrom(*source);
  }
}

void CMsgServerCrashSentinelFile_GameInfo::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerCrashSentinelFile.GameInfo)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToGCAbandonMatch_Player::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToGCAbandonMatch.Player)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&additional_data_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&account_id_) -
        reinterpret_cast<char*>(&additional_data_)) + sizeof(account_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToGCAbandonMatch_Player::MergeFrom(const CMsgServerToGCAbandonMatch_Player& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToGCAbandonMatch.Player)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      additional_data_ = from.additional_data_;
    }
    if (cached_has_bits & 0x00000002u) {
      account_id_ = from.account_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServerToGCAbandonMatch_Player::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToGCAbandonMatch.Player)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToGCAbandonMatch_Player* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToGCAbandonMatch_Player>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToGCAbandonMatch.Player)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToGCAbandonMatch.Player)
    MergeFrom(*source);
  }
}

void CMsgServerToGCAbandonMatch_Player::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToGCAbandonMatch.Player)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToGCEnterMatchmaking::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToGCEnterMatchmaking)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!search_key_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*search_key_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!sdr_address_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*sdr_address_.UnsafeRawStringPointer())->clear();
    }
  }
  if (cached_has_bits & 252u) {
    ::memset(&server_version_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&server_port_) -
        reinterpret_cast<char*>(&server_version_)) + sizeof(server_port_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToGCEnterMatchmaking::MergeFrom(const CMsgServerToGCEnterMatchmaking& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToGCEnterMatchmaking)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_search_key();
      search_key_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.search_key_);
    }
    if (cached_has_bits & 0x00000002u) {
      set_has_sdr_address();
      sdr_address_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.sdr_address_);
    }
    if (cached_has_bits & 0x00000004u) {
      server_version_ = from.server_version_;
    }
    if (cached_has_bits & 0x00000008u) {
      region_id_ = from.region_id_;
    }
    if (cached_has_bits & 0x00000010u) {
      cluster_id_ = from.cluster_id_;
    }
    if (cached_has_bits & 0x00000020u) {
      server_public_ip_ = from.server_public_ip_;
    }
    if (cached_has_bits & 0x00000040u) {
      server_private_ip_ = from.server_private_ip_;
    }
    if (cached_has_bits & 0x00000080u) {
      server_port_ = from.server_port_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServerToGCEnterMatchmaking::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToGCEnterMatchmaking)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToGCEnterMatchmaking* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToGCEnterMatchmaking>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToGCEnterMatchmaking)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToGCEnterMatchmaking)
    MergeFrom(*source);
  }
}

void CMsgServerToGCEnterMatchmaking::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToGCEnterMatchmaking)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToGCIdlePing::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToGCIdlePing)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  server_version_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToGCIdlePing::MergeFrom(const CMsgServerToGCIdlePing& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToGCIdlePing)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_server_version()) {
    set_server_version(from.server_version());
  }
}

void CMsgServerToGCIdlePing::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToGCIdlePing)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToGCIdlePing* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToGCIdlePing>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToGCIdlePing)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToGCIdlePing)
    MergeFrom(*source);
  }
}

void CMsgServerToGCIdlePing::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToGCIdlePing)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToGCMatchSignout::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToGCMatchSignout)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  player_signouts_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(match_signout_ != NULL);
    match_signout_->Clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&lobby_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&signout_start_time_) -
        reinterpret_cast<char*>(&lobby_id_)) + sizeof(signout_start_time_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToGCMatchSignout::MergeFrom(const CMsgServerToGCMatchSignout& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToGCMatchSignout)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  player_signouts_.MergeFrom(from.player_signouts_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_match_signout()->::CMsgServerToGCMatchSignout_MatchSignout::MergeFrom(from.match_signout());
    }
    if (cached_has_bits & 0x00000002u) {
      lobby_id_ = from.lobby_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      should_signout_match_ = from.should_signout_match_;
    }
    if (cached_has_bits & 0x00000008u) {
      signout_start_time_ = from.signout_start_time_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServerToGCMatchSignout::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToGCMatchSignout)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToGCMatchSignout* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToGCMatchSignout>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToGCMatchSignout)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToGCMatchSignout)
    MergeFrom(*source);
  }
}

void CMsgServerToGCMatchSignout::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToGCMatchSignout)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToGCMatchSignoutPermission::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToGCMatchSignoutPermission)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&lobby_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&game_mode_) -
        reinterpret_cast<char*>(&lobby_id_)) + sizeof(game_mode_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToGCMatchSignoutPermission::MergeFrom(const CMsgServerToGCMatchSignoutPermission& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToGCMatchSignoutPermission)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      lobby_id_ = from.lobby_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      match_mode_ = from.match_mode_;
    }
    if (cached_has_bits & 0x00000004u) {
      failed_signouts_ = from.failed_signouts_;
    }
    if (cached_has_bits & 0x00000008u) {
      permission_request_ = from.permission_request_;
    }
    if (cached_has_bits & 0x00000010u) {
      game_mode_ = from.game_mode_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServerToGCMatchSignoutPermission::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToGCMatchSignoutPermission)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToGCMatchSignoutPermission* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToGCMatchSignoutPermission>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToGCMatchSignoutPermission)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToGCMatchSignoutPermission)
    MergeFrom(*source);
  }
}

void CMsgServerToGCMatchSignoutPermission::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToGCMatchSignoutPermission)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToGCMatchSignoutPermissionResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToGCMatchSignoutPermissionResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  requested_data_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&can_sign_out_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&retry_time_s_) -
        reinterpret_cast<char*>(&can_sign_out_)) + sizeof(retry_time_s_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToGCMatchSignoutPermissionResponse::MergeFrom(const CMsgServerToGCMatchSignoutPermissionResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToGCMatchSignoutPermissionResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  requested_data_.MergeFrom(from.requested_data_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      can_sign_out_ = from.can_sign_out_;
    }
    if (cached_has_bits & 0x00000002u) {
      retry_time_s_ = from.retry_time_s_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServerToGCMatchSignoutPermissionResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToGCMatchSignoutPermissionResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToGCMatchSignoutPermissionResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToGCMatchSignoutPermissionResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToGCMatchSignoutPermissionResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToGCMatchSignoutPermissionResponse)
    MergeFrom(*source);
  }
}

void CMsgServerToGCMatchSignoutPermissionResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToGCMatchSignoutPermissionResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToGCMatchSignoutResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToGCMatchSignoutResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 1;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToGCMatchSignoutResponse::MergeFrom(const CMsgServerToGCMatchSignoutResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToGCMatchSignoutResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgServerToGCMatchSignoutResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToGCMatchSignoutResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToGCMatchSignoutResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToGCMatchSignoutResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToGCMatchSignoutResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToGCMatchSignoutResponse)
    MergeFrom(*source);
  }
}

void CMsgServerToGCMatchSignoutResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToGCMatchSignoutResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToGCMatchSignout_PlayerSignout::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToGCMatchSignout.PlayerSignout)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  additional_data_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 127u) {
    ::memset(&player_slot_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&underlord_id_) -
        reinterpret_cast<char*>(&player_slot_)) + sizeof(underlord_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToGCMatchSignout_PlayerSignout::MergeFrom(const CMsgServerToGCMatchSignout_PlayerSignout& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToGCMatchSignout.PlayerSignout)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  additional_data_.MergeFrom(from.additional_data_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 127u) {
    if (cached_has_bits & 0x00000001u) {
      player_slot_ = from.player_slot_;
    }
    if (cached_has_bits & 0x00000002u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      player_state_ = from.player_state_;
    }
    if (cached_has_bits & 0x00000008u) {
      final_placement_ = from.final_placement_;
    }
    if (cached_has_bits & 0x00000010u) {
      survival_time_s_ = from.survival_time_s_;
    }
    if (cached_has_bits & 0x00000020u) {
      survival_round_ = from.survival_round_;
    }
    if (cached_has_bits & 0x00000040u) {
      underlord_id_ = from.underlord_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServerToGCMatchSignout_PlayerSignout::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToGCMatchSignout.PlayerSignout)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToGCMatchSignout_PlayerSignout* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToGCMatchSignout_PlayerSignout>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToGCMatchSignout.PlayerSignout)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToGCMatchSignout.PlayerSignout)
    MergeFrom(*source);
  }
}

void CMsgServerToGCMatchSignout_PlayerSignout::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToGCMatchSignout.PlayerSignout)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToGCTestConnection::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToGCTestConnection)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!test_payload_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*test_payload_.UnsafeRawStringPointer())->clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToGCTestConnection::MergeFrom(const CMsgServerToGCTestConnection& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToGCTestConnection)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_test_payload()) {
    set_has_test_payload();
    test_payload_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.test_payload_);
  }
}

void CMsgServerToGCTestConnection::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToGCTestConnection)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToGCTestConnection* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToGCTestConnection>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToGCTestConnection)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToGCTestConnection)
    MergeFrom(*source);
  }
}

void CMsgServerToGCTestConnection::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToGCTestConnection)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToGCTestConnectionResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToGCTestConnectionResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&lobby_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&state_) -
        reinterpret_cast<char*>(&lobby_id_)) + sizeof(state_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToGCTestConnectionResponse::MergeFrom(const CMsgServerToGCTestConnectionResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToGCTestConnectionResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      lobby_id_ = from.lobby_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      state_ = from.state_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServerToGCTestConnectionResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToGCTestConnectionResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToGCTestConnectionResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToGCTestConnectionResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToGCTestConnectionResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToGCTestConnectionResponse)
    MergeFrom(*source);
  }
}

void CMsgServerToGCTestConnectionResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToGCTestConnectionResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerToGCUpdateLobbyServerState::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerToGCUpdateLobbyServerState)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&lobby_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&server_state_) -
        reinterpret_cast<char*>(&lobby_id_)) + sizeof(server_state_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerToGCUpdateLobbyServerState::MergeFrom(const CMsgServerToGCUpdateLobbyServerState& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerToGCUpdateLobbyServerState)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      lobby_id_ = from.lobby_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      server_state_ = from.server_state_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServerToGCUpdateLobbyServerState::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerToGCUpdateLobbyServerState)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerToGCUpdateLobbyServerState* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerToGCUpdateLobbyServerState>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerToGCUpdateLobbyServerState)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerToGCUpdateLobbyServerState)
    MergeFrom(*source);
  }
}

void CMsgServerToGCUpdateLobbyServerState::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerToGCUpdateLobbyServerState)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerWelcomeDAC::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerWelcomeDAC)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  console_commands_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerWelcomeDAC::MergeFrom(const CMsgServerWelcomeDAC& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServerWelcomeDAC)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  console_commands_.MergeFrom(from.console_commands_);
}

void CMsgServerWelcomeDAC::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerWelcomeDAC)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerWelcomeDAC* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerWelcomeDAC>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerWelcomeDAC)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerWelcomeDAC)
    MergeFrom(*source);
  }
}

void CMsgServerWelcomeDAC::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerWelcomeDAC)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServertoGCPuzzleBestRequest::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServertoGCPuzzleBestRequest)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&puzzle_id_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(puzzle_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServertoGCPuzzleBestRequest::MergeFrom(const CMsgServertoGCPuzzleBestRequest& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServertoGCPuzzleBestRequest)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      puzzle_id_ = from.puzzle_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServertoGCPuzzleBestRequest::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServertoGCPuzzleBestRequest)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServertoGCPuzzleBestRequest* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServertoGCPuzzleBestRequest>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServertoGCPuzzleBestRequest)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServertoGCPuzzleBestRequest)
    MergeFrom(*source);
  }
}

void CMsgServertoGCPuzzleBestRequest::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServertoGCPuzzleBestRequest)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServertoGCPuzzleBestResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServertoGCPuzzleBestResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  leaderboards_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServertoGCPuzzleBestResponse::MergeFrom(const CMsgServertoGCPuzzleBestResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServertoGCPuzzleBestResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  leaderboards_.MergeFrom(from.leaderboards_);
}

void CMsgServertoGCPuzzleBestResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServertoGCPuzzleBestResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServertoGCPuzzleBestResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServertoGCPuzzleBestResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServertoGCPuzzleBestResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServertoGCPuzzleBestResponse)
    MergeFrom(*source);
  }
}

void CMsgServertoGCPuzzleBestResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServertoGCPuzzleBestResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServertoGCPuzzleBestResponse_Leaderboard::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServertoGCPuzzleBestResponse.Leaderboard)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!board_code_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*board_code_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 6u) {
    ::memset(&leaderboard_type_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&value_) -
        reinterpret_cast<char*>(&leaderboard_type_)) + sizeof(value_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServertoGCPuzzleBestResponse_Leaderboard::MergeFrom(const CMsgServertoGCPuzzleBestResponse_Leaderboard& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServertoGCPuzzleBestResponse.Leaderboard)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_board_code();
      board_code_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.board_code_);
    }
    if (cached_has_bits & 0x00000002u) {
      leaderboard_type_ = from.leaderboard_type_;
    }
    if (cached_has_bits & 0x00000004u) {
      value_ = from.value_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServertoGCPuzzleBestResponse_Leaderboard::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServertoGCPuzzleBestResponse.Leaderboard)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServertoGCPuzzleBestResponse_Leaderboard* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServertoGCPuzzleBestResponse_Leaderboard>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServertoGCPuzzleBestResponse.Leaderboard)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServertoGCPuzzleBestResponse.Leaderboard)
    MergeFrom(*source);
  }
}

void CMsgServertoGCPuzzleBestResponse_Leaderboard::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServertoGCPuzzleBestResponse.Leaderboard)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServertoGCPuzzleResults::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServertoGCPuzzleResults)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!board_code_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*board_code_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 126u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&units_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(units_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServertoGCPuzzleResults::MergeFrom(const CMsgServertoGCPuzzleResults& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServertoGCPuzzleResults)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 127u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_board_code();
      board_code_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.board_code_);
    }
    if (cached_has_bits & 0x00000002u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      puzzle_id_ = from.puzzle_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      gold_ = from.gold_;
    }
    if (cached_has_bits & 0x00000010u) {
      time_ = from.time_;
    }
    if (cached_has_bits & 0x00000020u) {
      health_pct_ = from.health_pct_;
    }
    if (cached_has_bits & 0x00000040u) {
      units_ = from.units_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgServertoGCPuzzleResults::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServertoGCPuzzleResults)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServertoGCPuzzleResults* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServertoGCPuzzleResults>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServertoGCPuzzleResults)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServertoGCPuzzleResults)
    MergeFrom(*source);
  }
}

void CMsgServertoGCPuzzleResults::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServertoGCPuzzleResults)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServertoGCPuzzleResultsResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServertoGCPuzzleResultsResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(histogram_list_ != NULL);
    histogram_list_->Clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServertoGCPuzzleResultsResponse::MergeFrom(const CMsgServertoGCPuzzleResultsResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgServertoGCPuzzleResultsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_histogram_list()) {
    mutable_histogram_list()->::CMsgPuzzleLeaderboardHistogramList::MergeFrom(from.histogram_list());
  }
}

void CMsgServertoGCPuzzleResultsResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServertoGCPuzzleResultsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServertoGCPuzzleResultsResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServertoGCPuzzleResultsResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServertoGCPuzzleResultsResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServertoGCPuzzleResultsResponse)
    MergeFrom(*source);
  }
}

void CMsgServertoGCPuzzleResultsResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServertoGCPuzzleResultsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CSODACServerDynamicLobby::Clear() {
// @@protoc_insertion_point(message_clear_start:CSODACServerDynamicLobby)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  left_account_ids_.Clear();
  lobby_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CSODACServerDynamicLobby::MergeFrom(const CSODACServerDynamicLobby& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CSODACServerDynamicLobby)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  left_account_ids_.MergeFrom(from.left_account_ids_);
  if (from.has_lobby_id()) {
    set_lobby_id(from.lobby_id());
  }
}

void CSODACServerDynamicLobby::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CSODACServerDynamicLobby)
  GOOGLE_DCHECK_NE(&from, this);
  const CSODACServerDynamicLobby* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CSODACServerDynamicLobby>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CSODACServerDynamicLobby)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CSODACServerDynamicLobby)
    MergeFrom(*source);
  }
}

void CSODACServerDynamicLobby::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CSODACServerDynamicLobby)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CSODACServerStaticLobby::Clear() {
// @@protoc_insertion_point(message_clear_start:CSODACServerStaticLobby)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  extra_messages_.Clear();
  members_.Clear();
  team_info_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!feature_controls_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*feature_controls_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(game_mode_settings_ != NULL);
      game_mode_settings_->Clear();
    }
  }
  if (cached_has_bits & 252u) {
    ::memset(&server_steam_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&bot_difficulty_) -
        reinterpret_cast<char*>(&server_steam_id_)) + sizeof(bot_difficulty_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CSODACServerStaticLobby::MergeFrom(const CSODACServerStaticLobby& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CSODACServerStaticLobby)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  extra_messages_.MergeFrom(from.extra_messages_);
  members_.MergeFrom(from.members_);
  team_info_.MergeFrom(from.team_info_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_feature_controls();
      feature_controls_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.feature_controls_);
    }
    if (cached_has_bits & 0x00000002u) {
      mutable_game_mode_settings()->::CMsgGameModeSettings::MergeFrom(from.game_mode_settings());
    }
    if (cached_has_bits & 0x00000004u) {
      server_steam_id_ = from.server_steam_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      lobby_id_ = from.lobby_id_;
    }
    if (cached_has_bits & 0x00000010u) {
      replay_salt_ = from.replay_salt_;
    }
    if (cached_has_bits & 0x00000020u) {
      active_event_id_ = from.active_event_id_;
    }
    if (cached_has_bits & 0x00000040u) {
      trusted_server_ = from.trusted_server_;
    }
    if (cached_has_bits & 0x00000080u) {
      bot_difficulty_ = from.bot_difficulty_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CSODACServerStaticLobby::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CSODACServerStaticLobby)
  GOOGLE_DCHECK_NE(&from, this);
  const CSODACServerStaticLobby* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CSODACServerStaticLobby>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CSODACServerStaticLobby)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CSODACServerStaticLobby)
    MergeFrom(*source);
  }
}

void CSODACServerStaticLobby::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CSODACServerStaticLobby)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CSODACServerStaticLobby_Member::Clear() {
// @@protoc_insertion_point(message_clear_start:CSODACServerStaticLobby.Member)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!persona_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*persona_name_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 254u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&chat_muted_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(chat_muted_));
  }
  active_challenge_slot_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CSODACServerStaticLobby_Member::MergeFrom(const CSODACServerStaticLobby_Member& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CSODACServerStaticLobby.Member)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_persona_name();
      persona_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.persona_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      team_ = from.team_;
    }
    if (cached_has_bits & 0x00000008u) {
      player_slot_ = from.player_slot_;
    }
    if (cached_has_bits & 0x00000010u) {
      ai_type_ = from.ai_type_;
    }
    if (cached_has_bits & 0x00000020u) {
      party_index_ = from.party_index_;
    }
    if (cached_has_bits & 0x00000040u) {
      platform_ = from.platform_;
    }
    if (cached_has_bits & 0x00000080u) {
      chat_muted_ = from.chat_muted_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 0x00000100u) {
    set_active_challenge_slot_id(from.active_challenge_slot_id());
  }
}

void CSODACServerStaticLobby_Member::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CSODACServerStaticLobby.Member)
  GOOGLE_DCHECK_NE(&from, this);
  const CSODACServerStaticLobby_Member* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CSODACServerStaticLobby_Member>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CSODACServerStaticLobby.Member)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CSODACServerStaticLobby.Member)
    MergeFrom(*source);
  }
}

void CSODACServerStaticLobby_Member::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CSODACServerStaticLobby.Member)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CServerLobbyData_GameModifiers::Clear() {
// @@protoc_insertion_point(message_clear_start:CServerLobbyData_GameModifiers)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(game_modifiers_ != NULL);
    game_modifiers_->Clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CServerLobbyData_GameModifiers::MergeFrom(const CServerLobbyData_GameModifiers& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CServerLobbyData_GameModifiers)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_game_modifiers()) {
    mutable_game_modifiers()->::CMsgGameModifiers::MergeFrom(from.game_modifiers());
  }
}

void CServerLobbyData_GameModifiers::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CServerLobbyData_GameModifiers)
  GOOGLE_DCHECK_NE(&from, this);
  const CServerLobbyData_GameModifiers* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CServerLobbyData_GameModifiers>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CServerLobbyData_GameModifiers)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CServerLobbyData_GameModifiers)
    MergeFrom(*source);
  }
}

void CServerLobbyData_GameModifiers::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CServerLobbyData_GameModifiers)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CServerLobbyData_PlayerMMR::Clear() {
// @@protoc_insertion_point(message_clear_start:CServerLobbyData_PlayerMMR)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  players_.Clear();
  teams_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&lords_elo_k_duos_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&duos_mmr_level_score_change_mult_) -
        reinterpret_cast<char*>(&lords_elo_k_duos_)) + sizeof(duos_mmr_level_score_change_mult_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CServerLobbyData_PlayerMMR::MergeFrom(const CServerLobbyData_PlayerMMR& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CServerLobbyData_PlayerMMR)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  players_.MergeFrom(from.players_);
  teams_.MergeFrom(from.teams_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      lords_elo_k_duos_ = from.lords_elo_k_duos_;
    }
    if (cached_has_bits & 0x00000002u) {
      lords_elo_k_ = from.lords_elo_k_;
    }
    if (cached_has_bits & 0x00000004u) {
      duos_mmr_level_score_change_mult_ = from.duos_mmr_level_score_change_mult_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CServerLobbyData_PlayerMMR::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CServerLobbyData_PlayerMMR)
  GOOGLE_DCHECK_NE(&from, this);
  const CServerLobbyData_PlayerMMR* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CServerLobbyData_PlayerMMR>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CServerLobbyData_PlayerMMR)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CServerLobbyData_PlayerMMR)
    MergeFrom(*source);
  }
}

void CServerLobbyData_PlayerMMR::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CServerLobbyData_PlayerMMR)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CServerLobbyData_PlayerMMR_Player::Clear() {
// @@protoc_insertion_point(message_clear_start:CServerLobbyData_PlayerMMR.Player)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 255u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&lords_elo_ignore_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(lords_elo_ignore_));
    level_score_change_mult_ = 1;
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CServerLobbyData_PlayerMMR_Player::MergeFrom(const CServerLobbyData_PlayerMMR_Player& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CServerLobbyData_PlayerMMR.Player)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      mmr_ = from.mmr_;
    }
    if (cached_has_bits & 0x00000004u) {
      uncertainty_ = from.uncertainty_;
    }
    if (cached_has_bits & 0x00000008u) {
      mmr_level_score_ = from.mmr_level_score_;
    }
    if (cached_has_bits & 0x00000010u) {
      party_index_ = from.party_index_;
    }
    if (cached_has_bits & 0x00000020u) {
      lords_elo_ante_ = from.lords_elo_ante_;
    }
    if (cached_has_bits & 0x00000040u) {
      lords_elo_ignore_ = from.lords_elo_ignore_;
    }
    if (cached_has_bits & 0x00000080u) {
      level_score_change_mult_ = from.level_score_change_mult_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CServerLobbyData_PlayerMMR_Player::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CServerLobbyData_PlayerMMR.Player)
  GOOGLE_DCHECK_NE(&from, this);
  const CServerLobbyData_PlayerMMR_Player* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CServerLobbyData_PlayerMMR_Player>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CServerLobbyData_PlayerMMR.Player)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CServerLobbyData_PlayerMMR.Player)
    MergeFrom(*source);
  }
}

void CServerLobbyData_PlayerMMR_Player::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CServerLobbyData_PlayerMMR.Player)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CServerLobbyData_PlayerMMR_Team::Clear() {
// @@protoc_insertion_point(message_clear_start:CServerLobbyData_PlayerMMR.Team)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&lords_elo_ante_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&lords_elo_ignore_) -
        reinterpret_cast<char*>(&lords_elo_ante_)) + sizeof(lords_elo_ignore_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CServerLobbyData_PlayerMMR_Team::MergeFrom(const CServerLobbyData_PlayerMMR_Team& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CServerLobbyData_PlayerMMR.Team)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      lords_elo_ante_ = from.lords_elo_ante_;
    }
    if (cached_has_bits & 0x00000002u) {
      lords_elo_ignore_ = from.lords_elo_ignore_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CServerLobbyData_PlayerMMR_Team::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CServerLobbyData_PlayerMMR.Team)
  GOOGLE_DCHECK_NE(&from, this);
  const CServerLobbyData_PlayerMMR_Team* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CServerLobbyData_PlayerMMR_Team>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CServerLobbyData_PlayerMMR.Team)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CServerLobbyData_PlayerMMR.Team)
    MergeFrom(*source);
  }
}

void CServerLobbyData_PlayerMMR_Team::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CServerLobbyData_PlayerMMR.Team)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
