// src: RTTI CSOGameAccountClient (generated protoc 3.5.1, dac_gcmessages_common.proto)
// host.dll 0xb9e90 FUN_b9e90: CSOGameAccountClient::ByteSizeLong() const
// Build: ./work/toolchain/compile.sh --profile valve --out <obj> <this file> --
//   /Ob3 /d2inlS400 /FI"Z:\...\work\protos\tier0_new.h" /I"Z:\...\work\protos\gen"
// The shipped cl inlines CodedOutputStream::VarintSize64 here; stock 14.29 /Ob3 needs the p2 inline size limit raised.
#include "dac_gcmessages_common.pb.h"
#include <google/protobuf/stubs/common.h>
#include <google/protobuf/io/coded_stream.h>
#include <google/protobuf/wire_format_lite_inl.h>
#include <google/protobuf/wire_format.h>
size_t CSOGameAccountClient::ByteSizeLong() const {
// @@protoc_insertion_point(message_byte_size_start:CSOGameAccountClient)
  size_t total_size = 0;

  if (_internal_metadata_.have_unknown_fields()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        _internal_metadata_.unknown_fields());
  }
  if (_has_bits_[0 / 32] & 255u) {
    // optional uint32 account_id = 1;
    if (has_account_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->account_id());
    }

    // optional uint32 mmr_level = 2;
    if (has_mmr_level()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->mmr_level());
    }

    // optional uint64 flags = 4;
    if (has_flags()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->flags());
    }

    // optional uint32 mmr_leaderboard = 3;
    if (has_mmr_leaderboard()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->mmr_leaderboard());
    }

    // optional uint32 unlock_ranked_progress = 5;
    if (has_unlock_ranked_progress()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->unlock_ranked_progress());
    }

    // optional float mmr_level_partial_progress = 6;
    if (has_mmr_level_partial_progress()) {
      total_size += 1 + 4;
    }

    // optional uint32 mmr_level_score = 8;
    if (has_mmr_level_score()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->mmr_level_score());
    }

    // optional uint32 mm_ban_time_stamp = 9;
    if (has_mm_ban_time_stamp()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->mm_ban_time_stamp());
    }

  }
  if (_has_bits_[8 / 32] & 65280u) {
    // optional uint32 mm_ban_reason = 10;
    if (has_mm_ban_reason()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->mm_ban_reason());
    }

    // optional uint32 mm_ranked_ban_time_stamp = 11;
    if (has_mm_ranked_ban_time_stamp()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->mm_ranked_ban_time_stamp());
    }

    // optional uint32 mm_ranked_ban_reason = 12;
    if (has_mm_ranked_ban_reason()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->mm_ranked_ban_reason());
    }

    // optional uint32 credits = 13;
    if (has_credits()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->credits());
    }

    // optional uint32 turbo_mmr_level = 14;
    if (has_turbo_mmr_level()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->turbo_mmr_level());
    }

    // optional uint32 turbo_mmr_leaderboard = 15;
    if (has_turbo_mmr_leaderboard()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->turbo_mmr_leaderboard());
    }

    // optional float turbo_mmr_level_partial_progress = 16;
    if (has_turbo_mmr_level_partial_progress()) {
      total_size += 2 + 4;
    }

    // optional uint32 turbo_mmr_level_score = 17;
    if (has_turbo_mmr_level_score()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->turbo_mmr_level_score());
    }

  }
  if (_has_bits_[16 / 32] & 458752u) {
    // optional uint32 wins_1st = 18;
    if (has_wins_1st()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->wins_1st());
    }

    // optional uint32 wins_2nd = 19;
    if (has_wins_2nd()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->wins_2nd());
    }

    // optional uint32 wins_3rd = 20;
    if (has_wins_3rd()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->wins_3rd());
    }

  }
  int cached_size = ::google::protobuf::internal::ToCachedSize(total_size);
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = cached_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
