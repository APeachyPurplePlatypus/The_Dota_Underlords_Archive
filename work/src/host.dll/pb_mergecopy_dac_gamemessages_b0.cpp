// src: RTTI (protoc 3.5.1 dac_gamemessages.proto MergeFrom/CopyFrom batch 0)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gamemessages.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CClientReconnectInfo::Clear() {
// @@protoc_insertion_point(message_clear_start:CClientReconnectInfo)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 63u) {
    ::memset(&server_steam_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&compatibility_version_) -
        reinterpret_cast<char*>(&server_steam_id_)) + sizeof(compatibility_version_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CClientReconnectInfo::MergeFrom(const CClientReconnectInfo& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CClientReconnectInfo)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 63u) {
    if (cached_has_bits & 0x00000001u) {
      server_steam_id_ = from.server_steam_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      lobby_id_ = from.lobby_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      time_updated_ = from.time_updated_;
    }
    if (cached_has_bits & 0x00000008u) {
      udp_connect_ip_ = from.udp_connect_ip_;
    }
    if (cached_has_bits & 0x00000010u) {
      udp_connect_port_ = from.udp_connect_port_;
    }
    if (cached_has_bits & 0x00000020u) {
      compatibility_version_ = from.compatibility_version_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CClientReconnectInfo::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CClientReconnectInfo)
  GOOGLE_DCHECK_NE(&from, this);
  const CClientReconnectInfo* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CClientReconnectInfo>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CClientReconnectInfo)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CClientReconnectInfo)
    MergeFrom(*source);
  }
}

void CClientReconnectInfo::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CClientReconnectInfo)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CDACNetBuffer_Debug::Clear() {
// @@protoc_insertion_point(message_clear_start:CDACNetBuffer_Debug)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!contents_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*contents_.UnsafeRawStringPointer())->clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CDACNetBuffer_Debug::MergeFrom(const CDACNetBuffer_Debug& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CDACNetBuffer_Debug)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_contents()) {
    set_has_contents();
    contents_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.contents_);
  }
}

void CDACNetBuffer_Debug::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CDACNetBuffer_Debug)
  GOOGLE_DCHECK_NE(&from, this);
  const CDACNetBuffer_Debug* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CDACNetBuffer_Debug>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CDACNetBuffer_Debug)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CDACNetBuffer_Debug)
    MergeFrom(*source);
  }
}

void CDACNetBuffer_Debug::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CDACNetBuffer_Debug)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgBattle::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgBattle)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  combats_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(global_ != NULL);
    global_->Clear();
  }
  round_number_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgBattle::MergeFrom(const CMsgBattle& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgBattle)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  combats_.MergeFrom(from.combats_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_global()->::CMsgRoundCombatGlobal::MergeFrom(from.global());
    }
    if (cached_has_bits & 0x00000002u) {
      round_number_ = from.round_number_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgBattle::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgBattle)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgBattle* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgBattle>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgBattle)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgBattle)
    MergeFrom(*source);
  }
}

void CMsgBattle::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgBattle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgBoardBuddy::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgBoardBuddy)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&desired_pos_x_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&desired_pos_y_) -
        reinterpret_cast<char*>(&desired_pos_x_)) + sizeof(desired_pos_y_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgBoardBuddy::MergeFrom(const CMsgBoardBuddy& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgBoardBuddy)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      desired_pos_x_ = from.desired_pos_x_;
    }
    if (cached_has_bits & 0x00000002u) {
      desired_pos_y_ = from.desired_pos_y_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgBoardBuddy::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgBoardBuddy)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgBoardBuddy* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgBoardBuddy>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgBoardBuddy)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgBoardBuddy)
    MergeFrom(*source);
  }
}

void CMsgBoardBuddy::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgBoardBuddy)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientAccountSyncStorageFile::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientAccountSyncStorageFile)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  ids_.Clear();
  values_.Clear();
  version_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientAccountSyncStorageFile::MergeFrom(const CMsgClientAccountSyncStorageFile& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientAccountSyncStorageFile)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  ids_.MergeFrom(from.ids_);
  values_.MergeFrom(from.values_);
  if (from.has_version()) {
    set_version(from.version());
  }
}

void CMsgClientAccountSyncStorageFile::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientAccountSyncStorageFile)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientAccountSyncStorageFile* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientAccountSyncStorageFile>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientAccountSyncStorageFile)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientAccountSyncStorageFile)
    MergeFrom(*source);
  }
}

void CMsgClientAccountSyncStorageFile::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientAccountSyncStorageFile)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientConnectionComplete::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientConnectionComplete)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientConnectionComplete::MergeFrom(const CMsgClientConnectionComplete& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientConnectionComplete)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgClientConnectionComplete::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientConnectionComplete)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientConnectionComplete* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientConnectionComplete>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientConnectionComplete)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientConnectionComplete)
    MergeFrom(*source);
  }
}

void CMsgClientConnectionComplete::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientConnectionComplete)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientConnectionStarted::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientConnectionStarted)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(game_constants_ != NULL);
      game_constants_->Clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(game_manager_ != NULL);
      game_manager_->Clear();
    }
  }
  if (cached_has_bits & 252u) {
    ::memset(&in_developer_mode_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&game_mode_) -
        reinterpret_cast<char*>(&in_developer_mode_)) + sizeof(game_mode_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientConnectionStarted::MergeFrom(const CMsgClientConnectionStarted& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientConnectionStarted)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_game_constants()->::CMsgClientConnectionStarted_GameConstants::MergeFrom(from.game_constants());
    }
    if (cached_has_bits & 0x00000002u) {
      mutable_game_manager()->::CMsgClientConnectionStarted_GameManager::MergeFrom(from.game_manager());
    }
    if (cached_has_bits & 0x00000004u) {
      in_developer_mode_ = from.in_developer_mode_;
    }
    if (cached_has_bits & 0x00000008u) {
      in_offline_mode_ = from.in_offline_mode_;
    }
    if (cached_has_bits & 0x00000010u) {
      is_listen_server_game_ = from.is_listen_server_game_;
    }
    if (cached_has_bits & 0x00000020u) {
      is_single_human_game_ = from.is_single_human_game_;
    }
    if (cached_has_bits & 0x00000040u) {
      match_mode_ = from.match_mode_;
    }
    if (cached_has_bits & 0x00000080u) {
      game_mode_ = from.game_mode_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientConnectionStarted::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientConnectionStarted)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientConnectionStarted* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientConnectionStarted>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientConnectionStarted)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientConnectionStarted)
    MergeFrom(*source);
  }
}

void CMsgClientConnectionStarted::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientConnectionStarted)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientConnectionStarted_GameConstants_UnitChances::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientConnectionStarted.GameConstants.UnitChances)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  chance_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientConnectionStarted_GameConstants_UnitChances::MergeFrom(const CMsgClientConnectionStarted_GameConstants_UnitChances& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientConnectionStarted.GameConstants.UnitChances)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  chance_.MergeFrom(from.chance_);
}

void CMsgClientConnectionStarted_GameConstants_UnitChances::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientConnectionStarted.GameConstants.UnitChances)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientConnectionStarted_GameConstants_UnitChances* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientConnectionStarted_GameConstants_UnitChances>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientConnectionStarted.GameConstants.UnitChances)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientConnectionStarted.GameConstants.UnitChances)
    MergeFrom(*source);
  }
}

void CMsgClientConnectionStarted_GameConstants_UnitChances::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientConnectionStarted.GameConstants.UnitChances)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientServerHeader::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientServerHeader)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!payload_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*payload_.UnsafeRawStringPointer())->clear();
    }
    msg_id_ = 2;
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientServerHeader::MergeFrom(const CMsgClientServerHeader& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientServerHeader)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_payload();
      payload_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.payload_);
    }
    if (cached_has_bits & 0x00000002u) {
      msg_id_ = from.msg_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientServerHeader::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientServerHeader)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientServerHeader* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientServerHeader>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientServerHeader)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientServerHeader)
    MergeFrom(*source);
  }
}

void CMsgClientServerHeader::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientServerHeader)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientSetDebugNetBuffer::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientSetDebugNetBuffer)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!contents_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*contents_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&net_buffer_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&force_full_send_) -
        reinterpret_cast<char*>(&net_buffer_id_)) + sizeof(force_full_send_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientSetDebugNetBuffer::MergeFrom(const CMsgClientSetDebugNetBuffer& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientSetDebugNetBuffer)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_contents();
      contents_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.contents_);
    }
    if (cached_has_bits & 0x00000002u) {
      net_buffer_id_ = from.net_buffer_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      repeat_ = from.repeat_;
    }
    if (cached_has_bits & 0x00000008u) {
      force_full_send_ = from.force_full_send_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientSetDebugNetBuffer::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientSetDebugNetBuffer)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientSetDebugNetBuffer* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientSetDebugNetBuffer>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientSetDebugNetBuffer)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientSetDebugNetBuffer)
    MergeFrom(*source);
  }
}

void CMsgClientSetDebugNetBuffer::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientSetDebugNetBuffer)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToServerBoardBuddyCommand::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToServerBoardBuddyCommand)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&command_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&pos_y_) -
        reinterpret_cast<char*>(&command_)) + sizeof(pos_y_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToServerBoardBuddyCommand::MergeFrom(const CMsgClientToServerBoardBuddyCommand& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToServerBoardBuddyCommand)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      command_ = from.command_;
    }
    if (cached_has_bits & 0x00000002u) {
      pos_x_ = from.pos_x_;
    }
    if (cached_has_bits & 0x00000004u) {
      pos_y_ = from.pos_y_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToServerBoardBuddyCommand::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToServerBoardBuddyCommand)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToServerBoardBuddyCommand* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToServerBoardBuddyCommand>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToServerBoardBuddyCommand)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToServerBoardBuddyCommand)
    MergeFrom(*source);
  }
}

void CMsgClientToServerBoardBuddyCommand::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToServerBoardBuddyCommand)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToServerChatMsg::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToServerChatMsg)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!custom_text_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*custom_text_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 126u) {
    ::memset(&message_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&sprayed_board_player_slot_) -
        reinterpret_cast<char*>(&message_id_)) + sizeof(sprayed_board_player_slot_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToServerChatMsg::MergeFrom(const CMsgClientToServerChatMsg& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToServerChatMsg)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 127u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_custom_text();
      custom_text_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.custom_text_);
    }
    if (cached_has_bits & 0x00000002u) {
      message_id_ = from.message_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      chat_type_ = from.chat_type_;
    }
    if (cached_has_bits & 0x00000008u) {
      board_spray_id_ = from.board_spray_id_;
    }
    if (cached_has_bits & 0x00000010u) {
      board_spray_x_ = from.board_spray_x_;
    }
    if (cached_has_bits & 0x00000020u) {
      board_spray_y_ = from.board_spray_y_;
    }
    if (cached_has_bits & 0x00000040u) {
      sprayed_board_player_slot_ = from.sprayed_board_player_slot_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToServerChatMsg::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToServerChatMsg)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToServerChatMsg* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToServerChatMsg>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToServerChatMsg)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToServerChatMsg)
    MergeFrom(*source);
  }
}

void CMsgClientToServerChatMsg::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToServerChatMsg)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToServerClickMsg::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToServerClickMsg)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&click_type_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&click_z_) -
        reinterpret_cast<char*>(&click_type_)) + sizeof(click_z_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToServerClickMsg::MergeFrom(const CMsgClientToServerClickMsg& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToServerClickMsg)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      click_type_ = from.click_type_;
    }
    if (cached_has_bits & 0x00000002u) {
      target_player_slot_ = from.target_player_slot_;
    }
    if (cached_has_bits & 0x00000004u) {
      click_x_ = from.click_x_;
    }
    if (cached_has_bits & 0x00000008u) {
      click_y_ = from.click_y_;
    }
    if (cached_has_bits & 0x00000010u) {
      click_z_ = from.click_z_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToServerClickMsg::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToServerClickMsg)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToServerClickMsg* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToServerClickMsg>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToServerClickMsg)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToServerClickMsg)
    MergeFrom(*source);
  }
}

void CMsgClientToServerClickMsg::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToServerClickMsg)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToServerInitData::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToServerInitData)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!load_save_file_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*load_save_file_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!feature_controls_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*feature_controls_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000004u) {
      GOOGLE_DCHECK(game_modifiers_ != NULL);
      game_modifiers_->Clear();
    }
    if (cached_has_bits & 0x00000008u) {
      GOOGLE_DCHECK(game_mode_settings_ != NULL);
      game_mode_settings_->Clear();
    }
  }
  if (cached_has_bits & 240u) {
    ::memset(&event_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&developer_mode_) -
        reinterpret_cast<char*>(&event_id_)) + sizeof(developer_mode_));
  }
  if (cached_has_bits & 16128u) {
    ::memset(&offline_mode_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&active_challenge_slot_id_) -
        reinterpret_cast<char*>(&offline_mode_)) + sizeof(active_challenge_slot_id_));
    local_mmr_level_ = -1;
    game_mode_ = 1;
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToServerInitData::MergeFrom(const CMsgClientToServerInitData& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToServerInitData)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_load_save_file();
      load_save_file_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.load_save_file_);
    }
    if (cached_has_bits & 0x00000002u) {
      set_has_feature_controls();
      feature_controls_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.feature_controls_);
    }
    if (cached_has_bits & 0x00000004u) {
      mutable_game_modifiers()->::CMsgGameModifiers::MergeFrom(from.game_modifiers());
    }
    if (cached_has_bits & 0x00000008u) {
      mutable_game_mode_settings()->::CMsgGameModeSettings::MergeFrom(from.game_mode_settings());
    }
    if (cached_has_bits & 0x00000010u) {
      event_id_ = from.event_id_;
    }
    if (cached_has_bits & 0x00000020u) {
      underlord_ = from.underlord_;
    }
    if (cached_has_bits & 0x00000040u) {
      local_global_leaderboard_rank_ = from.local_global_leaderboard_rank_;
    }
    if (cached_has_bits & 0x00000080u) {
      developer_mode_ = from.developer_mode_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 16128u) {
    if (cached_has_bits & 0x00000100u) {
      offline_mode_ = from.offline_mode_;
    }
    if (cached_has_bits & 0x00000200u) {
      tutorial_ = from.tutorial_;
    }
    if (cached_has_bits & 0x00000400u) {
      bot_difficulty_ = from.bot_difficulty_;
    }
    if (cached_has_bits & 0x00000800u) {
      active_challenge_slot_id_ = from.active_challenge_slot_id_;
    }
    if (cached_has_bits & 0x00001000u) {
      local_mmr_level_ = from.local_mmr_level_;
    }
    if (cached_has_bits & 0x00002000u) {
      game_mode_ = from.game_mode_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToServerInitData::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToServerInitData)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToServerInitData* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToServerInitData>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToServerInitData)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToServerInitData)
    MergeFrom(*source);
  }
}

void CMsgClientToServerInitData::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToServerInitData)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToServerLoadShareCode::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToServerLoadShareCode)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!share_code_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*share_code_.UnsafeRawStringPointer())->clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToServerLoadShareCode::MergeFrom(const CMsgClientToServerLoadShareCode& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToServerLoadShareCode)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_share_code()) {
    set_has_share_code();
    share_code_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.share_code_);
  }
}

void CMsgClientToServerLoadShareCode::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToServerLoadShareCode)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToServerLoadShareCode* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToServerLoadShareCode>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToServerLoadShareCode)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToServerLoadShareCode)
    MergeFrom(*source);
  }
}

void CMsgClientToServerLoadShareCode::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToServerLoadShareCode)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToServerLocalPlayerInventory::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToServerLocalPlayerInventory)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  player_loadout_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToServerLocalPlayerInventory::MergeFrom(const CMsgClientToServerLocalPlayerInventory& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToServerLocalPlayerInventory)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  player_loadout_.MergeFrom(from.player_loadout_);
}

void CMsgClientToServerLocalPlayerInventory::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToServerLocalPlayerInventory)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToServerLocalPlayerInventory* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToServerLocalPlayerInventory>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToServerLocalPlayerInventory)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToServerLocalPlayerInventory)
    MergeFrom(*source);
  }
}

void CMsgClientToServerLocalPlayerInventory::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToServerLocalPlayerInventory)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToServerLocalPlayerInventory_LoadoutItem::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToServerLocalPlayerInventory.LoadoutItem)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&slot_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&def_index_) -
        reinterpret_cast<char*>(&slot_)) + sizeof(def_index_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToServerLocalPlayerInventory_LoadoutItem::MergeFrom(const CMsgClientToServerLocalPlayerInventory_LoadoutItem& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToServerLocalPlayerInventory.LoadoutItem)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      slot_ = from.slot_;
    }
    if (cached_has_bits & 0x00000002u) {
      sub_slot_ = from.sub_slot_;
    }
    if (cached_has_bits & 0x00000004u) {
      def_index_ = from.def_index_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToServerLocalPlayerInventory_LoadoutItem::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToServerLocalPlayerInventory.LoadoutItem)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToServerLocalPlayerInventory_LoadoutItem* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToServerLocalPlayerInventory_LoadoutItem>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToServerLocalPlayerInventory.LoadoutItem)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToServerLocalPlayerInventory.LoadoutItem)
    MergeFrom(*source);
  }
}

void CMsgClientToServerLocalPlayerInventory_LoadoutItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToServerLocalPlayerInventory.LoadoutItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToServerPuzzleLeaderboardCommand::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToServerPuzzleLeaderboardCommand)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  leaderboard_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToServerPuzzleLeaderboardCommand::MergeFrom(const CMsgClientToServerPuzzleLeaderboardCommand& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToServerPuzzleLeaderboardCommand)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_leaderboard()) {
    set_leaderboard(from.leaderboard());
  }
}

void CMsgClientToServerPuzzleLeaderboardCommand::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToServerPuzzleLeaderboardCommand)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToServerPuzzleLeaderboardCommand* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToServerPuzzleLeaderboardCommand>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToServerPuzzleLeaderboardCommand)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToServerPuzzleLeaderboardCommand)
    MergeFrom(*source);
  }
}

void CMsgClientToServerPuzzleLeaderboardCommand::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToServerPuzzleLeaderboardCommand)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToServerTeammateDuosMessage::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToServerTeammateDuosMessage)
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

inline void CMsgClientToServerTeammateDuosMessage::MergeFrom(const CMsgClientToServerTeammateDuosMessage& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToServerTeammateDuosMessage)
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

void CMsgClientToServerTeammateDuosMessage::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToServerTeammateDuosMessage)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToServerTeammateDuosMessage* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToServerTeammateDuosMessage>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToServerTeammateDuosMessage)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToServerTeammateDuosMessage)
    MergeFrom(*source);
  }
}

void CMsgClientToServerTeammateDuosMessage::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToServerTeammateDuosMessage)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToServerUpvoteNotification::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToServerUpvoteNotification)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  notification_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToServerUpvoteNotification::MergeFrom(const CMsgClientToServerUpvoteNotification& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToServerUpvoteNotification)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_notification_id()) {
    set_notification_id(from.notification_id());
  }
}

void CMsgClientToServerUpvoteNotification::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToServerUpvoteNotification)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToServerUpvoteNotification* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToServerUpvoteNotification>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToServerUpvoteNotification)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToServerUpvoteNotification)
    MergeFrom(*source);
  }
}

void CMsgClientToServerUpvoteNotification::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToServerUpvoteNotification)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientUnderlordLoadout::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientUnderlordLoadout)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_defs_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!loadout_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*loadout_name_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 6u) {
    ::memset(&selected_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&underlord_id_) -
        reinterpret_cast<char*>(&selected_)) + sizeof(underlord_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientUnderlordLoadout::MergeFrom(const CMsgClientUnderlordLoadout& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientUnderlordLoadout)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  item_defs_.MergeFrom(from.item_defs_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_loadout_name();
      loadout_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.loadout_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      selected_ = from.selected_;
    }
    if (cached_has_bits & 0x00000004u) {
      underlord_id_ = from.underlord_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientUnderlordLoadout::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientUnderlordLoadout)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientUnderlordLoadout* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientUnderlordLoadout>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientUnderlordLoadout)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientUnderlordLoadout)
    MergeFrom(*source);
  }
}

void CMsgClientUnderlordLoadout::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientUnderlordLoadout)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientUnderlordLoadoutList::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientUnderlordLoadoutList)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  loadouts_.Clear();
  version_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientUnderlordLoadoutList::MergeFrom(const CMsgClientUnderlordLoadoutList& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientUnderlordLoadoutList)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  loadouts_.MergeFrom(from.loadouts_);
  if (from.has_version()) {
    set_version(from.version());
  }
}

void CMsgClientUnderlordLoadoutList::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientUnderlordLoadoutList)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientUnderlordLoadoutList* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientUnderlordLoadoutList>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientUnderlordLoadoutList)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientUnderlordLoadoutList)
    MergeFrom(*source);
  }
}

void CMsgClientUnderlordLoadoutList::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientUnderlordLoadoutList)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgCombatDebugSnapshot::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatDebugSnapshot)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  pathfinding_cells_.Clear();
  active_paths_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgCombatDebugSnapshot::MergeFrom(const CMsgCombatDebugSnapshot& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatDebugSnapshot)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  pathfinding_cells_.MergeFrom(from.pathfinding_cells_);
  active_paths_.MergeFrom(from.active_paths_);
}

void CMsgCombatDebugSnapshot::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatDebugSnapshot)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatDebugSnapshot* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatDebugSnapshot>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatDebugSnapshot)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatDebugSnapshot)
    MergeFrom(*source);
  }
}

void CMsgCombatDebugSnapshot::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatDebugSnapshot)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgCombatDebugSnapshot_ActivePath::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatDebugSnapshot.ActivePath)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  path_waypoints_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&owner_entindex_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&path_waypoint_index_) -
        reinterpret_cast<char*>(&owner_entindex_)) + sizeof(path_waypoint_index_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgCombatDebugSnapshot_ActivePath::MergeFrom(const CMsgCombatDebugSnapshot_ActivePath& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatDebugSnapshot.ActivePath)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  path_waypoints_.MergeFrom(from.path_waypoints_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      owner_entindex_ = from.owner_entindex_;
    }
    if (cached_has_bits & 0x00000002u) {
      path_waypoint_index_ = from.path_waypoint_index_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgCombatDebugSnapshot_ActivePath::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatDebugSnapshot.ActivePath)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatDebugSnapshot_ActivePath* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatDebugSnapshot_ActivePath>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatDebugSnapshot.ActivePath)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatDebugSnapshot.ActivePath)
    MergeFrom(*source);
  }
}

void CMsgCombatDebugSnapshot_ActivePath::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatDebugSnapshot.ActivePath)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgCombatDebugSnapshot_PathfindingCell::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCombatDebugSnapshot.PathfindingCell)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&reserved_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&owner_entindex_) -
        reinterpret_cast<char*>(&reserved_)) + sizeof(owner_entindex_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgCombatDebugSnapshot_PathfindingCell::MergeFrom(const CMsgCombatDebugSnapshot_PathfindingCell& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgCombatDebugSnapshot.PathfindingCell)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      reserved_ = from.reserved_;
    }
    if (cached_has_bits & 0x00000002u) {
      owner_entindex_ = from.owner_entindex_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgCombatDebugSnapshot_PathfindingCell::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCombatDebugSnapshot.PathfindingCell)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCombatDebugSnapshot_PathfindingCell* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCombatDebugSnapshot_PathfindingCell>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCombatDebugSnapshot.PathfindingCell)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCombatDebugSnapshot.PathfindingCell)
    MergeFrom(*source);
  }
}

void CMsgCombatDebugSnapshot_PathfindingCell::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCombatDebugSnapshot.PathfindingCell)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
