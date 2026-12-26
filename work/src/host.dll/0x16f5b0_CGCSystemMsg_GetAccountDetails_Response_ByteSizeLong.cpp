// src: RTTI CGCSystemMsg_GetAccountDetails_Response (generated protoc 3.5.1, steammessages.proto)
// host.dll 0x16f5b0 FUN_16f5b0: CGCSystemMsg_GetAccountDetails_Response::ByteSizeLong() const
// Build: ./work/toolchain/compile.sh --profile valve --out <obj> <this file> --
//   /Ob3 /d2inlS400 /FI"Z:\...\work\protos\tier0_new.h" /I"Z:\...\work\protos\gen"
// Lever: the shipped compiler inlines CodedOutputStream::VarintSize64 (two portable Log2 copies);
// cl 14.29 /Ob3 only does so when the p2 inline size limit is raised (/d2inlS240.. or /d2inlT250..).
#include "steammessages.pb.h"
#include <google/protobuf/stubs/common.h>
#include <google/protobuf/io/coded_stream.h>
#include <google/protobuf/wire_format_lite_inl.h>
#include <google/protobuf/wire_format.h>
size_t CGCSystemMsg_GetAccountDetails_Response::ByteSizeLong() const {
// @@protoc_insertion_point(message_byte_size_start:CGCSystemMsg_GetAccountDetails_Response)
  size_t total_size = 0;

  if (_internal_metadata_.have_unknown_fields()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        _internal_metadata_.unknown_fields());
  }
  if (_has_bits_[0 / 32] & 255u) {
    // optional string account_name = 2;
    if (has_account_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->account_name());
    }

    // optional string persona_name = 3;
    if (has_persona_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->persona_name());
    }

    // optional string currency = 22;
    if (has_currency()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->currency());
    }

    // optional string txn_country_code = 37;
    if (has_txn_country_code()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->txn_country_code());
    }

    // optional bool is_cyber_cafe = 8;
    if (has_is_cyber_cafe()) {
      total_size += 1 + 1;
    }

    // optional bool is_school_account = 9;
    if (has_is_school_account()) {
      total_size += 1 + 1;
    }

    // optional bool is_limited = 10;
    if (has_is_limited()) {
      total_size += 1 + 1;
    }

    // optional bool is_subscribed = 11;
    if (has_is_subscribed()) {
      total_size += 1 + 1;
    }

  }
  if (_has_bits_[8 / 32] & 65280u) {
    // optional bool is_profile_created = 26;
    if (has_is_profile_created()) {
      total_size += 2 + 1;
    }

    // optional bool is_profile_public = 4;
    if (has_is_profile_public()) {
      total_size += 1 + 1;
    }

    // optional bool is_inventory_public = 5;
    if (has_is_inventory_public()) {
      total_size += 1 + 1;
    }

    // optional bool is_vac_banned = 7;
    if (has_is_vac_banned()) {
      total_size += 1 + 1;
    }

    // optional uint32 package = 12;
    if (has_package()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->package());
    }

    // optional uint32 free_trial_expiration = 14;
    if (has_free_trial_expiration()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->free_trial_expiration());
    }

    // optional bool is_free_trial_account = 13;
    if (has_is_free_trial_account()) {
      total_size += 1 + 1;
    }

    // optional bool is_low_violence = 15;
    if (has_is_low_violence()) {
      total_size += 1 + 1;
    }

  }
  if (_has_bits_[16 / 32] & 16711680u) {
    // optional bool is_account_locked_down = 16;
    if (has_is_account_locked_down()) {
      total_size += 2 + 1;
    }

    // optional bool is_community_banned = 17;
    if (has_is_community_banned()) {
      total_size += 2 + 1;
    }

    // optional uint32 trade_ban_expiration = 19;
    if (has_trade_ban_expiration()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->trade_ban_expiration());
    }

    // optional uint32 accountid = 20;
    if (has_accountid()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->accountid());
    }

    // optional uint32 suspension_end_time = 21;
    if (has_suspension_end_time()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->suspension_end_time());
    }

    // optional uint32 steam_level = 23;
    if (has_steam_level()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->steam_level());
    }

    // optional uint32 friend_count = 24;
    if (has_friend_count()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->friend_count());
    }

    // optional uint32 account_creation_time = 25;
    if (has_account_creation_time()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->account_creation_time());
    }

  }
  if (_has_bits_[24 / 32] & 4278190080u) {
    // optional bool is_trade_banned = 18;
    if (has_is_trade_banned()) {
      total_size += 2 + 1;
    }

    // optional bool is_steamguard_enabled = 27;
    if (has_is_steamguard_enabled()) {
      total_size += 2 + 1;
    }

    // optional bool is_phone_verified = 28;
    if (has_is_phone_verified()) {
      total_size += 2 + 1;
    }

    // optional bool is_two_factor_auth_enabled = 29;
    if (has_is_two_factor_auth_enabled()) {
      total_size += 2 + 1;
    }

    // optional uint32 two_factor_enabled_time = 30;
    if (has_two_factor_enabled_time()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->two_factor_enabled_time());
    }

    // optional uint32 phone_verification_time = 31;
    if (has_phone_verification_time()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->phone_verification_time());
    }

    // optional uint64 phone_id = 33;
    if (has_phone_id()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->phone_id());
    }

    // optional bool is_phone_identifying = 34;
    if (has_is_phone_identifying()) {
      total_size += 2 + 1;
    }

  }
  if (_has_bits_[32 / 32] & 7u) {
    // optional uint32 rt_identity_linked = 35;
    if (has_rt_identity_linked()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->rt_identity_linked());
    }

    // optional uint32 rt_birth_date = 36;
    if (has_rt_birth_date()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->rt_birth_date());
    }

    // optional uint32 eresult_deprecated = 1 [default = 2];
    if (has_eresult_deprecated()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->eresult_deprecated());
    }

  }
  int cached_size = ::google::protobuf::internal::ToCachedSize(total_size);
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = cached_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
