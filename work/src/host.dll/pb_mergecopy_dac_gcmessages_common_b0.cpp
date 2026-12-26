// src: RTTI (protoc 3.5.1 dac_gcmessages_common.proto MergeFrom/CopyFrom batch 0)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gcmessages_common.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CMsgAnyToGCReportAsserts::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgAnyToGCReportAsserts)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  asserts_.Clear();
  version_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgAnyToGCReportAsserts::MergeFrom(const CMsgAnyToGCReportAsserts& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgAnyToGCReportAsserts)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  asserts_.MergeFrom(from.asserts_);
  if (from.has_version()) {
    set_version(from.version());
  }
}

void CMsgAnyToGCReportAsserts::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgAnyToGCReportAsserts)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgAnyToGCReportAsserts* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgAnyToGCReportAsserts>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgAnyToGCReportAsserts)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgAnyToGCReportAsserts)
    MergeFrom(*source);
  }
}

void CMsgAnyToGCReportAsserts::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgAnyToGCReportAsserts)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgAnyToGCReportAssertsResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgAnyToGCReportAssertsResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  success_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgAnyToGCReportAssertsResponse::MergeFrom(const CMsgAnyToGCReportAssertsResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgAnyToGCReportAssertsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_success()) {
    set_success(from.success());
  }
}

void CMsgAnyToGCReportAssertsResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgAnyToGCReportAssertsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgAnyToGCReportAssertsResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgAnyToGCReportAssertsResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgAnyToGCReportAssertsResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgAnyToGCReportAssertsResponse)
    MergeFrom(*source);
  }
}

void CMsgAnyToGCReportAssertsResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgAnyToGCReportAssertsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgAnyToGCReportAsserts_TrackedAssert::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgAnyToGCReportAsserts.TrackedAssert)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!filename_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*filename_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!sample_msg_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*sample_msg_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000004u) {
      GOOGLE_DCHECK(!sample_stack_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*sample_stack_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000008u) {
      GOOGLE_DCHECK(!function_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*function_name_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000010u) {
      GOOGLE_DCHECK(!condition_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*condition_.UnsafeRawStringPointer())->clear();
    }
  }
  if (cached_has_bits & 96u) {
    ::memset(&line_number_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&times_fired_) -
        reinterpret_cast<char*>(&line_number_)) + sizeof(times_fired_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgAnyToGCReportAsserts_TrackedAssert::MergeFrom(const CMsgAnyToGCReportAsserts_TrackedAssert& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgAnyToGCReportAsserts.TrackedAssert)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 127u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_filename();
      filename_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.filename_);
    }
    if (cached_has_bits & 0x00000002u) {
      set_has_sample_msg();
      sample_msg_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.sample_msg_);
    }
    if (cached_has_bits & 0x00000004u) {
      set_has_sample_stack();
      sample_stack_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.sample_stack_);
    }
    if (cached_has_bits & 0x00000008u) {
      set_has_function_name();
      function_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.function_name_);
    }
    if (cached_has_bits & 0x00000010u) {
      set_has_condition();
      condition_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.condition_);
    }
    if (cached_has_bits & 0x00000020u) {
      line_number_ = from.line_number_;
    }
    if (cached_has_bits & 0x00000040u) {
      times_fired_ = from.times_fired_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgAnyToGCReportAsserts_TrackedAssert::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgAnyToGCReportAsserts.TrackedAssert)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgAnyToGCReportAsserts_TrackedAssert* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgAnyToGCReportAsserts_TrackedAssert>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgAnyToGCReportAsserts.TrackedAssert)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgAnyToGCReportAsserts.TrackedAssert)
    MergeFrom(*source);
  }
}

void CMsgAnyToGCReportAsserts_TrackedAssert::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgAnyToGCReportAsserts.TrackedAssert)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGameModeSettings::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGameModeSettings)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  clear_settings();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGameModeSettings::MergeFrom(const CMsgGameModeSettings& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGameModeSettings)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  switch (from.settings_case()) {
    case kPuzzleId: {
      set_puzzle_id(from.puzzle_id());
      break;
    }
    case kTutorialPhase: {
      set_tutorial_phase(from.tutorial_phase());
      break;
    }
    case kSandboxShareCode: {
      set_sandbox_share_code(from.sandbox_share_code());
      break;
    }
    case kStreetfightSettings: {
      mutable_streetfight_settings()->::CMsgStreetfightSettings::MergeFrom(from.streetfight_settings());
      break;
    }
    case SETTINGS_NOT_SET: {
      break;
    }
  }
}

void CMsgGameModeSettings::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGameModeSettings)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGameModeSettings* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGameModeSettings>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGameModeSettings)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGameModeSettings)
    MergeFrom(*source);
  }
}

void CMsgGameModeSettings::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGameModeSettings)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGameModifiers::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGameModifiers)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGameModifiers::MergeFrom(const CMsgGameModifiers& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGameModifiers)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgGameModifiers::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGameModifiers)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGameModifiers* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGameModifiers>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGameModifiers)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGameModifiers)
    MergeFrom(*source);
  }
}

void CMsgGameModifiers::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGameModifiers)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgHistogram::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgHistogram)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  histogram_buckets_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgHistogram::MergeFrom(const CMsgHistogram& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgHistogram)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  histogram_buckets_.MergeFrom(from.histogram_buckets_);
}

void CMsgHistogram::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgHistogram)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgHistogram* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgHistogram>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgHistogram)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgHistogram)
    MergeFrom(*source);
  }
}

void CMsgHistogram::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgHistogram)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgHistogram_HistogramBucket::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgHistogram.HistogramBucket)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&value_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&count_) -
        reinterpret_cast<char*>(&value_)) + sizeof(count_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgHistogram_HistogramBucket::MergeFrom(const CMsgHistogram_HistogramBucket& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgHistogram.HistogramBucket)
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
      count_ = from.count_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgHistogram_HistogramBucket::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgHistogram.HistogramBucket)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgHistogram_HistogramBucket* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgHistogram_HistogramBucket>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgHistogram.HistogramBucket)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgHistogram.HistogramBucket)
    MergeFrom(*source);
  }
}

void CMsgHistogram_HistogramBucket::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgHistogram.HistogramBucket)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgPuzzleLeaderboardHistogramList::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgPuzzleLeaderboardHistogramList)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  leaderboard_histograms_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgPuzzleLeaderboardHistogramList::MergeFrom(const CMsgPuzzleLeaderboardHistogramList& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgPuzzleLeaderboardHistogramList)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  leaderboard_histograms_.MergeFrom(from.leaderboard_histograms_);
}

void CMsgPuzzleLeaderboardHistogramList::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgPuzzleLeaderboardHistogramList)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgPuzzleLeaderboardHistogramList* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgPuzzleLeaderboardHistogramList>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgPuzzleLeaderboardHistogramList)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgPuzzleLeaderboardHistogramList)
    MergeFrom(*source);
  }
}

void CMsgPuzzleLeaderboardHistogramList::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgPuzzleLeaderboardHistogramList)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgRegionPingTimesClient::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRegionPingTimesClient)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  data_center_codes_.Clear();
  ping_times_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgRegionPingTimesClient::MergeFrom(const CMsgRegionPingTimesClient& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgRegionPingTimesClient)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  data_center_codes_.MergeFrom(from.data_center_codes_);
  ping_times_.MergeFrom(from.ping_times_);
}

void CMsgRegionPingTimesClient::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRegionPingTimesClient)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRegionPingTimesClient* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRegionPingTimesClient>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRegionPingTimesClient)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRegionPingTimesClient)
    MergeFrom(*source);
  }
}

void CMsgRegionPingTimesClient::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRegionPingTimesClient)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgTeamInfo::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgTeamInfo)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  member_account_ids_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!team_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*team_name_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&mmr_level_score_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&mmr_leaderboard_place_) -
        reinterpret_cast<char*>(&mmr_level_score_)) + sizeof(mmr_leaderboard_place_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgTeamInfo::MergeFrom(const CMsgTeamInfo& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgTeamInfo)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  member_account_ids_.MergeFrom(from.member_account_ids_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_team_name();
      team_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.team_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      mmr_level_score_ = from.mmr_level_score_;
    }
    if (cached_has_bits & 0x00000004u) {
      mmr_level_ = from.mmr_level_;
    }
    if (cached_has_bits & 0x00000008u) {
      mmr_leaderboard_place_ = from.mmr_leaderboard_place_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgTeamInfo::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgTeamInfo)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgTeamInfo* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgTeamInfo>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgTeamInfo)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgTeamInfo)
    MergeFrom(*source);
  }
}

void CMsgTeamInfo::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgTeamInfo)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CSOAccountSyncStorage::Clear() {
// @@protoc_insertion_point(message_clear_start:CSOAccountSyncStorage)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&value_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(value_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CSOAccountSyncStorage::MergeFrom(const CSOAccountSyncStorage& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CSOAccountSyncStorage)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      id_ = from.id_;
    }
    if (cached_has_bits & 0x00000004u) {
      value_ = from.value_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CSOAccountSyncStorage::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CSOAccountSyncStorage)
  GOOGLE_DCHECK_NE(&from, this);
  const CSOAccountSyncStorage* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CSOAccountSyncStorage>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CSOAccountSyncStorage)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CSOAccountSyncStorage)
    MergeFrom(*source);
  }
}

void CSOAccountSyncStorage::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CSOAccountSyncStorage)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CSODACLobby::Clear() {
// @@protoc_insertion_point(message_clear_start:CSODACLobby)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 255u) {
    ::memset(&server_version_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&match_mode_) -
        reinterpret_cast<char*>(&server_version_)) + sizeof(match_mode_));
  }
  if (cached_has_bits & 1792u) {
    ::memset(&udp_connect_ip_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&game_mode_) -
        reinterpret_cast<char*>(&udp_connect_ip_)) + sizeof(game_mode_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CSODACLobby::MergeFrom(const CSODACLobby& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CSODACLobby)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      server_version_ = from.server_version_;
    }
    if (cached_has_bits & 0x00000002u) {
      compatibility_version_ = from.compatibility_version_;
    }
    if (cached_has_bits & 0x00000004u) {
      server_steam_id_ = from.server_steam_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      lobby_id_ = from.lobby_id_;
    }
    if (cached_has_bits & 0x00000010u) {
      match_id_ = from.match_id_;
    }
    if (cached_has_bits & 0x00000020u) {
      dev_ignore_staging_files_ = from.dev_ignore_staging_files_;
    }
    if (cached_has_bits & 0x00000040u) {
      server_state_ = from.server_state_;
    }
    if (cached_has_bits & 0x00000080u) {
      match_mode_ = from.match_mode_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 1792u) {
    if (cached_has_bits & 0x00000100u) {
      udp_connect_ip_ = from.udp_connect_ip_;
    }
    if (cached_has_bits & 0x00000200u) {
      udp_connect_port_ = from.udp_connect_port_;
    }
    if (cached_has_bits & 0x00000400u) {
      game_mode_ = from.game_mode_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CSODACLobby::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CSODACLobby)
  GOOGLE_DCHECK_NE(&from, this);
  const CSODACLobby* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CSODACLobby>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CSODACLobby)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CSODACLobby)
    MergeFrom(*source);
  }
}

void CSODACLobby::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CSODACLobby)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CSODACParty_Invite::Clear() {
// @@protoc_insertion_point(message_clear_start:CSODACParty.Invite)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!persona_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*persona_name_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 6u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&invited_by_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(invited_by_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CSODACParty_Invite::MergeFrom(const CSODACParty_Invite& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CSODACParty.Invite)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_persona_name();
      persona_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.persona_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      invited_by_ = from.invited_by_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CSODACParty_Invite::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CSODACParty.Invite)
  GOOGLE_DCHECK_NE(&from, this);
  const CSODACParty_Invite* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CSODACParty_Invite>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CSODACParty.Invite)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CSODACParty.Invite)
    MergeFrom(*source);
  }
}

void CSODACParty_Invite::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CSODACParty.Invite)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CSODACParty_LeftMember::Clear() {
// @@protoc_insertion_point(message_clear_start:CSODACParty.LeftMember)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&player_type_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(player_type_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CSODACParty_LeftMember::MergeFrom(const CSODACParty_LeftMember& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CSODACParty.LeftMember)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      rights_flags_ = from.rights_flags_;
    }
    if (cached_has_bits & 0x00000004u) {
      player_type_ = from.player_type_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CSODACParty_LeftMember::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CSODACParty.LeftMember)
  GOOGLE_DCHECK_NE(&from, this);
  const CSODACParty_LeftMember* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CSODACParty_LeftMember>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CSODACParty.LeftMember)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CSODACParty.LeftMember)
    MergeFrom(*source);
  }
}

void CSODACParty_LeftMember::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CSODACParty.LeftMember)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CSODACParty_Member::Clear() {
// @@protoc_insertion_point(message_clear_start:CSODACParty.Member)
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
        reinterpret_cast<char*>(&team_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(team_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CSODACParty_Member::MergeFrom(const CSODACParty_Member& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CSODACParty.Member)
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
      rights_flags_ = from.rights_flags_;
    }
    if (cached_has_bits & 0x00000008u) {
      is_ready_ = from.is_ready_;
    }
    if (cached_has_bits & 0x00000010u) {
      player_type_ = from.player_type_;
    }
    if (cached_has_bits & 0x00000020u) {
      compatibility_version_ = from.compatibility_version_;
    }
    if (cached_has_bits & 0x00000040u) {
      platform_ = from.platform_;
    }
    if (cached_has_bits & 0x00000080u) {
      team_ = from.team_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CSODACParty_Member::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CSODACParty.Member)
  GOOGLE_DCHECK_NE(&from, this);
  const CSODACParty_Member* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CSODACParty_Member>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CSODACParty.Member)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CSODACParty.Member)
    MergeFrom(*source);
  }
}

void CSODACParty_Member::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CSODACParty.Member)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CSODACParty_TeamInfo::Clear() {
// @@protoc_insertion_point(message_clear_start:CSODACParty.TeamInfo)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  account_ids_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!team_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*team_name_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 254u) {
    ::memset(&first_played_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&mmr_level_score_) -
        reinterpret_cast<char*>(&first_played_)) + sizeof(mmr_level_score_));
  }
  if (cached_has_bits & 1792u) {
    ::memset(&flags_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&games_to_unlock_rename_) -
        reinterpret_cast<char*>(&flags_)) + sizeof(games_to_unlock_rename_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CSODACParty_TeamInfo::MergeFrom(const CSODACParty_TeamInfo& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CSODACParty.TeamInfo)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  account_ids_.MergeFrom(from.account_ids_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_team_name();
      team_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.team_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      first_played_ = from.first_played_;
    }
    if (cached_has_bits & 0x00000004u) {
      games_played_ = from.games_played_;
    }
    if (cached_has_bits & 0x00000008u) {
      num_first_place_ = from.num_first_place_;
    }
    if (cached_has_bits & 0x00000010u) {
      num_top_three_ = from.num_top_three_;
    }
    if (cached_has_bits & 0x00000020u) {
      mmr_level_ = from.mmr_level_;
    }
    if (cached_has_bits & 0x00000040u) {
      mmr_level_progress_ = from.mmr_level_progress_;
    }
    if (cached_has_bits & 0x00000080u) {
      mmr_level_score_ = from.mmr_level_score_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 1792u) {
    if (cached_has_bits & 0x00000100u) {
      flags_ = from.flags_;
    }
    if (cached_has_bits & 0x00000200u) {
      leaderboard_place_ = from.leaderboard_place_;
    }
    if (cached_has_bits & 0x00000400u) {
      games_to_unlock_rename_ = from.games_to_unlock_rename_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CSODACParty_TeamInfo::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CSODACParty.TeamInfo)
  GOOGLE_DCHECK_NE(&from, this);
  const CSODACParty_TeamInfo* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CSODACParty_TeamInfo>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CSODACParty.TeamInfo)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CSODACParty.TeamInfo)
    MergeFrom(*source);
  }
}

void CSODACParty_TeamInfo::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CSODACParty.TeamInfo)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CSOGameAccountClient::Clear() {
// @@protoc_insertion_point(message_clear_start:CSOGameAccountClient)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 255u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&mm_ban_time_stamp_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(mm_ban_time_stamp_));
  }
  if (cached_has_bits & 65280u) {
    ::memset(&mm_ban_reason_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&turbo_mmr_level_score_) -
        reinterpret_cast<char*>(&mm_ban_reason_)) + sizeof(turbo_mmr_level_score_));
  }
  if (cached_has_bits & 458752u) {
    ::memset(&wins_1st_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&wins_3rd_) -
        reinterpret_cast<char*>(&wins_1st_)) + sizeof(wins_3rd_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CSOGameAccountClient::MergeFrom(const CSOGameAccountClient& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CSOGameAccountClient)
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
      mmr_level_ = from.mmr_level_;
    }
    if (cached_has_bits & 0x00000004u) {
      flags_ = from.flags_;
    }
    if (cached_has_bits & 0x00000008u) {
      mmr_leaderboard_ = from.mmr_leaderboard_;
    }
    if (cached_has_bits & 0x00000010u) {
      unlock_ranked_progress_ = from.unlock_ranked_progress_;
    }
    if (cached_has_bits & 0x00000020u) {
      mmr_level_partial_progress_ = from.mmr_level_partial_progress_;
    }
    if (cached_has_bits & 0x00000040u) {
      mmr_level_score_ = from.mmr_level_score_;
    }
    if (cached_has_bits & 0x00000080u) {
      mm_ban_time_stamp_ = from.mm_ban_time_stamp_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 65280u) {
    if (cached_has_bits & 0x00000100u) {
      mm_ban_reason_ = from.mm_ban_reason_;
    }
    if (cached_has_bits & 0x00000200u) {
      mm_ranked_ban_time_stamp_ = from.mm_ranked_ban_time_stamp_;
    }
    if (cached_has_bits & 0x00000400u) {
      mm_ranked_ban_reason_ = from.mm_ranked_ban_reason_;
    }
    if (cached_has_bits & 0x00000800u) {
      credits_ = from.credits_;
    }
    if (cached_has_bits & 0x00001000u) {
      turbo_mmr_level_ = from.turbo_mmr_level_;
    }
    if (cached_has_bits & 0x00002000u) {
      turbo_mmr_leaderboard_ = from.turbo_mmr_leaderboard_;
    }
    if (cached_has_bits & 0x00004000u) {
      turbo_mmr_level_partial_progress_ = from.turbo_mmr_level_partial_progress_;
    }
    if (cached_has_bits & 0x00008000u) {
      turbo_mmr_level_score_ = from.turbo_mmr_level_score_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 458752u) {
    if (cached_has_bits & 0x00010000u) {
      wins_1st_ = from.wins_1st_;
    }
    if (cached_has_bits & 0x00020000u) {
      wins_2nd_ = from.wins_2nd_;
    }
    if (cached_has_bits & 0x00040000u) {
      wins_3rd_ = from.wins_3rd_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CSOGameAccountClient::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CSOGameAccountClient)
  GOOGLE_DCHECK_NE(&from, this);
  const CSOGameAccountClient* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CSOGameAccountClient>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CSOGameAccountClient)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CSOGameAccountClient)
    MergeFrom(*source);
  }
}

void CSOGameAccountClient::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CSOGameAccountClient)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CServerLobbyData_PlayerInfo::Clear() {
// @@protoc_insertion_point(message_clear_start:CServerLobbyData_PlayerInfo)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  loadout_.Clear();
  events_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&global_leaderboard_rank_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(global_leaderboard_rank_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CServerLobbyData_PlayerInfo::MergeFrom(const CServerLobbyData_PlayerInfo& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CServerLobbyData_PlayerInfo)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  loadout_.MergeFrom(from.loadout_);
  events_.MergeFrom(from.events_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      mmr_level_ = from.mmr_level_;
    }
    if (cached_has_bits & 0x00000004u) {
      global_leaderboard_rank_ = from.global_leaderboard_rank_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CServerLobbyData_PlayerInfo::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CServerLobbyData_PlayerInfo)
  GOOGLE_DCHECK_NE(&from, this);
  const CServerLobbyData_PlayerInfo* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CServerLobbyData_PlayerInfo>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CServerLobbyData_PlayerInfo)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CServerLobbyData_PlayerInfo)
    MergeFrom(*source);
  }
}

void CServerLobbyData_PlayerInfo::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CServerLobbyData_PlayerInfo)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CServerLobbyData_PlayerInfo_Challenge::Clear() {
// @@protoc_insertion_point(message_clear_start:CServerLobbyData_PlayerInfo.Challenge)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 63u) {
    ::memset(&challenge_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&claimed_) -
        reinterpret_cast<char*>(&challenge_id_)) + sizeof(claimed_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CServerLobbyData_PlayerInfo_Challenge::MergeFrom(const CServerLobbyData_PlayerInfo_Challenge& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CServerLobbyData_PlayerInfo.Challenge)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 63u) {
    if (cached_has_bits & 0x00000001u) {
      challenge_id_ = from.challenge_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      progress_ = from.progress_;
    }
    if (cached_has_bits & 0x00000004u) {
      sequence_id_ = from.sequence_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      slot_id_ = from.slot_id_;
    }
    if (cached_has_bits & 0x00000010u) {
      config_id_ = from.config_id_;
    }
    if (cached_has_bits & 0x00000020u) {
      claimed_ = from.claimed_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CServerLobbyData_PlayerInfo_Challenge::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CServerLobbyData_PlayerInfo.Challenge)
  GOOGLE_DCHECK_NE(&from, this);
  const CServerLobbyData_PlayerInfo_Challenge* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CServerLobbyData_PlayerInfo_Challenge>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CServerLobbyData_PlayerInfo.Challenge)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CServerLobbyData_PlayerInfo.Challenge)
    MergeFrom(*source);
  }
}

void CServerLobbyData_PlayerInfo_Challenge::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CServerLobbyData_PlayerInfo.Challenge)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CServerLobbyData_PlayerInfo_Currency::Clear() {
// @@protoc_insertion_point(message_clear_start:CServerLobbyData_PlayerInfo.Currency)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&currency_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&amount_) -
        reinterpret_cast<char*>(&currency_id_)) + sizeof(amount_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CServerLobbyData_PlayerInfo_Currency::MergeFrom(const CServerLobbyData_PlayerInfo_Currency& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CServerLobbyData_PlayerInfo.Currency)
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
      amount_ = from.amount_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CServerLobbyData_PlayerInfo_Currency::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CServerLobbyData_PlayerInfo.Currency)
  GOOGLE_DCHECK_NE(&from, this);
  const CServerLobbyData_PlayerInfo_Currency* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CServerLobbyData_PlayerInfo_Currency>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CServerLobbyData_PlayerInfo.Currency)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CServerLobbyData_PlayerInfo.Currency)
    MergeFrom(*source);
  }
}

void CServerLobbyData_PlayerInfo_Currency::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CServerLobbyData_PlayerInfo.Currency)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CServerLobbyData_PlayerInfo_Event::Clear() {
// @@protoc_insertion_point(message_clear_start:CServerLobbyData_PlayerInfo.Event)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  challenges_.Clear();
  currencies_.Clear();
  virtual_items_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&event_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&event_owned_) -
        reinterpret_cast<char*>(&event_id_)) + sizeof(event_owned_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CServerLobbyData_PlayerInfo_Event::MergeFrom(const CServerLobbyData_PlayerInfo_Event& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CServerLobbyData_PlayerInfo.Event)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  challenges_.MergeFrom(from.challenges_);
  currencies_.MergeFrom(from.currencies_);
  virtual_items_.MergeFrom(from.virtual_items_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      event_id_ = from.event_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      event_owned_ = from.event_owned_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CServerLobbyData_PlayerInfo_Event::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CServerLobbyData_PlayerInfo.Event)
  GOOGLE_DCHECK_NE(&from, this);
  const CServerLobbyData_PlayerInfo_Event* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CServerLobbyData_PlayerInfo_Event>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CServerLobbyData_PlayerInfo.Event)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CServerLobbyData_PlayerInfo.Event)
    MergeFrom(*source);
  }
}

void CServerLobbyData_PlayerInfo_Event::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CServerLobbyData_PlayerInfo.Event)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CServerLobbyData_PlayerInfo_LoadoutSlot::Clear() {
// @@protoc_insertion_point(message_clear_start:CServerLobbyData_PlayerInfo.LoadoutSlot)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&loadout_slot_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&loadout_sub_slot_) -
        reinterpret_cast<char*>(&loadout_slot_)) + sizeof(loadout_sub_slot_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CServerLobbyData_PlayerInfo_LoadoutSlot::MergeFrom(const CServerLobbyData_PlayerInfo_LoadoutSlot& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CServerLobbyData_PlayerInfo.LoadoutSlot)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      loadout_slot_ = from.loadout_slot_;
    }
    if (cached_has_bits & 0x00000002u) {
      def_index_ = from.def_index_;
    }
    if (cached_has_bits & 0x00000004u) {
      loadout_sub_slot_ = from.loadout_sub_slot_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CServerLobbyData_PlayerInfo_LoadoutSlot::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CServerLobbyData_PlayerInfo.LoadoutSlot)
  GOOGLE_DCHECK_NE(&from, this);
  const CServerLobbyData_PlayerInfo_LoadoutSlot* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CServerLobbyData_PlayerInfo_LoadoutSlot>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CServerLobbyData_PlayerInfo.LoadoutSlot)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CServerLobbyData_PlayerInfo.LoadoutSlot)
    MergeFrom(*source);
  }
}

void CServerLobbyData_PlayerInfo_LoadoutSlot::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CServerLobbyData_PlayerInfo.LoadoutSlot)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CServerLobbyData_PlayerInfo_VirtualItem::Clear() {
// @@protoc_insertion_point(message_clear_start:CServerLobbyData_PlayerInfo.VirtualItem)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&def_index_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&equip_sub_slot_) -
        reinterpret_cast<char*>(&def_index_)) + sizeof(equip_sub_slot_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CServerLobbyData_PlayerInfo_VirtualItem::MergeFrom(const CServerLobbyData_PlayerInfo_VirtualItem& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CServerLobbyData_PlayerInfo.VirtualItem)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      def_index_ = from.def_index_;
    }
    if (cached_has_bits & 0x00000002u) {
      equip_slot_ = from.equip_slot_;
    }
    if (cached_has_bits & 0x00000004u) {
      equip_sub_slot_ = from.equip_sub_slot_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CServerLobbyData_PlayerInfo_VirtualItem::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CServerLobbyData_PlayerInfo.VirtualItem)
  GOOGLE_DCHECK_NE(&from, this);
  const CServerLobbyData_PlayerInfo_VirtualItem* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CServerLobbyData_PlayerInfo_VirtualItem>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CServerLobbyData_PlayerInfo.VirtualItem)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CServerLobbyData_PlayerInfo.VirtualItem)
    MergeFrom(*source);
  }
}

void CServerLobbyData_PlayerInfo_VirtualItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CServerLobbyData_PlayerInfo.VirtualItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
