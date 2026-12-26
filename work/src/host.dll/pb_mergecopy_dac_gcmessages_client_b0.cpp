// src: RTTI (protoc 3.5.1 dac_gcmessages_client.proto MergeFrom/CopyFrom batch 0)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gcmessages_client.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CMsgClientToGCAckSupportCredits::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCAckSupportCredits)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCAckSupportCredits::MergeFrom(const CMsgClientToGCAckSupportCredits& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCAckSupportCredits)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_item_id()) {
    set_item_id(from.item_id());
  }
}

void CMsgClientToGCAckSupportCredits::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCAckSupportCredits)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCAckSupportCredits* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCAckSupportCredits>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCAckSupportCredits)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCAckSupportCredits)
    MergeFrom(*source);
  }
}

void CMsgClientToGCAckSupportCredits::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCAckSupportCredits)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCAckSupportCreditsResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCAckSupportCreditsResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCAckSupportCreditsResponse::MergeFrom(const CMsgClientToGCAckSupportCreditsResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCAckSupportCreditsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCAckSupportCreditsResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCAckSupportCreditsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCAckSupportCreditsResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCAckSupportCreditsResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCAckSupportCreditsResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCAckSupportCreditsResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCAckSupportCreditsResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCAckSupportCreditsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCAssociateDevice::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCAssociateDevice)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&device_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&salt_) -
        reinterpret_cast<char*>(&device_id_)) + sizeof(salt_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCAssociateDevice::MergeFrom(const CMsgClientToGCAssociateDevice& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCAssociateDevice)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      device_id_ = from.device_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      platform_ = from.platform_;
    }
    if (cached_has_bits & 0x00000004u) {
      salt_ = from.salt_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCAssociateDevice::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCAssociateDevice)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCAssociateDevice* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCAssociateDevice>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCAssociateDevice)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCAssociateDevice)
    MergeFrom(*source);
  }
}

void CMsgClientToGCAssociateDevice::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCAssociateDevice)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCAssociateDeviceResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCAssociateDeviceResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCAssociateDeviceResponse::MergeFrom(const CMsgClientToGCAssociateDeviceResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCAssociateDeviceResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCAssociateDeviceResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCAssociateDeviceResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCAssociateDeviceResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCAssociateDeviceResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCAssociateDeviceResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCAssociateDeviceResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCAssociateDeviceResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCAssociateDeviceResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCCanPurchaseItem::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCanPurchaseItem)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 255u) {
    ::memset(&def_index_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&ignore_reservations_) -
        reinterpret_cast<char*>(&def_index_)) + sizeof(ignore_reservations_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCCanPurchaseItem::MergeFrom(const CMsgClientToGCCanPurchaseItem& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCCanPurchaseItem)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      def_index_ = from.def_index_;
    }
    if (cached_has_bits & 0x00000002u) {
      client_version_ = from.client_version_;
    }
    if (cached_has_bits & 0x00000004u) {
      store_id_ = from.store_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      quantity_ = from.quantity_;
    }
    if (cached_has_bits & 0x00000010u) {
      device_id_ = from.device_id_;
    }
    if (cached_has_bits & 0x00000020u) {
      platform_ = from.platform_;
    }
    if (cached_has_bits & 0x00000040u) {
      create_reservation_ = from.create_reservation_;
    }
    if (cached_has_bits & 0x00000080u) {
      ignore_reservations_ = from.ignore_reservations_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCCanPurchaseItem::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCCanPurchaseItem)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCCanPurchaseItem* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCCanPurchaseItem>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCCanPurchaseItem)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCCanPurchaseItem)
    MergeFrom(*source);
  }
}

void CMsgClientToGCCanPurchaseItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCanPurchaseItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCCanPurchaseItemResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCanPurchaseItemResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  reservations_.Clear();
  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCCanPurchaseItemResponse::MergeFrom(const CMsgClientToGCCanPurchaseItemResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCCanPurchaseItemResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  reservations_.MergeFrom(from.reservations_);
  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCCanPurchaseItemResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCCanPurchaseItemResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCCanPurchaseItemResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCCanPurchaseItemResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCCanPurchaseItemResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCCanPurchaseItemResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCCanPurchaseItemResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCanPurchaseItemResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCCanPurchaseItemResponse_Reservation::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCanPurchaseItemResponse.Reservation)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&store_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&time_stamp_) -
        reinterpret_cast<char*>(&store_id_)) + sizeof(time_stamp_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCCanPurchaseItemResponse_Reservation::MergeFrom(const CMsgClientToGCCanPurchaseItemResponse_Reservation& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCCanPurchaseItemResponse.Reservation)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      store_id_ = from.store_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      quantity_ = from.quantity_;
    }
    if (cached_has_bits & 0x00000004u) {
      device_id_ = from.device_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      time_stamp_ = from.time_stamp_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCCanPurchaseItemResponse_Reservation::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCCanPurchaseItemResponse.Reservation)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCCanPurchaseItemResponse_Reservation* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCCanPurchaseItemResponse_Reservation>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCCanPurchaseItemResponse.Reservation)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCCanPurchaseItemResponse.Reservation)
    MergeFrom(*source);
  }
}

void CMsgClientToGCCanPurchaseItemResponse_Reservation::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCanPurchaseItemResponse.Reservation)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCCheckFriendCode::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCheckFriendCode)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  friend_code_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCCheckFriendCode::MergeFrom(const CMsgClientToGCCheckFriendCode& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCCheckFriendCode)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_friend_code()) {
    set_friend_code(from.friend_code());
  }
}

void CMsgClientToGCCheckFriendCode::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCCheckFriendCode)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCCheckFriendCode* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCCheckFriendCode>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCCheckFriendCode)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCCheckFriendCode)
    MergeFrom(*source);
  }
}

void CMsgClientToGCCheckFriendCode::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCheckFriendCode)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCCheckFriendCodeResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCheckFriendCodeResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&result_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&account_id_) -
        reinterpret_cast<char*>(&result_)) + sizeof(account_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCCheckFriendCodeResponse::MergeFrom(const CMsgClientToGCCheckFriendCodeResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCCheckFriendCodeResponse)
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
      account_id_ = from.account_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCCheckFriendCodeResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCCheckFriendCodeResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCCheckFriendCodeResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCCheckFriendCodeResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCCheckFriendCodeResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCCheckFriendCodeResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCCheckFriendCodeResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCheckFriendCodeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCClaimChallengeReward::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCClaimChallengeReward)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&event_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&starting_claimed_) -
        reinterpret_cast<char*>(&event_id_)) + sizeof(starting_claimed_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCClaimChallengeReward::MergeFrom(const CMsgClientToGCClaimChallengeReward& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCClaimChallengeReward)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      event_id_ = from.event_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      slot_id_ = from.slot_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      sequence_id_ = from.sequence_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      starting_claimed_ = from.starting_claimed_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCClaimChallengeReward::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCClaimChallengeReward)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCClaimChallengeReward* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCClaimChallengeReward>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCClaimChallengeReward)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCClaimChallengeReward)
    MergeFrom(*source);
  }
}

void CMsgClientToGCClaimChallengeReward::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCClaimChallengeReward)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCClaimChallengeRewardResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCClaimChallengeRewardResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(rewards_ != NULL);
    rewards_->Clear();
  }
  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCClaimChallengeRewardResponse::MergeFrom(const CMsgClientToGCClaimChallengeRewardResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCClaimChallengeRewardResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_rewards()->::CMsgEventClaimRewards::MergeFrom(from.rewards());
    }
    if (cached_has_bits & 0x00000002u) {
      result_ = from.result_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCClaimChallengeRewardResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCClaimChallengeRewardResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCClaimChallengeRewardResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCClaimChallengeRewardResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCClaimChallengeRewardResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCClaimChallengeRewardResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCClaimChallengeRewardResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCClaimChallengeRewardResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCClearPurchaseReserve::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCClearPurchaseReserve)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&def_index_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&device_id_) -
        reinterpret_cast<char*>(&def_index_)) + sizeof(device_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCClearPurchaseReserve::MergeFrom(const CMsgClientToGCClearPurchaseReserve& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCClearPurchaseReserve)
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
      store_id_ = from.store_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      device_id_ = from.device_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCClearPurchaseReserve::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCClearPurchaseReserve)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCClearPurchaseReserve* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCClearPurchaseReserve>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCClearPurchaseReserve)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCClearPurchaseReserve)
    MergeFrom(*source);
  }
}

void CMsgClientToGCClearPurchaseReserve::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCClearPurchaseReserve)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCClearPurchaseReserveResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCClearPurchaseReserveResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCClearPurchaseReserveResponse::MergeFrom(const CMsgClientToGCClearPurchaseReserveResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCClearPurchaseReserveResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCClearPurchaseReserveResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCClearPurchaseReserveResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCClearPurchaseReserveResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCClearPurchaseReserveResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCClearPurchaseReserveResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCClearPurchaseReserveResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCClearPurchaseReserveResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCClearPurchaseReserveResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCCreateFriendCode::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCreateFriendCode)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCCreateFriendCode::MergeFrom(const CMsgClientToGCCreateFriendCode& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCCreateFriendCode)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgClientToGCCreateFriendCode::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCCreateFriendCode)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCCreateFriendCode* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCCreateFriendCode>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCCreateFriendCode)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCCreateFriendCode)
    MergeFrom(*source);
  }
}

void CMsgClientToGCCreateFriendCode::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateFriendCode)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCCreateFriendCodeResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCreateFriendCodeResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(code_ != NULL);
    code_->Clear();
  }
  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCCreateFriendCodeResponse::MergeFrom(const CMsgClientToGCCreateFriendCodeResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCCreateFriendCodeResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_code()->::CMsgClientToGCGetFriendCodesResponse_Code::MergeFrom(from.code());
    }
    if (cached_has_bits & 0x00000002u) {
      result_ = from.result_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCCreateFriendCodeResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCCreateFriendCodeResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCCreateFriendCodeResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCCreateFriendCodeResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCCreateFriendCodeResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCCreateFriendCodeResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCCreateFriendCodeResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateFriendCodeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCDevEventOperation::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCDevEventOperation)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 63u) {
    ::memset(&operation_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&uint_val2_) -
        reinterpret_cast<char*>(&operation_)) + sizeof(uint_val2_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCDevEventOperation::MergeFrom(const CMsgClientToGCDevEventOperation& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCDevEventOperation)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 63u) {
    if (cached_has_bits & 0x00000001u) {
      operation_ = from.operation_;
    }
    if (cached_has_bits & 0x00000002u) {
      event_id_ = from.event_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      id_ = from.id_;
    }
    if (cached_has_bits & 0x00000008u) {
      amount_ = from.amount_;
    }
    if (cached_has_bits & 0x00000010u) {
      uint_val1_ = from.uint_val1_;
    }
    if (cached_has_bits & 0x00000020u) {
      uint_val2_ = from.uint_val2_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCDevEventOperation::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCDevEventOperation)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCDevEventOperation* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCDevEventOperation>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCDevEventOperation)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCDevEventOperation)
    MergeFrom(*source);
  }
}

void CMsgClientToGCDevEventOperation::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCDevEventOperation)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCDevEventOperationResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCDevEventOperationResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCDevEventOperationResponse::MergeFrom(const CMsgClientToGCDevEventOperationResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCDevEventOperationResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgClientToGCDevEventOperationResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCDevEventOperationResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCDevEventOperationResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCDevEventOperationResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCDevEventOperationResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCDevEventOperationResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCDevEventOperationResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCDevEventOperationResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCDevForceMatchFormation::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCDevForceMatchFormation)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCDevForceMatchFormation::MergeFrom(const CMsgClientToGCDevForceMatchFormation& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCDevForceMatchFormation)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgClientToGCDevForceMatchFormation::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCDevForceMatchFormation)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCDevForceMatchFormation* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCDevForceMatchFormation>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCDevForceMatchFormation)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCDevForceMatchFormation)
    MergeFrom(*source);
  }
}

void CMsgClientToGCDevForceMatchFormation::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCDevForceMatchFormation)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCDevOperation::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCDevOperation)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!str_value_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*str_value_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&uint_value_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&op_) -
        reinterpret_cast<char*>(&uint_value_)) + sizeof(op_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCDevOperation::MergeFrom(const CMsgClientToGCDevOperation& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCDevOperation)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_str_value();
      str_value_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.str_value_);
    }
    if (cached_has_bits & 0x00000002u) {
      uint_value_ = from.uint_value_;
    }
    if (cached_has_bits & 0x00000004u) {
      uint_value_2_ = from.uint_value_2_;
    }
    if (cached_has_bits & 0x00000008u) {
      op_ = from.op_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCDevOperation::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCDevOperation)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCDevOperation* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCDevOperation>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCDevOperation)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCDevOperation)
    MergeFrom(*source);
  }
}

void CMsgClientToGCDevOperation::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCDevOperation)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCDevOperationResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCDevOperationResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCDevOperationResponse::MergeFrom(const CMsgClientToGCDevOperationResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCDevOperationResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgClientToGCDevOperationResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCDevOperationResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCDevOperationResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCDevOperationResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCDevOperationResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCDevOperationResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCDevOperationResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCDevOperationResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEquipLoadout::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEquipLoadout)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  loadout_slot_.Clear();
  item_id_.Clear();
  loadout_sub_slot_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEquipLoadout::MergeFrom(const CMsgClientToGCEquipLoadout& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEquipLoadout)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  loadout_slot_.MergeFrom(from.loadout_slot_);
  item_id_.MergeFrom(from.item_id_);
  loadout_sub_slot_.MergeFrom(from.loadout_sub_slot_);
}

void CMsgClientToGCEquipLoadout::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEquipLoadout)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEquipLoadout* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEquipLoadout>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEquipLoadout)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEquipLoadout)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEquipLoadout::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEquipLoadout)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEquipLoadoutResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEquipLoadoutResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEquipLoadoutResponse::MergeFrom(const CMsgClientToGCEquipLoadoutResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEquipLoadoutResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCEquipLoadoutResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEquipLoadoutResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEquipLoadoutResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEquipLoadoutResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEquipLoadoutResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEquipLoadoutResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEquipLoadoutResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEquipLoadoutResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEventChallengeProgress::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventChallengeProgress)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&event_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&audit_data_) -
        reinterpret_cast<char*>(&event_id_)) + sizeof(audit_data_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEventChallengeProgress::MergeFrom(const CMsgClientToGCEventChallengeProgress& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventChallengeProgress)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      event_id_ = from.event_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      slot_id_ = from.slot_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      sequence_id_ = from.sequence_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      progress_ = from.progress_;
    }
    if (cached_has_bits & 0x00000010u) {
      audit_data_ = from.audit_data_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCEventChallengeProgress::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventChallengeProgress)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventChallengeProgress* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventChallengeProgress>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventChallengeProgress)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventChallengeProgress)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventChallengeProgress::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventChallengeProgress)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEventChallengeProgressResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventChallengeProgressResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEventChallengeProgressResponse::MergeFrom(const CMsgClientToGCEventChallengeProgressResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventChallengeProgressResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCEventChallengeProgressResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventChallengeProgressResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventChallengeProgressResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventChallengeProgressResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventChallengeProgressResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventChallengeProgressResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventChallengeProgressResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventChallengeProgressResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEventChallengeProgressWithCurrency::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventChallengeProgressWithCurrency)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 127u) {
    ::memset(&event_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&audit_data_) -
        reinterpret_cast<char*>(&event_id_)) + sizeof(audit_data_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEventChallengeProgressWithCurrency::MergeFrom(const CMsgClientToGCEventChallengeProgressWithCurrency& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventChallengeProgressWithCurrency)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 127u) {
    if (cached_has_bits & 0x00000001u) {
      event_id_ = from.event_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      slot_id_ = from.slot_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      sequence_id_ = from.sequence_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      progress_ = from.progress_;
    }
    if (cached_has_bits & 0x00000010u) {
      currency_id_ = from.currency_id_;
    }
    if (cached_has_bits & 0x00000020u) {
      starting_balance_ = from.starting_balance_;
    }
    if (cached_has_bits & 0x00000040u) {
      audit_data_ = from.audit_data_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCEventChallengeProgressWithCurrency::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventChallengeProgressWithCurrency)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventChallengeProgressWithCurrency* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventChallengeProgressWithCurrency>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventChallengeProgressWithCurrency)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventChallengeProgressWithCurrency)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventChallengeProgressWithCurrency::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventChallengeProgressWithCurrency)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
