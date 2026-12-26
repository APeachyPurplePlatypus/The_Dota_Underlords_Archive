// src: RTTI (protoc 3.5.1 dac_gcmessages_common.proto MergeFrom/CopyFrom batch 1)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gcmessages_common.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CMsgPuzzleLeaderboardHistogram::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgPuzzleLeaderboardHistogram)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(histogram_ != NULL);
    histogram_->Clear();
  }
  if (cached_has_bits & 6u) {
    ::memset(&puzzle_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&leaderboard_type_) -
        reinterpret_cast<char*>(&puzzle_id_)) + sizeof(leaderboard_type_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgPuzzleLeaderboardHistogram::MergeFrom(const CMsgPuzzleLeaderboardHistogram& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgPuzzleLeaderboardHistogram)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_histogram()->::CMsgHistogram::MergeFrom(from.histogram());
    }
    if (cached_has_bits & 0x00000002u) {
      puzzle_id_ = from.puzzle_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      leaderboard_type_ = from.leaderboard_type_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgPuzzleLeaderboardHistogram::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgPuzzleLeaderboardHistogram)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgPuzzleLeaderboardHistogram* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgPuzzleLeaderboardHistogram>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgPuzzleLeaderboardHistogram)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgPuzzleLeaderboardHistogram)
    MergeFrom(*source);
  }
}

void CMsgPuzzleLeaderboardHistogram::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgPuzzleLeaderboardHistogram)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgStartFindingMatchInfo::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgStartFindingMatchInfo)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(game_mode_settings_ != NULL);
    game_mode_settings_->Clear();
  }
  if (cached_has_bits & 126u) {
    ::memset(&client_version_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&region_mode_) -
        reinterpret_cast<char*>(&client_version_)) + sizeof(region_mode_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgStartFindingMatchInfo::MergeFrom(const CMsgStartFindingMatchInfo& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgStartFindingMatchInfo)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 127u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_game_mode_settings()->::CMsgGameModeSettings::MergeFrom(from.game_mode_settings());
    }
    if (cached_has_bits & 0x00000002u) {
      client_version_ = from.client_version_;
    }
    if (cached_has_bits & 0x00000004u) {
      match_mode_ = from.match_mode_;
    }
    if (cached_has_bits & 0x00000008u) {
      platform_ = from.platform_;
    }
    if (cached_has_bits & 0x00000010u) {
      bot_difficulty_ = from.bot_difficulty_;
    }
    if (cached_has_bits & 0x00000020u) {
      game_mode_ = from.game_mode_;
    }
    if (cached_has_bits & 0x00000040u) {
      region_mode_ = from.region_mode_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgStartFindingMatchInfo::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgStartFindingMatchInfo)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgStartFindingMatchInfo* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgStartFindingMatchInfo>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgStartFindingMatchInfo)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgStartFindingMatchInfo)
    MergeFrom(*source);
  }
}

void CMsgStartFindingMatchInfo::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgStartFindingMatchInfo)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgStreetfightSettings::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgStreetfightSettings)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_ids_for_player_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&underlord_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&prestige_level_) -
        reinterpret_cast<char*>(&underlord_id_)) + sizeof(prestige_level_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgStreetfightSettings::MergeFrom(const CMsgStreetfightSettings& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgStreetfightSettings)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  item_ids_for_player_.MergeFrom(from.item_ids_for_player_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      underlord_id_ = from.underlord_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      streetfight_id_ = from.streetfight_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      prestige_level_ = from.prestige_level_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgStreetfightSettings::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgStreetfightSettings)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgStreetfightSettings* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgStreetfightSettings>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgStreetfightSettings)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgStreetfightSettings)
    MergeFrom(*source);
  }
}

void CMsgStreetfightSettings::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgStreetfightSettings)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CSODACParty::Clear() {
// @@protoc_insertion_point(message_clear_start:CSODACParty)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  members_.Clear();
  invites_.Clear();
  left_members_.Clear();
  teams_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!party_password_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*party_password_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(custom_modifier_ != NULL);
      custom_modifier_->Clear();
    }
  }
  if (cached_has_bits & 124u) {
    ::memset(&party_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&join_code_) -
        reinterpret_cast<char*>(&party_id_)) + sizeof(join_code_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CSODACParty::MergeFrom(const CSODACParty& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CSODACParty)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  members_.MergeFrom(from.members_);
  invites_.MergeFrom(from.invites_);
  left_members_.MergeFrom(from.left_members_);
  teams_.MergeFrom(from.teams_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 127u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_party_password();
      party_password_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.party_password_);
    }
    if (cached_has_bits & 0x00000002u) {
      mutable_custom_modifier()->::CMsgGameModifiers::MergeFrom(from.custom_modifier());
    }
    if (cached_has_bits & 0x00000004u) {
      party_id_ = from.party_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      in_match_making_ = from.in_match_making_;
    }
    if (cached_has_bits & 0x00000010u) {
      use_custom_modifier_ = from.use_custom_modifier_;
    }
    if (cached_has_bits & 0x00000020u) {
      bot_difficulty_ = from.bot_difficulty_;
    }
    if (cached_has_bits & 0x00000040u) {
      join_code_ = from.join_code_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CSODACParty::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CSODACParty)
  GOOGLE_DCHECK_NE(&from, this);
  const CSODACParty* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CSODACParty>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CSODACParty)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CSODACParty)
    MergeFrom(*source);
  }
}

void CSODACParty::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CSODACParty)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
