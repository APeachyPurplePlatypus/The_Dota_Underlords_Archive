// src: RTTI (protoc 3.5.1 econ_gcmessages.proto CopyFrom with out-of-line typed MergeFrom)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/econ_gcmessages.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CMsgGCToGCSelfPing::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCSelfPing)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  sample_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToGCSelfPing::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCSelfPing)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCSelfPing* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCSelfPing>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCSelfPing)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCSelfPing)
    MergeFrom(*source);
  }
}

void CMsgGCToGCSelfPing::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCSelfPing)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCStoreProcessCDKeyTransaction::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCStoreProcessCDKeyTransaction)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(order_ != NULL);
    order_->Clear();
  }
  reason_code_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToGCStoreProcessCDKeyTransaction::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCStoreProcessCDKeyTransaction)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCStoreProcessCDKeyTransaction* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCStoreProcessCDKeyTransaction>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCStoreProcessCDKeyTransaction)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCStoreProcessCDKeyTransaction)
    MergeFrom(*source);
  }
}

void CMsgGCToGCStoreProcessCDKeyTransaction::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCStoreProcessCDKeyTransaction)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCStoreProcessCDKeyTransactionResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCStoreProcessCDKeyTransactionResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  success_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToGCStoreProcessCDKeyTransactionResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCStoreProcessCDKeyTransactionResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCStoreProcessCDKeyTransactionResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCStoreProcessCDKeyTransactionResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCStoreProcessCDKeyTransactionResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCStoreProcessCDKeyTransactionResponse)
    MergeFrom(*source);
  }
}

void CMsgGCToGCStoreProcessCDKeyTransactionResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCStoreProcessCDKeyTransactionResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCStoreProcessSettlement::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCStoreProcessSettlement)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(order_ != NULL);
    order_->Clear();
  }
  partner_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToGCStoreProcessSettlement::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCStoreProcessSettlement)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCStoreProcessSettlement* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCStoreProcessSettlement>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCStoreProcessSettlement)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCStoreProcessSettlement)
    MergeFrom(*source);
  }
}

void CMsgGCToGCStoreProcessSettlement::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCStoreProcessSettlement)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCStoreProcessSettlementResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCStoreProcessSettlementResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  success_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToGCStoreProcessSettlementResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCStoreProcessSettlementResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCStoreProcessSettlementResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCStoreProcessSettlementResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCStoreProcessSettlementResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCStoreProcessSettlementResponse)
    MergeFrom(*source);
  }
}

void CMsgGCToGCStoreProcessSettlementResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCStoreProcessSettlementResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCUpdateSubscriptionItems::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCUpdateSubscriptionItems)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&always_notify_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(always_notify_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToGCUpdateSubscriptionItems::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCUpdateSubscriptionItems)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCUpdateSubscriptionItems* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCUpdateSubscriptionItems>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCUpdateSubscriptionItems)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCUpdateSubscriptionItems)
    MergeFrom(*source);
  }
}

void CMsgGCToGCUpdateSubscriptionItems::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCUpdateSubscriptionItems)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgItemAges::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgItemAges)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  max_item_id_timestamps_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgItemAges::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgItemAges)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgItemAges* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgItemAges>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgItemAges)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgItemAges)
    MergeFrom(*source);
  }
}

void CMsgItemAges::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgItemAges)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgItemAges_MaxItemIDTimestamp::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgItemAges.MaxItemIDTimestamp)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&max_item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&timestamp_) -
        reinterpret_cast<char*>(&max_item_id_)) + sizeof(timestamp_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgItemAges_MaxItemIDTimestamp::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgItemAges.MaxItemIDTimestamp)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgItemAges_MaxItemIDTimestamp* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgItemAges_MaxItemIDTimestamp>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgItemAges.MaxItemIDTimestamp)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgItemAges.MaxItemIDTimestamp)
    MergeFrom(*source);
  }
}

void CMsgItemAges_MaxItemIDTimestamp::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgItemAges.MaxItemIDTimestamp)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgLookupMultipleAccountNames::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgLookupMultipleAccountNames)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  accountids_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgLookupMultipleAccountNames::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgLookupMultipleAccountNames)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgLookupMultipleAccountNames* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgLookupMultipleAccountNames>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgLookupMultipleAccountNames)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgLookupMultipleAccountNames)
    MergeFrom(*source);
  }
}

void CMsgLookupMultipleAccountNames::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgLookupMultipleAccountNames)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgLookupMultipleAccountNamesResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgLookupMultipleAccountNamesResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  accounts_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgLookupMultipleAccountNamesResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgLookupMultipleAccountNamesResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgLookupMultipleAccountNamesResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgLookupMultipleAccountNamesResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgLookupMultipleAccountNamesResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgLookupMultipleAccountNamesResponse)
    MergeFrom(*source);
  }
}

void CMsgLookupMultipleAccountNamesResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgLookupMultipleAccountNamesResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgLookupMultipleAccountNamesResponse_Account::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgLookupMultipleAccountNamesResponse.Account)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!persona_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*persona_.UnsafeRawStringPointer())->clear();
  }
  accountid_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgLookupMultipleAccountNamesResponse_Account::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgLookupMultipleAccountNamesResponse.Account)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgLookupMultipleAccountNamesResponse_Account* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgLookupMultipleAccountNamesResponse_Account>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgLookupMultipleAccountNamesResponse.Account)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgLookupMultipleAccountNamesResponse.Account)
    MergeFrom(*source);
  }
}

void CMsgLookupMultipleAccountNamesResponse_Account::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgLookupMultipleAccountNamesResponse.Account)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgProcessTransactionOrder::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgProcessTransactionOrder)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  items_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 255u) {
    ::memset(&txn_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&currency_) -
        reinterpret_cast<char*>(&txn_id_)) + sizeof(currency_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgProcessTransactionOrder::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgProcessTransactionOrder)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgProcessTransactionOrder* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgProcessTransactionOrder>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgProcessTransactionOrder)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgProcessTransactionOrder)
    MergeFrom(*source);
  }
}

void CMsgProcessTransactionOrder::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgProcessTransactionOrder)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgProcessTransactionOrder_Item::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgProcessTransactionOrder.Item)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!category_desc_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*category_desc_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 254u) {
    ::memset(&item_def_index_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&default_price_) -
        reinterpret_cast<char*>(&item_def_index_)) + sizeof(default_price_));
  }
  is_user_facing_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgProcessTransactionOrder_Item::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgProcessTransactionOrder.Item)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgProcessTransactionOrder_Item* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgProcessTransactionOrder_Item>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgProcessTransactionOrder.Item)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgProcessTransactionOrder.Item)
    MergeFrom(*source);
  }
}

void CMsgProcessTransactionOrder_Item::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgProcessTransactionOrder.Item)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgRedeemCode::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRedeemCode)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!code_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*code_.UnsafeRawStringPointer())->clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgRedeemCode::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRedeemCode)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRedeemCode* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRedeemCode>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRedeemCode)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRedeemCode)
    MergeFrom(*source);
  }
}

void CMsgRedeemCode::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRedeemCode)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgRedeemCodeResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRedeemCodeResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&response_) -
        reinterpret_cast<char*>(&item_id_)) + sizeof(response_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgRedeemCodeResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRedeemCodeResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRedeemCodeResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRedeemCodeResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRedeemCodeResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRedeemCodeResponse)
    MergeFrom(*source);
  }
}

void CMsgRedeemCodeResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRedeemCodeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgRequestCrateEscalationLevel::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRequestCrateEscalationLevel)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  crate_item_def_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgRequestCrateEscalationLevel::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRequestCrateEscalationLevel)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRequestCrateEscalationLevel* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRequestCrateEscalationLevel>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRequestCrateEscalationLevel)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRequestCrateEscalationLevel)
    MergeFrom(*source);
  }
}

void CMsgRequestCrateEscalationLevel::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRequestCrateEscalationLevel)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgRequestCrateEscalationLevelResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRequestCrateEscalationLevelResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&response_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&escalation_level3_) -
        reinterpret_cast<char*>(&response_)) + sizeof(escalation_level3_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgRequestCrateEscalationLevelResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRequestCrateEscalationLevelResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRequestCrateEscalationLevelResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRequestCrateEscalationLevelResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRequestCrateEscalationLevelResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRequestCrateEscalationLevelResponse)
    MergeFrom(*source);
  }
}

void CMsgRequestCrateEscalationLevelResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRequestCrateEscalationLevelResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgRequestCrateItems::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRequestCrateItems)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  crate_item_def_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgRequestCrateItems::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRequestCrateItems)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRequestCrateItems* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRequestCrateItems>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRequestCrateItems)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRequestCrateItems)
    MergeFrom(*source);
  }
}

void CMsgRequestCrateItems::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRequestCrateItems)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgRequestCrateItemsResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRequestCrateItemsResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_defs_.Clear();
  peek_item_defs_.Clear();
  response_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgRequestCrateItemsResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRequestCrateItemsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRequestCrateItemsResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRequestCrateItemsResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRequestCrateItemsResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRequestCrateItemsResponse)
    MergeFrom(*source);
  }
}

void CMsgRequestCrateItemsResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRequestCrateItemsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgRequestItemPurgatory_FinalizePurchase::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRequestItemPurgatory_FinalizePurchase)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_ids_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgRequestItemPurgatory_FinalizePurchase::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRequestItemPurgatory_FinalizePurchase)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRequestItemPurgatory_FinalizePurchase* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRequestItemPurgatory_FinalizePurchase>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRequestItemPurgatory_FinalizePurchase)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRequestItemPurgatory_FinalizePurchase)
    MergeFrom(*source);
  }
}

void CMsgRequestItemPurgatory_FinalizePurchase::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRequestItemPurgatory_FinalizePurchase)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgRequestItemPurgatory_FinalizePurchaseResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRequestItemPurgatory_FinalizePurchaseResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_ids_.Clear();
  result_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgRequestItemPurgatory_FinalizePurchaseResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRequestItemPurgatory_FinalizePurchaseResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRequestItemPurgatory_FinalizePurchaseResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRequestItemPurgatory_FinalizePurchaseResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRequestItemPurgatory_FinalizePurchaseResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRequestItemPurgatory_FinalizePurchaseResponse)
    MergeFrom(*source);
  }
}

void CMsgRequestItemPurgatory_FinalizePurchaseResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRequestItemPurgatory_FinalizePurchaseResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgRequestItemPurgatory_RefundPurchase::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRequestItemPurgatory_RefundPurchase)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_ids_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgRequestItemPurgatory_RefundPurchase::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRequestItemPurgatory_RefundPurchase)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRequestItemPurgatory_RefundPurchase* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRequestItemPurgatory_RefundPurchase>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRequestItemPurgatory_RefundPurchase)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRequestItemPurgatory_RefundPurchase)
    MergeFrom(*source);
  }
}

void CMsgRequestItemPurgatory_RefundPurchase::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRequestItemPurgatory_RefundPurchase)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgRequestItemPurgatory_RefundPurchaseResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgRequestItemPurgatory_RefundPurchaseResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgRequestItemPurgatory_RefundPurchaseResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgRequestItemPurgatory_RefundPurchaseResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgRequestItemPurgatory_RefundPurchaseResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgRequestItemPurgatory_RefundPurchaseResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgRequestItemPurgatory_RefundPurchaseResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgRequestItemPurgatory_RefundPurchaseResponse)
    MergeFrom(*source);
  }
}

void CMsgRequestItemPurgatory_RefundPurchaseResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgRequestItemPurgatory_RefundPurchaseResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgSQLAddDropRateBonus::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgSQLAddDropRateBonus)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 127u) {
    ::memset(&item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&end_time_stamp_) -
        reinterpret_cast<char*>(&item_id_)) + sizeof(end_time_stamp_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgSQLAddDropRateBonus::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgSQLAddDropRateBonus)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgSQLAddDropRateBonus* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgSQLAddDropRateBonus>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgSQLAddDropRateBonus)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgSQLAddDropRateBonus)
    MergeFrom(*source);
  }
}

void CMsgSQLAddDropRateBonus::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgSQLAddDropRateBonus)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgSQLGCToGCGrantBackpackSlots::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgSQLGCToGCGrantBackpackSlots)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&add_slots_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(add_slots_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgSQLGCToGCGrantBackpackSlots::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgSQLGCToGCGrantBackpackSlots)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgSQLGCToGCGrantBackpackSlots* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgSQLGCToGCGrantBackpackSlots>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgSQLGCToGCGrantBackpackSlots)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgSQLGCToGCGrantBackpackSlots)
    MergeFrom(*source);
  }
}

void CMsgSQLGCToGCGrantBackpackSlots::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgSQLGCToGCGrantBackpackSlots)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgSQLUpgradeBattleBooster::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgSQLUpgradeBattleBooster)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&booster_type_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(booster_type_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgSQLUpgradeBattleBooster::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgSQLUpgradeBattleBooster)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgSQLUpgradeBattleBooster* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgSQLUpgradeBattleBooster>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgSQLUpgradeBattleBooster)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgSQLUpgradeBattleBooster)
    MergeFrom(*source);
  }
}

void CMsgSQLUpgradeBattleBooster::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgSQLUpgradeBattleBooster)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgServerUseItem::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgServerUseItem)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(use_item_msg_ != NULL);
    use_item_msg_->Clear();
  }
  initiator_account_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgServerUseItem::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgServerUseItem)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgServerUseItem* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgServerUseItem>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgServerUseItem)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgServerUseItem)
    MergeFrom(*source);
  }
}

void CMsgServerUseItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgServerUseItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgUseItem::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUseItem)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  gift__potential_targets_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&itempack__ack_immediately_) -
        reinterpret_cast<char*>(&item_id_)) + sizeof(itempack__ack_immediately_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgUseItem::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUseItem)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUseItem* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUseItem>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUseItem)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUseItem)
    MergeFrom(*source);
  }
}

void CMsgUseItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUseItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgUseMultipleItems::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgUseMultipleItems)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_ids_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgUseMultipleItems::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgUseMultipleItems)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgUseMultipleItems* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgUseMultipleItems>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgUseMultipleItems)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgUseMultipleItems)
    MergeFrom(*source);
  }
}

void CMsgUseMultipleItems::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgUseMultipleItems)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CProtoItemSocket::Clear() {
// @@protoc_insertion_point(message_clear_start:CProtoItemSocket)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!required_hero_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*required_hero_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!required_item_slot_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*required_item_slot_.UnsafeRawStringPointer())->clear();
    }
  }
  if (cached_has_bits & 124u) {
    ::memset(&item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&not_tradable_) -
        reinterpret_cast<char*>(&item_id_)) + sizeof(not_tradable_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CProtoItemSocket::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CProtoItemSocket)
  GOOGLE_DCHECK_NE(&from, this);
  const CProtoItemSocket* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CProtoItemSocket>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CProtoItemSocket)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CProtoItemSocket)
    MergeFrom(*source);
  }
}

void CProtoItemSocket::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CProtoItemSocket)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
