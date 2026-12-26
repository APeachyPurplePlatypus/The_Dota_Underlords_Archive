// src: RTTI (protoc 3.5.1 dac_gcmessages_client.proto MergeFrom/CopyFrom batch 1)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gcmessages_client.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CMsgClientToGCEventChallengeProgressWithCurrencyResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventChallengeProgressWithCurrencyResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEventChallengeProgressWithCurrencyResponse::MergeFrom(const CMsgClientToGCEventChallengeProgressWithCurrencyResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventChallengeProgressWithCurrencyResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCEventChallengeProgressWithCurrencyResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventChallengeProgressWithCurrencyResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventChallengeProgressWithCurrencyResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventChallengeProgressWithCurrencyResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventChallengeProgressWithCurrencyResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventChallengeProgressWithCurrencyResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventChallengeProgressWithCurrencyResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventChallengeProgressWithCurrencyResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEventClaim::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventClaim)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&event_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&starting_value_) -
        reinterpret_cast<char*>(&event_id_)) + sizeof(starting_value_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEventClaim::MergeFrom(const CMsgClientToGCEventClaim& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventClaim)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      event_id_ = from.event_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      claim_id_ = from.claim_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      starting_value_ = from.starting_value_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCEventClaim::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventClaim)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventClaim* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventClaim>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventClaim)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventClaim)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventClaim::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventClaim)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEventClaimResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventClaimResponse)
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

inline void CMsgClientToGCEventClaimResponse::MergeFrom(const CMsgClientToGCEventClaimResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventClaimResponse)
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

void CMsgClientToGCEventClaimResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventClaimResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventClaimResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventClaimResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventClaimResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventClaimResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventClaimResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventClaimResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEventEquipVirtualItems::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventEquipVirtualItems)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  equip_list_.Clear();
  event_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEventEquipVirtualItems::MergeFrom(const CMsgClientToGCEventEquipVirtualItems& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventEquipVirtualItems)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  equip_list_.MergeFrom(from.equip_list_);
  if (from.has_event_id()) {
    set_event_id(from.event_id());
  }
}

void CMsgClientToGCEventEquipVirtualItems::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventEquipVirtualItems)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventEquipVirtualItems* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventEquipVirtualItems>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventEquipVirtualItems)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventEquipVirtualItems)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventEquipVirtualItems::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventEquipVirtualItems)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEventEquipVirtualItemsResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventEquipVirtualItemsResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEventEquipVirtualItemsResponse::MergeFrom(const CMsgClientToGCEventEquipVirtualItemsResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventEquipVirtualItemsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCEventEquipVirtualItemsResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventEquipVirtualItemsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventEquipVirtualItemsResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventEquipVirtualItemsResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventEquipVirtualItemsResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventEquipVirtualItemsResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventEquipVirtualItemsResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventEquipVirtualItemsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEventEquipVirtualItems_Equip::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventEquipVirtualItems.Equip)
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

inline void CMsgClientToGCEventEquipVirtualItems_Equip::MergeFrom(const CMsgClientToGCEventEquipVirtualItems_Equip& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventEquipVirtualItems.Equip)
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

void CMsgClientToGCEventEquipVirtualItems_Equip::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventEquipVirtualItems.Equip)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventEquipVirtualItems_Equip* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventEquipVirtualItems_Equip>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventEquipVirtualItems.Equip)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventEquipVirtualItems.Equip)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventEquipVirtualItems_Equip::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventEquipVirtualItems.Equip)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEventPurchase::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventPurchase)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&event_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&expected_credits_) -
        reinterpret_cast<char*>(&event_id_)) + sizeof(expected_credits_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEventPurchase::MergeFrom(const CMsgClientToGCEventPurchase& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventPurchase)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      event_id_ = from.event_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      expected_credits_ = from.expected_credits_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCEventPurchase::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventPurchase)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventPurchase* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventPurchase>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventPurchase)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventPurchase)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventPurchase::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventPurchase)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEventPurchaseCurrency::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventPurchaseCurrency)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&event_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&starting_balance_) -
        reinterpret_cast<char*>(&event_id_)) + sizeof(starting_balance_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEventPurchaseCurrency::MergeFrom(const CMsgClientToGCEventPurchaseCurrency& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventPurchaseCurrency)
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
      purchase_quantity_ = from.purchase_quantity_;
    }
    if (cached_has_bits & 0x00000004u) {
      expected_cost_ = from.expected_cost_;
    }
    if (cached_has_bits & 0x00000008u) {
      currency_id_ = from.currency_id_;
    }
    if (cached_has_bits & 0x00000010u) {
      starting_balance_ = from.starting_balance_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCEventPurchaseCurrency::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventPurchaseCurrency)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventPurchaseCurrency* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventPurchaseCurrency>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventPurchaseCurrency)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventPurchaseCurrency)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventPurchaseCurrency::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventPurchaseCurrency)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEventPurchaseCurrencyResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventPurchaseCurrencyResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEventPurchaseCurrencyResponse::MergeFrom(const CMsgClientToGCEventPurchaseCurrencyResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventPurchaseCurrencyResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCEventPurchaseCurrencyResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventPurchaseCurrencyResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventPurchaseCurrencyResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventPurchaseCurrencyResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventPurchaseCurrencyResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventPurchaseCurrencyResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventPurchaseCurrencyResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventPurchaseCurrencyResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEventPurchaseResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventPurchaseResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEventPurchaseResponse::MergeFrom(const CMsgClientToGCEventPurchaseResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventPurchaseResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCEventPurchaseResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventPurchaseResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventPurchaseResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventPurchaseResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventPurchaseResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventPurchaseResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventPurchaseResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventPurchaseResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEventRequestInfo::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventRequestInfo)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&event_id_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(event_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEventRequestInfo::MergeFrom(const CMsgClientToGCEventRequestInfo& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventRequestInfo)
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
      event_id_ = from.event_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCEventRequestInfo::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventRequestInfo)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventRequestInfo* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventRequestInfo>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventRequestInfo)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventRequestInfo)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventRequestInfo::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventRequestInfo)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEventRequestInfoSync::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventRequestInfoSync)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&event_id_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(event_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEventRequestInfoSync::MergeFrom(const CMsgClientToGCEventRequestInfoSync& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventRequestInfoSync)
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
      event_id_ = from.event_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCEventRequestInfoSync::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventRequestInfoSync)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventRequestInfoSync* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventRequestInfoSync>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventRequestInfoSync)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventRequestInfoSync)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventRequestInfoSync::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventRequestInfoSync)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEventRequestInfoSyncResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventRequestInfoSyncResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(event_info_ != NULL);
    event_info_->Clear();
  }
  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEventRequestInfoSyncResponse::MergeFrom(const CMsgClientToGCEventRequestInfoSyncResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventRequestInfoSyncResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_event_info()->::CMsgGCToClientEventInfo::MergeFrom(from.event_info());
    }
    if (cached_has_bits & 0x00000002u) {
      result_ = from.result_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCEventRequestInfoSyncResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEventRequestInfoSyncResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEventRequestInfoSyncResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEventRequestInfoSyncResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEventRequestInfoSyncResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEventRequestInfoSyncResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEventRequestInfoSyncResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventRequestInfoSyncResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetDuosRanks::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetDuosRanks)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&sort_order_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(sort_order_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetDuosRanks::MergeFrom(const CMsgClientToGCGetDuosRanks& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetDuosRanks)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      cursor_value_ = from.cursor_value_;
    }
    if (cached_has_bits & 0x00000004u) {
      batch_size_ = from.batch_size_;
    }
    if (cached_has_bits & 0x00000008u) {
      sort_order_ = from.sort_order_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetDuosRanks::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetDuosRanks)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetDuosRanks* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetDuosRanks>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetDuosRanks)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetDuosRanks)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetDuosRanks::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetDuosRanks)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetDuosRanksResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetDuosRanksResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  teams_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&result_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&cursor_value_) -
        reinterpret_cast<char*>(&result_)) + sizeof(cursor_value_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetDuosRanksResponse::MergeFrom(const CMsgClientToGCGetDuosRanksResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetDuosRanksResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  teams_.MergeFrom(from.teams_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      result_ = from.result_;
    }
    if (cached_has_bits & 0x00000002u) {
      cursor_value_ = from.cursor_value_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetDuosRanksResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetDuosRanksResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetDuosRanksResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetDuosRanksResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetDuosRanksResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetDuosRanksResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetDuosRanksResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetDuosRanksResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetDuosRanksResponse_Team::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetDuosRanksResponse.Team)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!team_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*team_name_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 254u) {
    ::memset(&other_account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&mmr_level_progress_) -
        reinterpret_cast<char*>(&other_account_id_)) + sizeof(mmr_level_progress_));
  }
  if (cached_has_bits & 768u) {
    ::memset(&mmr_level_score_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&leaderboard_place_) -
        reinterpret_cast<char*>(&mmr_level_score_)) + sizeof(leaderboard_place_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetDuosRanksResponse_Team::MergeFrom(const CMsgClientToGCGetDuosRanksResponse_Team& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetDuosRanksResponse.Team)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_team_name();
      team_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.team_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      other_account_id_ = from.other_account_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      last_played_ = from.last_played_;
    }
    if (cached_has_bits & 0x00000008u) {
      games_played_ = from.games_played_;
    }
    if (cached_has_bits & 0x00000010u) {
      num_first_place_ = from.num_first_place_;
    }
    if (cached_has_bits & 0x00000020u) {
      num_top_three_ = from.num_top_three_;
    }
    if (cached_has_bits & 0x00000040u) {
      mmr_level_ = from.mmr_level_;
    }
    if (cached_has_bits & 0x00000080u) {
      mmr_level_progress_ = from.mmr_level_progress_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 768u) {
    if (cached_has_bits & 0x00000100u) {
      mmr_level_score_ = from.mmr_level_score_;
    }
    if (cached_has_bits & 0x00000200u) {
      leaderboard_place_ = from.leaderboard_place_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetDuosRanksResponse_Team::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetDuosRanksResponse.Team)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetDuosRanksResponse_Team* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetDuosRanksResponse_Team>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetDuosRanksResponse.Team)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetDuosRanksResponse.Team)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetDuosRanksResponse_Team::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetDuosRanksResponse.Team)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetFriendCodes::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetFriendCodes)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetFriendCodes::MergeFrom(const CMsgClientToGCGetFriendCodes& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetFriendCodes)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgClientToGCGetFriendCodes::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetFriendCodes)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetFriendCodes* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetFriendCodes>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetFriendCodes)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetFriendCodes)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetFriendCodes::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetFriendCodes)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetFriendCodesResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetFriendCodesResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  code_list_.Clear();
  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetFriendCodesResponse::MergeFrom(const CMsgClientToGCGetFriendCodesResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetFriendCodesResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  code_list_.MergeFrom(from.code_list_);
  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCGetFriendCodesResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetFriendCodesResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetFriendCodesResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetFriendCodesResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetFriendCodesResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetFriendCodesResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetFriendCodesResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetFriendCodesResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetFriendCodesResponse_Code::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetFriendCodesResponse.Code)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&friend_code_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&expiry_time_) -
        reinterpret_cast<char*>(&friend_code_)) + sizeof(expiry_time_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetFriendCodesResponse_Code::MergeFrom(const CMsgClientToGCGetFriendCodesResponse_Code& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetFriendCodesResponse.Code)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      friend_code_ = from.friend_code_;
    }
    if (cached_has_bits & 0x00000002u) {
      remaining_uses_ = from.remaining_uses_;
    }
    if (cached_has_bits & 0x00000004u) {
      expiry_time_ = from.expiry_time_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetFriendCodesResponse_Code::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetFriendCodesResponse.Code)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetFriendCodesResponse_Code* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetFriendCodesResponse_Code>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetFriendCodesResponse.Code)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetFriendCodesResponse.Code)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetFriendCodesResponse_Code::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetFriendCodesResponse.Code)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetFriendRanks::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetFriendRanks)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetFriendRanks::MergeFrom(const CMsgClientToGCGetFriendRanks& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetFriendRanks)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgClientToGCGetFriendRanks::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetFriendRanks)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetFriendRanks* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetFriendRanks>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetFriendRanks)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetFriendRanks)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetFriendRanks::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetFriendRanks)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetFriendRanksResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetFriendRanksResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  friends_.Clear();
  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetFriendRanksResponse::MergeFrom(const CMsgClientToGCGetFriendRanksResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetFriendRanksResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  friends_.MergeFrom(from.friends_);
  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCGetFriendRanksResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetFriendRanksResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetFriendRanksResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetFriendRanksResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetFriendRanksResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetFriendRanksResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetFriendRanksResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetFriendRanksResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetFriendRanksResponse_FriendRank::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetFriendRanksResponse.FriendRank)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&turbo_mmr_level_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(turbo_mmr_level_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetFriendRanksResponse_FriendRank::MergeFrom(const CMsgClientToGCGetFriendRanksResponse_FriendRank& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetFriendRanksResponse.FriendRank)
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
      mmr_level_ = from.mmr_level_;
    }
    if (cached_has_bits & 0x00000004u) {
      turbo_mmr_level_ = from.turbo_mmr_level_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetFriendRanksResponse_FriendRank::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetFriendRanksResponse.FriendRank)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetFriendRanksResponse_FriendRank* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetFriendRanksResponse_FriendRank>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetFriendRanksResponse.FriendRank)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetFriendRanksResponse.FriendRank)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetFriendRanksResponse_FriendRank::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetFriendRanksResponse.FriendRank)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetMatchHistory::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetMatchHistory)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&match_id_cursor_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(match_id_cursor_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetMatchHistory::MergeFrom(const CMsgClientToGCGetMatchHistory& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetMatchHistory)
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
      request_rows_ = from.request_rows_;
    }
    if (cached_has_bits & 0x00000004u) {
      match_id_cursor_ = from.match_id_cursor_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetMatchHistory::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetMatchHistory)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetMatchHistory* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetMatchHistory>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetMatchHistory)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetMatchHistory)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetMatchHistory::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetMatchHistory)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetMatchHistoryResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetMatchHistoryResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  matches_.Clear();
  match_stats_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&match_id_cursor_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&result_) -
        reinterpret_cast<char*>(&match_id_cursor_)) + sizeof(result_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetMatchHistoryResponse::MergeFrom(const CMsgClientToGCGetMatchHistoryResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetMatchHistoryResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  matches_.MergeFrom(from.matches_);
  match_stats_.MergeFrom(from.match_stats_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      match_id_cursor_ = from.match_id_cursor_;
    }
    if (cached_has_bits & 0x00000002u) {
      result_ = from.result_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetMatchHistoryResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetMatchHistoryResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetMatchHistoryResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetMatchHistoryResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetMatchHistoryResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetMatchHistoryResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetMatchHistoryResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetMatchHistoryResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetMatchHistoryResponse_Match::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetMatchHistoryResponse.Match)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 255u) {
    ::memset(&match_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&match_mode_) -
        reinterpret_cast<char*>(&match_id_)) + sizeof(match_mode_));
  }
  if (cached_has_bits & 16128u) {
    ::memset(&game_mode_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&match_salt_) -
        reinterpret_cast<char*>(&game_mode_)) + sizeof(match_salt_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetMatchHistoryResponse_Match::MergeFrom(const CMsgClientToGCGetMatchHistoryResponse_Match& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetMatchHistoryResponse.Match)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      match_id_ = from.match_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      start_time_ = from.start_time_;
    }
    if (cached_has_bits & 0x00000004u) {
      elimination_place_ = from.elimination_place_;
    }
    if (cached_has_bits & 0x00000008u) {
      elimination_time_ = from.elimination_time_;
    }
    if (cached_has_bits & 0x00000010u) {
      elimination_round_ = from.elimination_round_;
    }
    if (cached_has_bits & 0x00000020u) {
      platform_ = from.platform_;
    }
    if (cached_has_bits & 0x00000040u) {
      underlord_id_ = from.underlord_id_;
    }
    if (cached_has_bits & 0x00000080u) {
      match_mode_ = from.match_mode_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 16128u) {
    if (cached_has_bits & 0x00000100u) {
      game_mode_ = from.game_mode_;
    }
    if (cached_has_bits & 0x00000200u) {
      match_length_ = from.match_length_;
    }
    if (cached_has_bits & 0x00000400u) {
      match_rounds_ = from.match_rounds_;
    }
    if (cached_has_bits & 0x00000800u) {
      event_id_ = from.event_id_;
    }
    if (cached_has_bits & 0x00001000u) {
      duos_partner_ = from.duos_partner_;
    }
    if (cached_has_bits & 0x00002000u) {
      match_salt_ = from.match_salt_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetMatchHistoryResponse_Match::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetMatchHistoryResponse.Match)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetMatchHistoryResponse_Match* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetMatchHistoryResponse_Match>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetMatchHistoryResponse.Match)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetMatchHistoryResponse.Match)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetMatchHistoryResponse_Match::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetMatchHistoryResponse.Match)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
