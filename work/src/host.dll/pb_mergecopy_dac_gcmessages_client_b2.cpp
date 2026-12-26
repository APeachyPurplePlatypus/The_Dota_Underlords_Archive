// src: RTTI (protoc 3.5.1 dac_gcmessages_client.proto MergeFrom/CopyFrom batch 2)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gcmessages_client.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CMsgClientToGCGetMatchHistoryResponse_MatchStats::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetMatchHistoryResponse.MatchStats)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  stat_id_.Clear();
  value_.Clear();
  match_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetMatchHistoryResponse_MatchStats::MergeFrom(const CMsgClientToGCGetMatchHistoryResponse_MatchStats& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetMatchHistoryResponse.MatchStats)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  stat_id_.MergeFrom(from.stat_id_);
  value_.MergeFrom(from.value_);
  if (from.has_match_id()) {
    set_match_id(from.match_id());
  }
}

void CMsgClientToGCGetMatchHistoryResponse_MatchStats::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetMatchHistoryResponse.MatchStats)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetMatchHistoryResponse_MatchStats* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetMatchHistoryResponse_MatchStats>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetMatchHistoryResponse.MatchStats)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetMatchHistoryResponse.MatchStats)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetMatchHistoryResponse_MatchStats::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetMatchHistoryResponse.MatchStats)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetPostMatchStats::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetPostMatchStats)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  match_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetPostMatchStats::MergeFrom(const CMsgClientToGCGetPostMatchStats& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetPostMatchStats)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_match_id()) {
    set_match_id(from.match_id());
  }
}

void CMsgClientToGCGetPostMatchStats::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetPostMatchStats)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetPostMatchStats* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetPostMatchStats>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetPostMatchStats)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetPostMatchStats)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetPostMatchStats::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetPostMatchStats)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetPostMatchStatsResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetPostMatchStatsResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(match_stats_ != NULL);
    match_stats_->Clear();
  }
  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetPostMatchStatsResponse::MergeFrom(const CMsgClientToGCGetPostMatchStatsResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetPostMatchStatsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_match_stats()->::CMsgPublicPostMatchStats::MergeFrom(from.match_stats());
    }
    if (cached_has_bits & 0x00000002u) {
      result_ = from.result_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetPostMatchStatsResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetPostMatchStatsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetPostMatchStatsResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetPostMatchStatsResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetPostMatchStatsResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetPostMatchStatsResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetPostMatchStatsResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetPostMatchStatsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetProfile::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetProfile)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  account_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetProfile::MergeFrom(const CMsgClientToGCGetProfile& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetProfile)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_account_id()) {
    set_account_id(from.account_id());
  }
}

void CMsgClientToGCGetProfile::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetProfile)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetProfile* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetProfile>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetProfile)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetProfile)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetProfile::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetProfile)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetProfileResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetProfileResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  citycrawl_progress_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 255u) {
    ::memset(&result_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&stats_underlord_winrate_4_) -
        reinterpret_cast<char*>(&result_)) + sizeof(stats_underlord_winrate_4_));
  }
  if (cached_has_bits & 65280u) {
    ::memset(&selected_underlord_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&stats_highest_net_worth_) -
        reinterpret_cast<char*>(&selected_underlord_id_)) + sizeof(stats_highest_net_worth_));
  }
  if (cached_has_bits & 196608u) {
    ::memset(&stats_latest_round_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&stats_undefeated_knockout_games_) -
        reinterpret_cast<char*>(&stats_latest_round_)) + sizeof(stats_undefeated_knockout_games_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetProfileResponse::MergeFrom(const CMsgClientToGCGetProfileResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetProfileResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  citycrawl_progress_.MergeFrom(from.citycrawl_progress_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      result_ = from.result_;
    }
    if (cached_has_bits & 0x00000002u) {
      bp_progress_ = from.bp_progress_;
    }
    if (cached_has_bits & 0x00000004u) {
      knockout_rank_score_ = from.knockout_rank_score_;
    }
    if (cached_has_bits & 0x00000008u) {
      standard_rank_score_ = from.standard_rank_score_;
    }
    if (cached_has_bits & 0x00000010u) {
      stats_underlord_winrate_1_ = from.stats_underlord_winrate_1_;
    }
    if (cached_has_bits & 0x00000020u) {
      stats_underlord_winrate_2_ = from.stats_underlord_winrate_2_;
    }
    if (cached_has_bits & 0x00000040u) {
      stats_underlord_winrate_3_ = from.stats_underlord_winrate_3_;
    }
    if (cached_has_bits & 0x00000080u) {
      stats_underlord_winrate_4_ = from.stats_underlord_winrate_4_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 65280u) {
    if (cached_has_bits & 0x00000100u) {
      selected_underlord_id_ = from.selected_underlord_id_;
    }
    if (cached_has_bits & 0x00000200u) {
      selected_underlord_poster_title_ = from.selected_underlord_poster_title_;
    }
    if (cached_has_bits & 0x00000400u) {
      stats_first_finishes_ = from.stats_first_finishes_;
    }
    if (cached_has_bits & 0x00000800u) {
      stats_second_finishes_ = from.stats_second_finishes_;
    }
    if (cached_has_bits & 0x00001000u) {
      stats_third_finishes_ = from.stats_third_finishes_;
    }
    if (cached_has_bits & 0x00002000u) {
      stats_games_played_ = from.stats_games_played_;
    }
    if (cached_has_bits & 0x00004000u) {
      stats_most_total_damage_ = from.stats_most_total_damage_;
    }
    if (cached_has_bits & 0x00008000u) {
      stats_highest_net_worth_ = from.stats_highest_net_worth_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 196608u) {
    if (cached_has_bits & 0x00010000u) {
      stats_latest_round_ = from.stats_latest_round_;
    }
    if (cached_has_bits & 0x00020000u) {
      stats_undefeated_knockout_games_ = from.stats_undefeated_knockout_games_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetProfileResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetProfileResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetProfileResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetProfileResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetProfileResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetProfileResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetProfileResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetProfileResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetProfileResponse_CityCrawlProgress::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetProfileResponse.CityCrawlProgress)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&underlord_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&total_) -
        reinterpret_cast<char*>(&underlord_id_)) + sizeof(total_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetProfileResponse_CityCrawlProgress::MergeFrom(const CMsgClientToGCGetProfileResponse_CityCrawlProgress& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetProfileResponse.CityCrawlProgress)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      underlord_id_ = from.underlord_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      progress_ = from.progress_;
    }
    if (cached_has_bits & 0x00000004u) {
      total_ = from.total_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetProfileResponse_CityCrawlProgress::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetProfileResponse.CityCrawlProgress)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetProfileResponse_CityCrawlProgress* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetProfileResponse_CityCrawlProgress>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetProfileResponse.CityCrawlProgress)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetProfileResponse.CityCrawlProgress)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetProfileResponse_CityCrawlProgress::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetProfileResponse.CityCrawlProgress)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetPuzzleLeaderboards::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetPuzzleLeaderboards)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&puzzle_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&count_) -
        reinterpret_cast<char*>(&puzzle_id_)) + sizeof(count_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetPuzzleLeaderboards::MergeFrom(const CMsgClientToGCGetPuzzleLeaderboards& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetPuzzleLeaderboards)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      puzzle_id_ = from.puzzle_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      count_ = from.count_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetPuzzleLeaderboards::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetPuzzleLeaderboards)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetPuzzleLeaderboards* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetPuzzleLeaderboards>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetPuzzleLeaderboards)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetPuzzleLeaderboards)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetPuzzleLeaderboards::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetPuzzleLeaderboards)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetPuzzleLeaderboardsResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetPuzzleLeaderboardsResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  leaderboards_.Clear();
  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetPuzzleLeaderboardsResponse::MergeFrom(const CMsgClientToGCGetPuzzleLeaderboardsResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetPuzzleLeaderboardsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  leaderboards_.MergeFrom(from.leaderboards_);
  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCGetPuzzleLeaderboardsResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetPuzzleLeaderboardsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetPuzzleLeaderboardsResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetPuzzleLeaderboardsResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetPuzzleLeaderboardsResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetPuzzleLeaderboardsResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetPuzzleLeaderboardsResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetPuzzleLeaderboardsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetPuzzleLeaderboardsResponse_Leaderboard::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetPuzzleLeaderboardsResponse.Leaderboard)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  leaderboard_entry_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!board_code_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*board_code_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(histogram_ != NULL);
      histogram_->Clear();
    }
  }
  leaderboard_type_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetPuzzleLeaderboardsResponse_Leaderboard::MergeFrom(const CMsgClientToGCGetPuzzleLeaderboardsResponse_Leaderboard& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetPuzzleLeaderboardsResponse.Leaderboard)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  leaderboard_entry_.MergeFrom(from.leaderboard_entry_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_board_code();
      board_code_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.board_code_);
    }
    if (cached_has_bits & 0x00000002u) {
      mutable_histogram()->::CMsgHistogram::MergeFrom(from.histogram());
    }
    if (cached_has_bits & 0x00000004u) {
      leaderboard_type_ = from.leaderboard_type_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetPuzzleLeaderboardsResponse_Leaderboard::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetPuzzleLeaderboardsResponse.Leaderboard)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetPuzzleLeaderboardsResponse_Leaderboard* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetPuzzleLeaderboardsResponse_Leaderboard>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetPuzzleLeaderboardsResponse.Leaderboard)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetPuzzleLeaderboardsResponse.Leaderboard)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetPuzzleLeaderboardsResponse_Leaderboard::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetPuzzleLeaderboardsResponse.Leaderboard)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetPuzzleLeaderboardsResponse_LeaderboardEntry::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetPuzzleLeaderboardsResponse.LeaderboardEntry)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!persona_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*persona_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 6u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&value_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(value_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetPuzzleLeaderboardsResponse_LeaderboardEntry::MergeFrom(const CMsgClientToGCGetPuzzleLeaderboardsResponse_LeaderboardEntry& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetPuzzleLeaderboardsResponse.LeaderboardEntry)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_persona();
      persona_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.persona_);
    }
    if (cached_has_bits & 0x00000002u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      value_ = from.value_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetPuzzleLeaderboardsResponse_LeaderboardEntry::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetPuzzleLeaderboardsResponse.LeaderboardEntry)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetPuzzleLeaderboardsResponse_LeaderboardEntry* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetPuzzleLeaderboardsResponse_LeaderboardEntry>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetPuzzleLeaderboardsResponse.LeaderboardEntry)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetPuzzleLeaderboardsResponse.LeaderboardEntry)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetPuzzleLeaderboardsResponse_LeaderboardEntry::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetPuzzleLeaderboardsResponse.LeaderboardEntry)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetRegionModeInfo::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetRegionModeInfo)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetRegionModeInfo::MergeFrom(const CMsgClientToGCGetRegionModeInfo& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetRegionModeInfo)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgClientToGCGetRegionModeInfo::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetRegionModeInfo)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetRegionModeInfo* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetRegionModeInfo>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetRegionModeInfo)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetRegionModeInfo)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetRegionModeInfo::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetRegionModeInfo)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetRegionModeInfoResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetRegionModeInfoResponse)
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

inline void CMsgClientToGCGetRegionModeInfoResponse::MergeFrom(const CMsgClientToGCGetRegionModeInfoResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetRegionModeInfoResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_password()) {
    set_has_password();
    password_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.password_);
  }
}

void CMsgClientToGCGetRegionModeInfoResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetRegionModeInfoResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetRegionModeInfoResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetRegionModeInfoResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetRegionModeInfoResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetRegionModeInfoResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetRegionModeInfoResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetRegionModeInfoResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCHandleItemPurchase::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCHandleItemPurchase)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  store_info_test_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(store_info_ios_ != NULL);
      store_info_ios_->Clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(store_info_google_play_ != NULL);
      store_info_google_play_->Clear();
    }
  }
  if (cached_has_bits & 60u) {
    ::memset(&store_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&platform_) -
        reinterpret_cast<char*>(&store_id_)) + sizeof(platform_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCHandleItemPurchase::MergeFrom(const CMsgClientToGCHandleItemPurchase& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCHandleItemPurchase)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  store_info_test_.MergeFrom(from.store_info_test_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 63u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_store_info_ios()->::CMsgClientToGCHandleItemPurchase_StoreInfo_iOS::MergeFrom(from.store_info_ios());
    }
    if (cached_has_bits & 0x00000002u) {
      mutable_store_info_google_play()->::CMsgClientToGCHandleItemPurchase_StoreInfo_GooglePlay::MergeFrom(from.store_info_google_play());
    }
    if (cached_has_bits & 0x00000004u) {
      store_id_ = from.store_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      client_version_ = from.client_version_;
    }
    if (cached_has_bits & 0x00000010u) {
      device_id_ = from.device_id_;
    }
    if (cached_has_bits & 0x00000020u) {
      platform_ = from.platform_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCHandleItemPurchase::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCHandleItemPurchase)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCHandleItemPurchase* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCHandleItemPurchase>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCHandleItemPurchase)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCHandleItemPurchase)
    MergeFrom(*source);
  }
}

void CMsgClientToGCHandleItemPurchase::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCHandleItemPurchase)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCHandleItemPurchaseResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCHandleItemPurchaseResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  purchase_responses_.Clear();
  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCHandleItemPurchaseResponse::MergeFrom(const CMsgClientToGCHandleItemPurchaseResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCHandleItemPurchaseResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  purchase_responses_.MergeFrom(from.purchase_responses_);
  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCHandleItemPurchaseResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCHandleItemPurchaseResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCHandleItemPurchaseResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCHandleItemPurchaseResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCHandleItemPurchaseResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCHandleItemPurchaseResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCHandleItemPurchaseResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCHandleItemPurchaseResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCHandleItemPurchaseResponse.PurchaseResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!store_sku_id_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*store_sku_id_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!token_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*token_.UnsafeRawStringPointer())->clear();
    }
  }
  if (cached_has_bits & 12u) {
    ::memset(&result_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&purchase_item_result_) -
        reinterpret_cast<char*>(&result_)) + sizeof(purchase_item_result_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse::MergeFrom(const CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCHandleItemPurchaseResponse.PurchaseResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_store_sku_id();
      store_sku_id_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.store_sku_id_);
    }
    if (cached_has_bits & 0x00000002u) {
      set_has_token();
      token_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.token_);
    }
    if (cached_has_bits & 0x00000004u) {
      result_ = from.result_;
    }
    if (cached_has_bits & 0x00000008u) {
      purchase_item_result_ = from.purchase_item_result_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCHandleItemPurchaseResponse.PurchaseResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCHandleItemPurchaseResponse.PurchaseResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCHandleItemPurchaseResponse.PurchaseResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCHandleItemPurchaseResponse.PurchaseResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCHandleItemPurchase_StoreInfo_Test::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCHandleItemPurchase.StoreInfo_Test)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!token_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*token_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 6u) {
    ::memset(&def_index_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&quantity_) -
        reinterpret_cast<char*>(&def_index_)) + sizeof(quantity_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCHandleItemPurchase_StoreInfo_Test::MergeFrom(const CMsgClientToGCHandleItemPurchase_StoreInfo_Test& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCHandleItemPurchase.StoreInfo_Test)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_token();
      token_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.token_);
    }
    if (cached_has_bits & 0x00000002u) {
      def_index_ = from.def_index_;
    }
    if (cached_has_bits & 0x00000004u) {
      quantity_ = from.quantity_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_Test::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCHandleItemPurchase.StoreInfo_Test)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCHandleItemPurchase_StoreInfo_Test* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCHandleItemPurchase_StoreInfo_Test>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCHandleItemPurchase.StoreInfo_Test)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCHandleItemPurchase.StoreInfo_Test)
    MergeFrom(*source);
  }
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_Test::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCHandleItemPurchase.StoreInfo_Test)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCIsInMatchmaking::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCIsInMatchmaking)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCIsInMatchmaking::MergeFrom(const CMsgClientToGCIsInMatchmaking& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCIsInMatchmaking)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgClientToGCIsInMatchmaking::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCIsInMatchmaking)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCIsInMatchmaking* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCIsInMatchmaking>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCIsInMatchmaking)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCIsInMatchmaking)
    MergeFrom(*source);
  }
}

void CMsgClientToGCIsInMatchmaking::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCIsInMatchmaking)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCIsInMatchmakingResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCIsInMatchmakingResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  in_matchmaking_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCIsInMatchmakingResponse::MergeFrom(const CMsgClientToGCIsInMatchmakingResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCIsInMatchmakingResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_in_matchmaking()) {
    set_in_matchmaking(from.in_matchmaking());
  }
}

void CMsgClientToGCIsInMatchmakingResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCIsInMatchmakingResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCIsInMatchmakingResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCIsInMatchmakingResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCIsInMatchmakingResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCIsInMatchmakingResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCIsInMatchmakingResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCIsInMatchmakingResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCLeaveLobby::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCLeaveLobby)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  lobby_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCLeaveLobby::MergeFrom(const CMsgClientToGCLeaveLobby& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCLeaveLobby)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_lobby_id()) {
    set_lobby_id(from.lobby_id());
  }
}

void CMsgClientToGCLeaveLobby::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCLeaveLobby)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCLeaveLobby* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCLeaveLobby>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCLeaveLobby)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCLeaveLobby)
    MergeFrom(*source);
  }
}

void CMsgClientToGCLeaveLobby::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCLeaveLobby)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCLeaveLobbyResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCLeaveLobbyResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCLeaveLobbyResponse::MergeFrom(const CMsgClientToGCLeaveLobbyResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCLeaveLobbyResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgClientToGCLeaveLobbyResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCLeaveLobbyResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCLeaveLobbyResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCLeaveLobbyResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCLeaveLobbyResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCLeaveLobbyResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCLeaveLobbyResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCLeaveLobbyResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCPartyAction::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCPartyAction)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&party_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&uint_value_) -
        reinterpret_cast<char*>(&party_id_)) + sizeof(uint_value_));
    action_id_ = 1;
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCPartyAction::MergeFrom(const CMsgClientToGCPartyAction& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCPartyAction)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      party_id_ = from.party_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      target_account_id_ = from.target_account_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      bool_value_ = from.bool_value_;
    }
    if (cached_has_bits & 0x00000008u) {
      uint_value_ = from.uint_value_;
    }
    if (cached_has_bits & 0x00000010u) {
      action_id_ = from.action_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCPartyAction::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCPartyAction)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCPartyAction* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCPartyAction>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCPartyAction)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCPartyAction)
    MergeFrom(*source);
  }
}

void CMsgClientToGCPartyAction::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCPartyAction)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCPartyActionResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCPartyActionResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCPartyActionResponse::MergeFrom(const CMsgClientToGCPartyActionResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCPartyActionResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCPartyActionResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCPartyActionResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCPartyActionResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCPartyActionResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCPartyActionResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCPartyActionResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCPartyActionResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCPartyActionResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCPartyClientVersion::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCPartyClientVersion)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(party_mm_info_ != NULL);
    party_mm_info_->Clear();
  }
  party_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCPartyClientVersion::MergeFrom(const CMsgClientToGCPartyClientVersion& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCPartyClientVersion)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_party_mm_info()->::CMsgPartyMMInfo::MergeFrom(from.party_mm_info());
    }
    if (cached_has_bits & 0x00000002u) {
      party_id_ = from.party_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCPartyClientVersion::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCPartyClientVersion)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCPartyClientVersion* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCPartyClientVersion>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCPartyClientVersion)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCPartyClientVersion)
    MergeFrom(*source);
  }
}

void CMsgClientToGCPartyClientVersion::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCPartyClientVersion)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCPartyCreate::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCPartyCreate)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(party_mm_info_ != NULL);
    party_mm_info_->Clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&invite_account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&disable_party_code_) -
        reinterpret_cast<char*>(&invite_account_id_)) + sizeof(disable_party_code_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCPartyCreate::MergeFrom(const CMsgClientToGCPartyCreate& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCPartyCreate)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_party_mm_info()->::CMsgPartyMMInfo::MergeFrom(from.party_mm_info());
    }
    if (cached_has_bits & 0x00000002u) {
      invite_account_id_ = from.invite_account_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      start_ready_ = from.start_ready_;
    }
    if (cached_has_bits & 0x00000008u) {
      disable_party_code_ = from.disable_party_code_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCPartyCreate::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCPartyCreate)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCPartyCreate* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCPartyCreate>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCPartyCreate)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCPartyCreate)
    MergeFrom(*source);
  }
}

void CMsgClientToGCPartyCreate::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCPartyCreate)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCPartyCreateResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCPartyCreateResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&party_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&result_) -
        reinterpret_cast<char*>(&party_id_)) + sizeof(result_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCPartyCreateResponse::MergeFrom(const CMsgClientToGCPartyCreateResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCPartyCreateResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      party_id_ = from.party_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      result_ = from.result_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCPartyCreateResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCPartyCreateResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCPartyCreateResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCPartyCreateResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCPartyCreateResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCPartyCreateResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCPartyCreateResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCPartyCreateResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
