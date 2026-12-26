// src: RTTI (protoc 3.5.1 dac_gcmessages_client.proto MergeFrom/CopyFrom batch 4)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gcmessages_client.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CMsgClientToGCSetTeamName::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCSetTeamName)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!team_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*team_name_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 6u) {
    ::memset(&routing_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&other_account_id_) -
        reinterpret_cast<char*>(&routing_id_)) + sizeof(other_account_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCSetTeamName::MergeFrom(const CMsgClientToGCSetTeamName& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCSetTeamName)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_team_name();
      team_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.team_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      routing_id_ = from.routing_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      other_account_id_ = from.other_account_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCSetTeamName::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCSetTeamName)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCSetTeamName* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCSetTeamName>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCSetTeamName)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCSetTeamName)
    MergeFrom(*source);
  }
}

void CMsgClientToGCSetTeamName::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCSetTeamName)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCSetTeamNameResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCSetTeamNameResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCSetTeamNameResponse::MergeFrom(const CMsgClientToGCSetTeamNameResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCSetTeamNameResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCSetTeamNameResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCSetTeamNameResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCSetTeamNameResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCSetTeamNameResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCSetTeamNameResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCSetTeamNameResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCSetTeamNameResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCSetTeamNameResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCSpectateUser::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCSpectateUser)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&spectate_account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&region_mode_) -
        reinterpret_cast<char*>(&spectate_account_id_)) + sizeof(region_mode_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCSpectateUser::MergeFrom(const CMsgClientToGCSpectateUser& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCSpectateUser)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      spectate_account_id_ = from.spectate_account_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      region_mode_ = from.region_mode_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCSpectateUser::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCSpectateUser)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCSpectateUser* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCSpectateUser>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCSpectateUser)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCSpectateUser)
    MergeFrom(*source);
  }
}

void CMsgClientToGCSpectateUser::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCSpectateUser)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCSpectateUserResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCSpectateUserResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!sdr_key_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*sdr_key_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 30u) {
    ::memset(&server_steam_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&udp_connect_port_) -
        reinterpret_cast<char*>(&server_steam_id_)) + sizeof(udp_connect_port_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCSpectateUserResponse::MergeFrom(const CMsgClientToGCSpectateUserResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCSpectateUserResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_sdr_key();
      sdr_key_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.sdr_key_);
    }
    if (cached_has_bits & 0x00000002u) {
      server_steam_id_ = from.server_steam_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      result_ = from.result_;
    }
    if (cached_has_bits & 0x00000008u) {
      udp_connect_ip_ = from.udp_connect_ip_;
    }
    if (cached_has_bits & 0x00000010u) {
      udp_connect_port_ = from.udp_connect_port_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCSpectateUserResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCSpectateUserResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCSpectateUserResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCSpectateUserResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCSpectateUserResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCSpectateUserResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCSpectateUserResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCSpectateUserResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCStartMatchmaking::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCStartMatchmaking)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(match_info_ != NULL);
      match_info_->Clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(ping_times_ != NULL);
      ping_times_->Clear();
    }
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCStartMatchmaking::MergeFrom(const CMsgClientToGCStartMatchmaking& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCStartMatchmaking)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_match_info()->::CMsgStartFindingMatchInfo::MergeFrom(from.match_info());
    }
    if (cached_has_bits & 0x00000002u) {
      mutable_ping_times()->::CMsgRegionPingTimesClient::MergeFrom(from.ping_times());
    }
  }
}

void CMsgClientToGCStartMatchmaking::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCStartMatchmaking)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCStartMatchmaking* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCStartMatchmaking>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCStartMatchmaking)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCStartMatchmaking)
    MergeFrom(*source);
  }
}

void CMsgClientToGCStartMatchmaking::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCStartMatchmaking)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCStartMatchmakingResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCStartMatchmakingResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!debug_message_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*debug_message_.UnsafeRawStringPointer())->clear();
  }
  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCStartMatchmakingResponse::MergeFrom(const CMsgClientToGCStartMatchmakingResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCStartMatchmakingResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_debug_message();
      debug_message_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.debug_message_);
    }
    if (cached_has_bits & 0x00000002u) {
      result_ = from.result_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCStartMatchmakingResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCStartMatchmakingResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCStartMatchmakingResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCStartMatchmakingResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCStartMatchmakingResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCStartMatchmakingResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCStartMatchmakingResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCStartMatchmakingResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCStopMatchmaking::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCStopMatchmaking)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCStopMatchmaking::MergeFrom(const CMsgClientToGCStopMatchmaking& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCStopMatchmaking)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgClientToGCStopMatchmaking::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCStopMatchmaking)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCStopMatchmaking* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCStopMatchmaking>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCStopMatchmaking)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCStopMatchmaking)
    MergeFrom(*source);
  }
}

void CMsgClientToGCStopMatchmaking::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCStopMatchmaking)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCStopMatchmakingResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCStopMatchmakingResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  success_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCStopMatchmakingResponse::MergeFrom(const CMsgClientToGCStopMatchmakingResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCStopMatchmakingResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_success()) {
    set_success(from.success());
  }
}

void CMsgClientToGCStopMatchmakingResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCStopMatchmakingResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCStopMatchmakingResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCStopMatchmakingResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCStopMatchmakingResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCStopMatchmakingResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCStopMatchmakingResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCStopMatchmakingResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCUpdateAccountSync::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCUpdateAccountSync)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  ids_.Clear();
  values_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCUpdateAccountSync::MergeFrom(const CMsgClientToGCUpdateAccountSync& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCUpdateAccountSync)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  ids_.MergeFrom(from.ids_);
  values_.MergeFrom(from.values_);
}

void CMsgClientToGCUpdateAccountSync::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCUpdateAccountSync)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCUpdateAccountSync* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCUpdateAccountSync>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCUpdateAccountSync)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCUpdateAccountSync)
    MergeFrom(*source);
  }
}

void CMsgClientToGCUpdateAccountSync::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUpdateAccountSync)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCUpdateAccountSyncResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCUpdateAccountSyncResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCUpdateAccountSyncResponse::MergeFrom(const CMsgClientToGCUpdateAccountSyncResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCUpdateAccountSyncResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCUpdateAccountSyncResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCUpdateAccountSyncResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCUpdateAccountSyncResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCUpdateAccountSyncResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCUpdateAccountSyncResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCUpdateAccountSyncResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCUpdateAccountSyncResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUpdateAccountSyncResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientWelcomeDAC::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientWelcomeDAC)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  extra_messages_.Clear();
  console_commands_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!patch_notes_preview_password_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*patch_notes_preview_password_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 62u) {
    ::memset(&currency_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&latest_client_version_) -
        reinterpret_cast<char*>(&currency_)) + sizeof(latest_client_version_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientWelcomeDAC::MergeFrom(const CMsgClientWelcomeDAC& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientWelcomeDAC)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  extra_messages_.MergeFrom(from.extra_messages_);
  console_commands_.MergeFrom(from.console_commands_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 63u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_patch_notes_preview_password();
      patch_notes_preview_password_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.patch_notes_preview_password_);
    }
    if (cached_has_bits & 0x00000002u) {
      currency_ = from.currency_;
    }
    if (cached_has_bits & 0x00000004u) {
      compatibility_version_ = from.compatibility_version_;
    }
    if (cached_has_bits & 0x00000008u) {
      steam_announcement_gid_ = from.steam_announcement_gid_;
    }
    if (cached_has_bits & 0x00000010u) {
      latest_compat_version_ = from.latest_compat_version_;
    }
    if (cached_has_bits & 0x00000020u) {
      latest_client_version_ = from.latest_client_version_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientWelcomeDAC::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientWelcomeDAC)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientWelcomeDAC* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientWelcomeDAC>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientWelcomeDAC)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientWelcomeDAC)
    MergeFrom(*source);
  }
}

void CMsgClientWelcomeDAC::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientWelcomeDAC)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgDACClientHello::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgDACClientHello)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&side_loaded_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&region_mode_) -
        reinterpret_cast<char*>(&side_loaded_)) + sizeof(region_mode_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgDACClientHello::MergeFrom(const CMsgDACClientHello& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgDACClientHello)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      side_loaded_ = from.side_loaded_;
    }
    if (cached_has_bits & 0x00000002u) {
      region_mode_ = from.region_mode_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgDACClientHello::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgDACClientHello)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgDACClientHello* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgDACClientHello>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgDACClientHello)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgDACClientHello)
    MergeFrom(*source);
  }
}

void CMsgDACClientHello::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgDACClientHello)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgEventClaimRewards::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgEventClaimRewards)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  items_.Clear();
  achievements_.Clear();
  currencies_.Clear();
  challenges_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgEventClaimRewards::MergeFrom(const CMsgEventClaimRewards& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgEventClaimRewards)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  items_.MergeFrom(from.items_);
  achievements_.MergeFrom(from.achievements_);
  currencies_.MergeFrom(from.currencies_);
  challenges_.MergeFrom(from.challenges_);
}

void CMsgEventClaimRewards::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgEventClaimRewards)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgEventClaimRewards* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgEventClaimRewards>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgEventClaimRewards)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgEventClaimRewards)
    MergeFrom(*source);
  }
}

void CMsgEventClaimRewards::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgEventClaimRewards)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgEventClaimRewards_Achievement::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgEventClaimRewards.Achievement)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&achievement_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&progress_) -
        reinterpret_cast<char*>(&achievement_id_)) + sizeof(progress_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgEventClaimRewards_Achievement::MergeFrom(const CMsgEventClaimRewards_Achievement& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgEventClaimRewards.Achievement)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      achievement_id_ = from.achievement_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      progress_ = from.progress_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgEventClaimRewards_Achievement::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgEventClaimRewards.Achievement)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgEventClaimRewards_Achievement* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgEventClaimRewards_Achievement>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgEventClaimRewards.Achievement)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgEventClaimRewards.Achievement)
    MergeFrom(*source);
  }
}

void CMsgEventClaimRewards_Achievement::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgEventClaimRewards.Achievement)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgEventClaimRewards_Challenge::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgEventClaimRewards.Challenge)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&challenge_slot_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&rolled_) -
        reinterpret_cast<char*>(&challenge_slot_)) + sizeof(rolled_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgEventClaimRewards_Challenge::MergeFrom(const CMsgEventClaimRewards_Challenge& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgEventClaimRewards.Challenge)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      challenge_slot_ = from.challenge_slot_;
    }
    if (cached_has_bits & 0x00000002u) {
      progress_ = from.progress_;
    }
    if (cached_has_bits & 0x00000004u) {
      activated_ = from.activated_;
    }
    if (cached_has_bits & 0x00000008u) {
      rolled_ = from.rolled_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgEventClaimRewards_Challenge::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgEventClaimRewards.Challenge)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgEventClaimRewards_Challenge* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgEventClaimRewards_Challenge>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgEventClaimRewards.Challenge)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgEventClaimRewards.Challenge)
    MergeFrom(*source);
  }
}

void CMsgEventClaimRewards_Challenge::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgEventClaimRewards.Challenge)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgEventClaimRewards_Currency::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgEventClaimRewards.Currency)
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

inline void CMsgEventClaimRewards_Currency::MergeFrom(const CMsgEventClaimRewards_Currency& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgEventClaimRewards.Currency)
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

void CMsgEventClaimRewards_Currency::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgEventClaimRewards.Currency)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgEventClaimRewards_Currency* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgEventClaimRewards_Currency>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgEventClaimRewards.Currency)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgEventClaimRewards.Currency)
    MergeFrom(*source);
  }
}

void CMsgEventClaimRewards_Currency::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgEventClaimRewards.Currency)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgEventClaimRewards_Item::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgEventClaimRewards.Item)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&def_index_) -
        reinterpret_cast<char*>(&item_id_)) + sizeof(def_index_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgEventClaimRewards_Item::MergeFrom(const CMsgEventClaimRewards_Item& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgEventClaimRewards.Item)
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
      def_index_ = from.def_index_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgEventClaimRewards_Item::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgEventClaimRewards.Item)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgEventClaimRewards_Item* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgEventClaimRewards_Item>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgEventClaimRewards.Item)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgEventClaimRewards.Item)
    MergeFrom(*source);
  }
}

void CMsgEventClaimRewards_Item::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgEventClaimRewards.Item)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCItemEditorReleaseReservation::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCItemEditorReleaseReservation)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!username_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*username_.UnsafeRawStringPointer())->clear();
  }
  def_index_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCItemEditorReleaseReservation::MergeFrom(const CMsgGCItemEditorReleaseReservation& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCItemEditorReleaseReservation)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_username();
      username_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.username_);
    }
    if (cached_has_bits & 0x00000002u) {
      def_index_ = from.def_index_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCItemEditorReleaseReservation::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCItemEditorReleaseReservation)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCItemEditorReleaseReservation* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCItemEditorReleaseReservation>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCItemEditorReleaseReservation)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCItemEditorReleaseReservation)
    MergeFrom(*source);
  }
}

void CMsgGCItemEditorReleaseReservation::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCItemEditorReleaseReservation)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCItemEditorReleaseReservationResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCItemEditorReleaseReservationResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&def_index_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&released_) -
        reinterpret_cast<char*>(&def_index_)) + sizeof(released_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCItemEditorReleaseReservationResponse::MergeFrom(const CMsgGCItemEditorReleaseReservationResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCItemEditorReleaseReservationResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      def_index_ = from.def_index_;
    }
    if (cached_has_bits & 0x00000002u) {
      released_ = from.released_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCItemEditorReleaseReservationResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCItemEditorReleaseReservationResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCItemEditorReleaseReservationResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCItemEditorReleaseReservationResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCItemEditorReleaseReservationResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCItemEditorReleaseReservationResponse)
    MergeFrom(*source);
  }
}

void CMsgGCItemEditorReleaseReservationResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCItemEditorReleaseReservationResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCItemEditorReservation::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCItemEditorReservation)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*name_.UnsafeRawStringPointer())->clear();
  }
  def_index_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCItemEditorReservation::MergeFrom(const CMsgGCItemEditorReservation& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCItemEditorReservation)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_name();
      name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.name_);
    }
    if (cached_has_bits & 0x00000002u) {
      def_index_ = from.def_index_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCItemEditorReservation::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCItemEditorReservation)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCItemEditorReservation* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCItemEditorReservation>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCItemEditorReservation)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCItemEditorReservation)
    MergeFrom(*source);
  }
}

void CMsgGCItemEditorReservation::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCItemEditorReservation)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCItemEditorReservationsRequest::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCItemEditorReservationsRequest)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCItemEditorReservationsRequest::MergeFrom(const CMsgGCItemEditorReservationsRequest& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCItemEditorReservationsRequest)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgGCItemEditorReservationsRequest::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCItemEditorReservationsRequest)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCItemEditorReservationsRequest* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCItemEditorReservationsRequest>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCItemEditorReservationsRequest)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCItemEditorReservationsRequest)
    MergeFrom(*source);
  }
}

void CMsgGCItemEditorReservationsRequest::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCItemEditorReservationsRequest)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCItemEditorReservationsResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCItemEditorReservationsResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  reservations_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCItemEditorReservationsResponse::MergeFrom(const CMsgGCItemEditorReservationsResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCItemEditorReservationsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  reservations_.MergeFrom(from.reservations_);
}

void CMsgGCItemEditorReservationsResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCItemEditorReservationsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCItemEditorReservationsResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCItemEditorReservationsResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCItemEditorReservationsResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCItemEditorReservationsResponse)
    MergeFrom(*source);
  }
}

void CMsgGCItemEditorReservationsResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCItemEditorReservationsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCItemEditorReserveItemDef::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCItemEditorReserveItemDef)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!username_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*username_.UnsafeRawStringPointer())->clear();
  }
  def_index_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCItemEditorReserveItemDef::MergeFrom(const CMsgGCItemEditorReserveItemDef& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCItemEditorReserveItemDef)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_username();
      username_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.username_);
    }
    if (cached_has_bits & 0x00000002u) {
      def_index_ = from.def_index_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCItemEditorReserveItemDef::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCItemEditorReserveItemDef)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCItemEditorReserveItemDef* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCItemEditorReserveItemDef>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCItemEditorReserveItemDef)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCItemEditorReserveItemDef)
    MergeFrom(*source);
  }
}

void CMsgGCItemEditorReserveItemDef::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCItemEditorReserveItemDef)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCItemEditorReserveItemDefResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCItemEditorReserveItemDefResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!username_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*username_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 6u) {
    ::memset(&def_index_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&result_) -
        reinterpret_cast<char*>(&def_index_)) + sizeof(result_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCItemEditorReserveItemDefResponse::MergeFrom(const CMsgGCItemEditorReserveItemDefResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCItemEditorReserveItemDefResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_username();
      username_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.username_);
    }
    if (cached_has_bits & 0x00000002u) {
      def_index_ = from.def_index_;
    }
    if (cached_has_bits & 0x00000004u) {
      result_ = from.result_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCItemEditorReserveItemDefResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCItemEditorReserveItemDefResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCItemEditorReserveItemDefResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCItemEditorReserveItemDefResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCItemEditorReserveItemDefResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCItemEditorReserveItemDefResponse)
    MergeFrom(*source);
  }
}

void CMsgGCItemEditorReserveItemDefResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCItemEditorReserveItemDefResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToClientAcquireRegionModeInfo::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToClientAcquireRegionModeInfo)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!password_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*password_.UnsafeRawStringPointer())->clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToClientAcquireRegionModeInfo::MergeFrom(const CMsgGCToClientAcquireRegionModeInfo& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToClientAcquireRegionModeInfo)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_password()) {
    set_has_password();
    password_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.password_);
  }
}

void CMsgGCToClientAcquireRegionModeInfo::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToClientAcquireRegionModeInfo)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToClientAcquireRegionModeInfo* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToClientAcquireRegionModeInfo>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToClientAcquireRegionModeInfo)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToClientAcquireRegionModeInfo)
    MergeFrom(*source);
  }
}

void CMsgGCToClientAcquireRegionModeInfo::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToClientAcquireRegionModeInfo)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
