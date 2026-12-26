// src: verbatim protoc 3.5.1 econ_gcmessages.pb.cc Clear/MergeFrom/CopyFrom (extern template RepeatedField<T>::MergeFrom)

#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>
#include <google/protobuf/wire_format.h>
#include "econ_gcmessages.pb.h"

namespace google { namespace protobuf {
extern template void RepeatedField< ::google::protobuf::uint64>::MergeFrom(const RepeatedField< ::google::protobuf::uint64>& other);
extern template void RepeatedField< ::google::protobuf::uint32>::MergeFrom(const RepeatedField< ::google::protobuf::uint32>& other);
extern template void RepeatedField< ::google::protobuf::int64>::MergeFrom(const RepeatedField< ::google::protobuf::int64>& other);
extern template void RepeatedField< ::google::protobuf::int32>::MergeFrom(const RepeatedField< ::google::protobuf::int32>& other);
extern template void RepeatedField<float>::MergeFrom(const RepeatedField<float>& other);
extern template void RepeatedField<double>::MergeFrom(const RepeatedField<double>& other);
extern template void RepeatedField<bool>::MergeFrom(const RepeatedField<bool>& other);
}}

void CMsgDevNewItemRequest::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgDevNewItemRequest)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  attr_def_name_.Clear();
  attr_value_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!item_def_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*item_def_name_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!loot_list_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*loot_list_name_.UnsafeRawStringPointer())->clear();
    }
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgDevNewItemRequest::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgDevNewItemRequest)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgDevNewItemRequest* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgDevNewItemRequest>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgDevNewItemRequest)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgDevNewItemRequest)
    MergeFrom(*source);
  }
}

void CMsgDevNewItemRequest::MergeFrom(const CMsgDevNewItemRequest& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgDevNewItemRequest)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  attr_def_name_.MergeFrom(from.attr_def_name_);
  attr_value_.MergeFrom(from.attr_value_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_item_def_name();
      item_def_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.item_def_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      set_has_loot_list_name();
      loot_list_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.loot_list_name_);
    }
  }
}

void CMsgDevNewItemRequest::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgDevNewItemRequest)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgDevNewItemRequest::CopyFrom(const CMsgDevNewItemRequest& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgDevNewItemRequest)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgDevNewItemRequestResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgDevNewItemRequestResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  success_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgDevNewItemRequestResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgDevNewItemRequestResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgDevNewItemRequestResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgDevNewItemRequestResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgDevNewItemRequestResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgDevNewItemRequestResponse)
    MergeFrom(*source);
  }
}

void CMsgDevNewItemRequestResponse::MergeFrom(const CMsgDevNewItemRequestResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgDevNewItemRequestResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_success()) {
    set_success(from.success());
  }
}

void CMsgDevNewItemRequestResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgDevNewItemRequestResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgDevNewItemRequestResponse::CopyFrom(const CMsgDevNewItemRequestResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgDevNewItemRequestResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgDevUnlockAllItemStyles::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgDevUnlockAllItemStyles)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgDevUnlockAllItemStyles::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgDevUnlockAllItemStyles)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgDevUnlockAllItemStyles* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgDevUnlockAllItemStyles>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgDevUnlockAllItemStyles)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgDevUnlockAllItemStyles)
    MergeFrom(*source);
  }
}

void CMsgDevUnlockAllItemStyles::MergeFrom(const CMsgDevUnlockAllItemStyles& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgDevUnlockAllItemStyles)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_item_id()) {
    set_item_id(from.item_id());
  }
}

void CMsgDevUnlockAllItemStyles::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgDevUnlockAllItemStyles)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgDevUnlockAllItemStyles::CopyFrom(const CMsgDevUnlockAllItemStyles& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgDevUnlockAllItemStyles)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgDevUnlockAllItemStylesResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgDevUnlockAllItemStylesResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  success_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgDevUnlockAllItemStylesResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgDevUnlockAllItemStylesResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgDevUnlockAllItemStylesResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgDevUnlockAllItemStylesResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgDevUnlockAllItemStylesResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgDevUnlockAllItemStylesResponse)
    MergeFrom(*source);
  }
}

void CMsgDevUnlockAllItemStylesResponse::MergeFrom(const CMsgDevUnlockAllItemStylesResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgDevUnlockAllItemStylesResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_success()) {
    set_success(from.success());
  }
}

void CMsgDevUnlockAllItemStylesResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgDevUnlockAllItemStylesResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgDevUnlockAllItemStylesResponse::CopyFrom(const CMsgDevUnlockAllItemStylesResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgDevUnlockAllItemStylesResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCGetAccountSubscriptionItem::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCGetAccountSubscriptionItem)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  account_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCGetAccountSubscriptionItem::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCGetAccountSubscriptionItem)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCGetAccountSubscriptionItem* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCGetAccountSubscriptionItem>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCGetAccountSubscriptionItem)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCGetAccountSubscriptionItem)
    MergeFrom(*source);
  }
}

void CMsgGCGetAccountSubscriptionItem::MergeFrom(const CMsgGCGetAccountSubscriptionItem& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCGetAccountSubscriptionItem)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_account_id()) {
    set_account_id(from.account_id());
  }
}

void CMsgGCGetAccountSubscriptionItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCGetAccountSubscriptionItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCGetAccountSubscriptionItem::CopyFrom(const CMsgGCGetAccountSubscriptionItem& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCGetAccountSubscriptionItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCGetAccountSubscriptionItemResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCGetAccountSubscriptionItemResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  def_index_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCGetAccountSubscriptionItemResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCGetAccountSubscriptionItemResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCGetAccountSubscriptionItemResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCGetAccountSubscriptionItemResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCGetAccountSubscriptionItemResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCGetAccountSubscriptionItemResponse)
    MergeFrom(*source);
  }
}

void CMsgGCGetAccountSubscriptionItemResponse::MergeFrom(const CMsgGCGetAccountSubscriptionItemResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCGetAccountSubscriptionItemResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_def_index()) {
    set_def_index(from.def_index());
  }
}

void CMsgGCGetAccountSubscriptionItemResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCGetAccountSubscriptionItemResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCGetAccountSubscriptionItemResponse::CopyFrom(const CMsgGCGetAccountSubscriptionItemResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCGetAccountSubscriptionItemResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCAddGiftItem::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCAddGiftItem)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&account_id_) -
        reinterpret_cast<char*>(&item_id_)) + sizeof(account_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCAddGiftItem::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCAddGiftItem)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCAddGiftItem* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCAddGiftItem>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCAddGiftItem)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCAddGiftItem)
    MergeFrom(*source);
  }
}

void CMsgGCAddGiftItem::MergeFrom(const CMsgGCAddGiftItem& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCAddGiftItem)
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
      account_id_ = from.account_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCAddGiftItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCAddGiftItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCAddGiftItem::CopyFrom(const CMsgGCAddGiftItem& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCAddGiftItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCWrapAndDeliverGift::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCWrapAndDeliverGift)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!gift_message_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*gift_message_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 6u) {
    ::memset(&item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&give_to_account_id_) -
        reinterpret_cast<char*>(&item_id_)) + sizeof(give_to_account_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCWrapAndDeliverGift::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCWrapAndDeliverGift)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCWrapAndDeliverGift* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCWrapAndDeliverGift>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCWrapAndDeliverGift)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCWrapAndDeliverGift)
    MergeFrom(*source);
  }
}

void CMsgClientToGCWrapAndDeliverGift::MergeFrom(const CMsgClientToGCWrapAndDeliverGift& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCWrapAndDeliverGift)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_gift_message();
      gift_message_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.gift_message_);
    }
    if (cached_has_bits & 0x00000002u) {
      item_id_ = from.item_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      give_to_account_id_ = from.give_to_account_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCWrapAndDeliverGift::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCWrapAndDeliverGift)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCWrapAndDeliverGift::CopyFrom(const CMsgClientToGCWrapAndDeliverGift& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCWrapAndDeliverGift)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCWrapAndDeliverGiftResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCWrapAndDeliverGiftResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 127u) {
    ::memset(&response_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&trade_restriction_) -
        reinterpret_cast<char*>(&response_)) + sizeof(trade_restriction_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCWrapAndDeliverGiftResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCWrapAndDeliverGiftResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCWrapAndDeliverGiftResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCWrapAndDeliverGiftResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCWrapAndDeliverGiftResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCWrapAndDeliverGiftResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCWrapAndDeliverGiftResponse::MergeFrom(const CMsgClientToGCWrapAndDeliverGiftResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCWrapAndDeliverGiftResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 127u) {
    if (cached_has_bits & 0x00000001u) {
      response_ = from.response_;
    }
    if (cached_has_bits & 0x00000002u) {
      gifting_charge_uses_ = from.gifting_charge_uses_;
    }
    if (cached_has_bits & 0x00000004u) {
      gifting_charge_max_ = from.gifting_charge_max_;
    }
    if (cached_has_bits & 0x00000008u) {
      gifting_uses_ = from.gifting_uses_;
    }
    if (cached_has_bits & 0x00000010u) {
      gifting_max_ = from.gifting_max_;
    }
    if (cached_has_bits & 0x00000020u) {
      gifting_window_hours_ = from.gifting_window_hours_;
    }
    if (cached_has_bits & 0x00000040u) {
      trade_restriction_ = from.trade_restriction_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCWrapAndDeliverGiftResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCWrapAndDeliverGiftResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCWrapAndDeliverGiftResponse::CopyFrom(const CMsgClientToGCWrapAndDeliverGiftResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCWrapAndDeliverGiftResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnwrapGift::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCUnwrapGift)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCUnwrapGift::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCUnwrapGift)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCUnwrapGift* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCUnwrapGift>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCUnwrapGift)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCUnwrapGift)
    MergeFrom(*source);
  }
}

void CMsgClientToGCUnwrapGift::MergeFrom(const CMsgClientToGCUnwrapGift& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCUnwrapGift)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_item_id()) {
    set_item_id(from.item_id());
  }
}

void CMsgClientToGCUnwrapGift::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUnwrapGift)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnwrapGift::CopyFrom(const CMsgClientToGCUnwrapGift& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCUnwrapGift)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCGetGiftPermissions::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetGiftPermissions)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCGetGiftPermissions::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetGiftPermissions)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetGiftPermissions* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetGiftPermissions>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetGiftPermissions)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetGiftPermissions)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetGiftPermissions::MergeFrom(const CMsgClientToGCGetGiftPermissions& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetGiftPermissions)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgClientToGCGetGiftPermissions::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetGiftPermissions)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCGetGiftPermissions::CopyFrom(const CMsgClientToGCGetGiftPermissions& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCGetGiftPermissions)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCGetGiftPermissionsResponse_FriendPermission::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetGiftPermissionsResponse.FriendPermission)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&permission_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(permission_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCGetGiftPermissionsResponse_FriendPermission::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetGiftPermissionsResponse.FriendPermission)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetGiftPermissionsResponse_FriendPermission* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetGiftPermissionsResponse_FriendPermission>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetGiftPermissionsResponse.FriendPermission)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetGiftPermissionsResponse.FriendPermission)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetGiftPermissionsResponse_FriendPermission::MergeFrom(const CMsgClientToGCGetGiftPermissionsResponse_FriendPermission& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetGiftPermissionsResponse.FriendPermission)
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
      permission_ = from.permission_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetGiftPermissionsResponse_FriendPermission::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetGiftPermissionsResponse.FriendPermission)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCGetGiftPermissionsResponse_FriendPermission::CopyFrom(const CMsgClientToGCGetGiftPermissionsResponse_FriendPermission& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCGetGiftPermissionsResponse.FriendPermission)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCGetGiftPermissionsResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetGiftPermissionsResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  friend_permissions_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&is_unlimited_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&friendship_age_requirement_two_factor_) -
        reinterpret_cast<char*>(&is_unlimited_)) + sizeof(friendship_age_requirement_two_factor_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCGetGiftPermissionsResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCGetGiftPermissionsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCGetGiftPermissionsResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCGetGiftPermissionsResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCGetGiftPermissionsResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCGetGiftPermissionsResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCGetGiftPermissionsResponse::MergeFrom(const CMsgClientToGCGetGiftPermissionsResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetGiftPermissionsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  friend_permissions_.MergeFrom(from.friend_permissions_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      is_unlimited_ = from.is_unlimited_;
    }
    if (cached_has_bits & 0x00000002u) {
      has_two_factor_ = from.has_two_factor_;
    }
    if (cached_has_bits & 0x00000004u) {
      sender_permission_ = from.sender_permission_;
    }
    if (cached_has_bits & 0x00000008u) {
      friendship_age_requirement_ = from.friendship_age_requirement_;
    }
    if (cached_has_bits & 0x00000010u) {
      friendship_age_requirement_two_factor_ = from.friendship_age_requirement_two_factor_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCGetGiftPermissionsResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetGiftPermissionsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCGetGiftPermissionsResponse::CopyFrom(const CMsgClientToGCGetGiftPermissionsResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCGetGiftPermissionsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnpackBundle::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCUnpackBundle)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCUnpackBundle::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCUnpackBundle)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCUnpackBundle* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCUnpackBundle>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCUnpackBundle)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCUnpackBundle)
    MergeFrom(*source);
  }
}

void CMsgClientToGCUnpackBundle::MergeFrom(const CMsgClientToGCUnpackBundle& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCUnpackBundle)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_item_id()) {
    set_item_id(from.item_id());
  }
}

void CMsgClientToGCUnpackBundle::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUnpackBundle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnpackBundle::CopyFrom(const CMsgClientToGCUnpackBundle& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCUnpackBundle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnpackBundleResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCUnpackBundleResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  unpacked_item_ids_.Clear();
  unpacked_item_def_indexes_.Clear();
  response_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCUnpackBundleResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCUnpackBundleResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCUnpackBundleResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCUnpackBundleResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCUnpackBundleResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCUnpackBundleResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCUnpackBundleResponse::MergeFrom(const CMsgClientToGCUnpackBundleResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCUnpackBundleResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  unpacked_item_ids_.MergeFrom(from.unpacked_item_ids_);
  unpacked_item_def_indexes_.MergeFrom(from.unpacked_item_def_indexes_);
  if (from.has_response()) {
    set_response(from.response());
  }
}

void CMsgClientToGCUnpackBundleResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUnpackBundleResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnpackBundleResponse::CopyFrom(const CMsgClientToGCUnpackBundleResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCUnpackBundleResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToClientStoreTransactionCompleted::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToClientStoreTransactionCompleted)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_ids_.Clear();
  txn_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToClientStoreTransactionCompleted::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToClientStoreTransactionCompleted)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToClientStoreTransactionCompleted* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToClientStoreTransactionCompleted>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToClientStoreTransactionCompleted)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToClientStoreTransactionCompleted)
    MergeFrom(*source);
  }
}

void CMsgGCToClientStoreTransactionCompleted::MergeFrom(const CMsgGCToClientStoreTransactionCompleted& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToClientStoreTransactionCompleted)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  item_ids_.MergeFrom(from.item_ids_);
  if (from.has_txn_id()) {
    set_txn_id(from.txn_id());
  }
}

void CMsgGCToClientStoreTransactionCompleted::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToClientStoreTransactionCompleted)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToClientStoreTransactionCompleted::CopyFrom(const CMsgGCToClientStoreTransactionCompleted& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToClientStoreTransactionCompleted)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEquipItems::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEquipItems)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  equips_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCEquipItems::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEquipItems)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEquipItems* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEquipItems>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEquipItems)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEquipItems)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEquipItems::MergeFrom(const CMsgClientToGCEquipItems& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEquipItems)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  equips_.MergeFrom(from.equips_);
}

void CMsgClientToGCEquipItems::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEquipItems)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEquipItems::CopyFrom(const CMsgClientToGCEquipItems& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCEquipItems)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEquipItemsResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEquipItemsResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  so_cache_version_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCEquipItemsResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCEquipItemsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCEquipItemsResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCEquipItemsResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCEquipItemsResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCEquipItemsResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCEquipItemsResponse::MergeFrom(const CMsgClientToGCEquipItemsResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEquipItemsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_so_cache_version_id()) {
    set_so_cache_version_id(from.so_cache_version_id());
  }
}

void CMsgClientToGCEquipItemsResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEquipItemsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEquipItemsResponse::CopyFrom(const CMsgClientToGCEquipItemsResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCEquipItemsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCSetItemStyle::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCSetItemStyle)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&style_index_) -
        reinterpret_cast<char*>(&item_id_)) + sizeof(style_index_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCSetItemStyle::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCSetItemStyle)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCSetItemStyle* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCSetItemStyle>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCSetItemStyle)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCSetItemStyle)
    MergeFrom(*source);
  }
}

void CMsgClientToGCSetItemStyle::MergeFrom(const CMsgClientToGCSetItemStyle& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCSetItemStyle)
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
      style_index_ = from.style_index_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCSetItemStyle::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCSetItemStyle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCSetItemStyle::CopyFrom(const CMsgClientToGCSetItemStyle& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCSetItemStyle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCSetItemStyleResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCSetItemStyleResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  response_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCSetItemStyleResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCSetItemStyleResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCSetItemStyleResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCSetItemStyleResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCSetItemStyleResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCSetItemStyleResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCSetItemStyleResponse::MergeFrom(const CMsgClientToGCSetItemStyleResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCSetItemStyleResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_response()) {
    set_response(from.response());
  }
}

void CMsgClientToGCSetItemStyleResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCSetItemStyleResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCSetItemStyleResponse::CopyFrom(const CMsgClientToGCSetItemStyleResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCSetItemStyleResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnlockItemStyle::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCUnlockItemStyle)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  consumable_item_ids_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&item_to_unlock_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&style_index_) -
        reinterpret_cast<char*>(&item_to_unlock_)) + sizeof(style_index_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCUnlockItemStyle::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCUnlockItemStyle)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCUnlockItemStyle* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCUnlockItemStyle>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCUnlockItemStyle)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCUnlockItemStyle)
    MergeFrom(*source);
  }
}

void CMsgClientToGCUnlockItemStyle::MergeFrom(const CMsgClientToGCUnlockItemStyle& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCUnlockItemStyle)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  consumable_item_ids_.MergeFrom(from.consumable_item_ids_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      item_to_unlock_ = from.item_to_unlock_;
    }
    if (cached_has_bits & 0x00000002u) {
      style_index_ = from.style_index_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCUnlockItemStyle::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUnlockItemStyle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnlockItemStyle::CopyFrom(const CMsgClientToGCUnlockItemStyle& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCUnlockItemStyle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnlockItemStyleResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCUnlockItemStyleResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&style_prereq_) -
        reinterpret_cast<char*>(&item_id_)) + sizeof(style_prereq_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCUnlockItemStyleResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCUnlockItemStyleResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCUnlockItemStyleResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCUnlockItemStyleResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCUnlockItemStyleResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCUnlockItemStyleResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCUnlockItemStyleResponse::MergeFrom(const CMsgClientToGCUnlockItemStyleResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCUnlockItemStyleResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      item_id_ = from.item_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      response_ = from.response_;
    }
    if (cached_has_bits & 0x00000004u) {
      style_index_ = from.style_index_;
    }
    if (cached_has_bits & 0x00000008u) {
      style_prereq_ = from.style_prereq_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCUnlockItemStyleResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUnlockItemStyleResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnlockItemStyleResponse::CopyFrom(const CMsgClientToGCUnlockItemStyleResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCUnlockItemStyleResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCSetItemInventoryCategory::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCSetItemInventoryCategory)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_ids_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&set_to_value_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&add_categories_) -
        reinterpret_cast<char*>(&set_to_value_)) + sizeof(add_categories_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCSetItemInventoryCategory::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCSetItemInventoryCategory)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCSetItemInventoryCategory* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCSetItemInventoryCategory>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCSetItemInventoryCategory)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCSetItemInventoryCategory)
    MergeFrom(*source);
  }
}

void CMsgClientToGCSetItemInventoryCategory::MergeFrom(const CMsgClientToGCSetItemInventoryCategory& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCSetItemInventoryCategory)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  item_ids_.MergeFrom(from.item_ids_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      set_to_value_ = from.set_to_value_;
    }
    if (cached_has_bits & 0x00000002u) {
      remove_categories_ = from.remove_categories_;
    }
    if (cached_has_bits & 0x00000004u) {
      add_categories_ = from.add_categories_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCSetItemInventoryCategory::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCSetItemInventoryCategory)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCSetItemInventoryCategory::CopyFrom(const CMsgClientToGCSetItemInventoryCategory& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCSetItemInventoryCategory)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnlockCrate::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCUnlockCrate)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&crate_item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&key_item_id_) -
        reinterpret_cast<char*>(&crate_item_id_)) + sizeof(key_item_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCUnlockCrate::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCUnlockCrate)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCUnlockCrate* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCUnlockCrate>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCUnlockCrate)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCUnlockCrate)
    MergeFrom(*source);
  }
}

void CMsgClientToGCUnlockCrate::MergeFrom(const CMsgClientToGCUnlockCrate& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCUnlockCrate)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      crate_item_id_ = from.crate_item_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      key_item_id_ = from.key_item_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCUnlockCrate::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUnlockCrate)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnlockCrate::CopyFrom(const CMsgClientToGCUnlockCrate& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCUnlockCrate)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnlockCrateResponse_Item::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCUnlockCrateResponse.Item)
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

void CMsgClientToGCUnlockCrateResponse_Item::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCUnlockCrateResponse.Item)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCUnlockCrateResponse_Item* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCUnlockCrateResponse_Item>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCUnlockCrateResponse.Item)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCUnlockCrateResponse.Item)
    MergeFrom(*source);
  }
}

void CMsgClientToGCUnlockCrateResponse_Item::MergeFrom(const CMsgClientToGCUnlockCrateResponse_Item& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCUnlockCrateResponse.Item)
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

void CMsgClientToGCUnlockCrateResponse_Item::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUnlockCrateResponse.Item)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnlockCrateResponse_Item::CopyFrom(const CMsgClientToGCUnlockCrateResponse_Item& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCUnlockCrateResponse.Item)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnlockCrateResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCUnlockCrateResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  granted_items_.Clear();
  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCUnlockCrateResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCUnlockCrateResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCUnlockCrateResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCUnlockCrateResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCUnlockCrateResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCUnlockCrateResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCUnlockCrateResponse::MergeFrom(const CMsgClientToGCUnlockCrateResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCUnlockCrateResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  granted_items_.MergeFrom(from.granted_items_);
  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCUnlockCrateResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUnlockCrateResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCUnlockCrateResponse::CopyFrom(const CMsgClientToGCUnlockCrateResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCUnlockCrateResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRemoveItemAttribute::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCRemoveItemAttribute)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCRemoveItemAttribute::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCRemoveItemAttribute)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCRemoveItemAttribute* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCRemoveItemAttribute>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCRemoveItemAttribute)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCRemoveItemAttribute)
    MergeFrom(*source);
  }
}

void CMsgClientToGCRemoveItemAttribute::MergeFrom(const CMsgClientToGCRemoveItemAttribute& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCRemoveItemAttribute)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_item_id()) {
    set_item_id(from.item_id());
  }
}

void CMsgClientToGCRemoveItemAttribute::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCRemoveItemAttribute)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRemoveItemAttribute::CopyFrom(const CMsgClientToGCRemoveItemAttribute& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCRemoveItemAttribute)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRemoveItemAttributeResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCRemoveItemAttributeResponse)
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

void CMsgClientToGCRemoveItemAttributeResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCRemoveItemAttributeResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCRemoveItemAttributeResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCRemoveItemAttributeResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCRemoveItemAttributeResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCRemoveItemAttributeResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCRemoveItemAttributeResponse::MergeFrom(const CMsgClientToGCRemoveItemAttributeResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCRemoveItemAttributeResponse)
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
      response_ = from.response_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCRemoveItemAttributeResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCRemoveItemAttributeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRemoveItemAttributeResponse::CopyFrom(const CMsgClientToGCRemoveItemAttributeResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCRemoveItemAttributeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCNameItem::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCNameItem)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*name_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 6u) {
    ::memset(&subject_item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&tool_item_id_) -
        reinterpret_cast<char*>(&subject_item_id_)) + sizeof(tool_item_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCNameItem::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCNameItem)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCNameItem* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCNameItem>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCNameItem)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCNameItem)
    MergeFrom(*source);
  }
}

void CMsgClientToGCNameItem::MergeFrom(const CMsgClientToGCNameItem& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCNameItem)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_name();
      name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.name_);
    }
    if (cached_has_bits & 0x00000002u) {
      subject_item_id_ = from.subject_item_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      tool_item_id_ = from.tool_item_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCNameItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCNameItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCNameItem::CopyFrom(const CMsgClientToGCNameItem& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCNameItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCNameItemResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCNameItemResponse)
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

void CMsgClientToGCNameItemResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCNameItemResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCNameItemResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCNameItemResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCNameItemResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCNameItemResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCNameItemResponse::MergeFrom(const CMsgClientToGCNameItemResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCNameItemResponse)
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
      response_ = from.response_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCNameItemResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCNameItemResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCNameItemResponse::CopyFrom(const CMsgClientToGCNameItemResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCNameItemResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCSetItemPosition::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCSetItemPosition)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&new_position_) -
        reinterpret_cast<char*>(&item_id_)) + sizeof(new_position_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCSetItemPosition::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCSetItemPosition)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCSetItemPosition* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCSetItemPosition>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCSetItemPosition)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCSetItemPosition)
    MergeFrom(*source);
  }
}

void CMsgGCSetItemPosition::MergeFrom(const CMsgGCSetItemPosition& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCSetItemPosition)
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
      new_position_ = from.new_position_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCSetItemPosition::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCSetItemPosition)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCSetItemPosition::CopyFrom(const CMsgGCSetItemPosition& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCSetItemPosition)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CAttribute_ItemDynamicRecipeComponent::Clear() {
// @@protoc_insertion_point(message_clear_start:CAttribute_ItemDynamicRecipeComponent)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!attributes_string_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*attributes_string_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!lootlist_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*lootlist_.UnsafeRawStringPointer())->clear();
    }
  }
  if (cached_has_bits & 252u) {
    ::memset(&item_def_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&item_rarity_) -
        reinterpret_cast<char*>(&item_def_)) + sizeof(item_rarity_));
  }
  fulfilled_item_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CAttribute_ItemDynamicRecipeComponent::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CAttribute_ItemDynamicRecipeComponent)
  GOOGLE_DCHECK_NE(&from, this);
  const CAttribute_ItemDynamicRecipeComponent* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CAttribute_ItemDynamicRecipeComponent>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CAttribute_ItemDynamicRecipeComponent)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CAttribute_ItemDynamicRecipeComponent)
    MergeFrom(*source);
  }
}

void CAttribute_ItemDynamicRecipeComponent::MergeFrom(const CAttribute_ItemDynamicRecipeComponent& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CAttribute_ItemDynamicRecipeComponent)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_attributes_string();
      attributes_string_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.attributes_string_);
    }
    if (cached_has_bits & 0x00000002u) {
      set_has_lootlist();
      lootlist_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.lootlist_);
    }
    if (cached_has_bits & 0x00000004u) {
      item_def_ = from.item_def_;
    }
    if (cached_has_bits & 0x00000008u) {
      item_quality_ = from.item_quality_;
    }
    if (cached_has_bits & 0x00000010u) {
      item_flags_ = from.item_flags_;
    }
    if (cached_has_bits & 0x00000020u) {
      item_count_ = from.item_count_;
    }
    if (cached_has_bits & 0x00000040u) {
      items_fulfilled_ = from.items_fulfilled_;
    }
    if (cached_has_bits & 0x00000080u) {
      item_rarity_ = from.item_rarity_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 0x00000100u) {
    set_fulfilled_item_id(from.fulfilled_item_id());
  }
}

void CAttribute_ItemDynamicRecipeComponent::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CAttribute_ItemDynamicRecipeComponent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CAttribute_ItemDynamicRecipeComponent::CopyFrom(const CAttribute_ItemDynamicRecipeComponent& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CAttribute_ItemDynamicRecipeComponent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket::Clear() {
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

void CProtoItemSocket::MergeFrom(const ::google::protobuf::Message& from) {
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

void CProtoItemSocket::MergeFrom(const CProtoItemSocket& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CProtoItemSocket)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 127u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_required_hero();
      required_hero_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.required_hero_);
    }
    if (cached_has_bits & 0x00000002u) {
      set_has_required_item_slot();
      required_item_slot_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.required_item_slot_);
    }
    if (cached_has_bits & 0x00000004u) {
      item_id_ = from.item_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      attr_def_index_ = from.attr_def_index_;
    }
    if (cached_has_bits & 0x00000010u) {
      required_type_ = from.required_type_;
    }
    if (cached_has_bits & 0x00000020u) {
      gem_def_index_ = from.gem_def_index_;
    }
    if (cached_has_bits & 0x00000040u) {
      not_tradable_ = from.not_tradable_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CProtoItemSocket::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CProtoItemSocket)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket::CopyFrom(const CProtoItemSocket& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CProtoItemSocket)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_Empty::Clear() {
// @@protoc_insertion_point(message_clear_start:CProtoItemSocket_Empty)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(socket_ != NULL);
    socket_->Clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CProtoItemSocket_Empty::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CProtoItemSocket_Empty)
  GOOGLE_DCHECK_NE(&from, this);
  const CProtoItemSocket_Empty* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CProtoItemSocket_Empty>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CProtoItemSocket_Empty)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CProtoItemSocket_Empty)
    MergeFrom(*source);
  }
}

void CProtoItemSocket_Empty::MergeFrom(const CProtoItemSocket_Empty& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CProtoItemSocket_Empty)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_socket()) {
    mutable_socket()->::CProtoItemSocket::MergeFrom(from.socket());
  }
}

void CProtoItemSocket_Empty::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CProtoItemSocket_Empty)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_Empty::CopyFrom(const CProtoItemSocket_Empty& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CProtoItemSocket_Empty)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_Effect::Clear() {
// @@protoc_insertion_point(message_clear_start:CProtoItemSocket_Effect)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(socket_ != NULL);
    socket_->Clear();
  }
  effect_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CProtoItemSocket_Effect::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CProtoItemSocket_Effect)
  GOOGLE_DCHECK_NE(&from, this);
  const CProtoItemSocket_Effect* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CProtoItemSocket_Effect>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CProtoItemSocket_Effect)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CProtoItemSocket_Effect)
    MergeFrom(*source);
  }
}

void CProtoItemSocket_Effect::MergeFrom(const CProtoItemSocket_Effect& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CProtoItemSocket_Effect)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_socket()->::CProtoItemSocket::MergeFrom(from.socket());
    }
    if (cached_has_bits & 0x00000002u) {
      effect_ = from.effect_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CProtoItemSocket_Effect::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CProtoItemSocket_Effect)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_Effect::CopyFrom(const CProtoItemSocket_Effect& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CProtoItemSocket_Effect)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_Color::Clear() {
// @@protoc_insertion_point(message_clear_start:CProtoItemSocket_Color)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(socket_ != NULL);
    socket_->Clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&red_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&blue_) -
        reinterpret_cast<char*>(&red_)) + sizeof(blue_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CProtoItemSocket_Color::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CProtoItemSocket_Color)
  GOOGLE_DCHECK_NE(&from, this);
  const CProtoItemSocket_Color* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CProtoItemSocket_Color>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CProtoItemSocket_Color)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CProtoItemSocket_Color)
    MergeFrom(*source);
  }
}

void CProtoItemSocket_Color::MergeFrom(const CProtoItemSocket_Color& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CProtoItemSocket_Color)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_socket()->::CProtoItemSocket::MergeFrom(from.socket());
    }
    if (cached_has_bits & 0x00000002u) {
      red_ = from.red_;
    }
    if (cached_has_bits & 0x00000004u) {
      green_ = from.green_;
    }
    if (cached_has_bits & 0x00000008u) {
      blue_ = from.blue_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CProtoItemSocket_Color::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CProtoItemSocket_Color)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_Color::CopyFrom(const CProtoItemSocket_Color& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CProtoItemSocket_Color)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_Strange::Clear() {
// @@protoc_insertion_point(message_clear_start:CProtoItemSocket_Strange)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(socket_ != NULL);
    socket_->Clear();
  }
  if (cached_has_bits & 6u) {
    ::memset(&strange_type_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&strange_value_) -
        reinterpret_cast<char*>(&strange_type_)) + sizeof(strange_value_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CProtoItemSocket_Strange::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CProtoItemSocket_Strange)
  GOOGLE_DCHECK_NE(&from, this);
  const CProtoItemSocket_Strange* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CProtoItemSocket_Strange>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CProtoItemSocket_Strange)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CProtoItemSocket_Strange)
    MergeFrom(*source);
  }
}

void CProtoItemSocket_Strange::MergeFrom(const CProtoItemSocket_Strange& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CProtoItemSocket_Strange)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_socket()->::CProtoItemSocket::MergeFrom(from.socket());
    }
    if (cached_has_bits & 0x00000002u) {
      strange_type_ = from.strange_type_;
    }
    if (cached_has_bits & 0x00000004u) {
      strange_value_ = from.strange_value_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CProtoItemSocket_Strange::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CProtoItemSocket_Strange)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_Strange::CopyFrom(const CProtoItemSocket_Strange& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CProtoItemSocket_Strange)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_Spectator::Clear() {
// @@protoc_insertion_point(message_clear_start:CProtoItemSocket_Spectator)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(socket_ != NULL);
    socket_->Clear();
  }
  if (cached_has_bits & 30u) {
    ::memset(&games_viewed_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&team_id_) -
        reinterpret_cast<char*>(&games_viewed_)) + sizeof(team_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CProtoItemSocket_Spectator::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CProtoItemSocket_Spectator)
  GOOGLE_DCHECK_NE(&from, this);
  const CProtoItemSocket_Spectator* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CProtoItemSocket_Spectator>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CProtoItemSocket_Spectator)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CProtoItemSocket_Spectator)
    MergeFrom(*source);
  }
}

void CProtoItemSocket_Spectator::MergeFrom(const CProtoItemSocket_Spectator& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CProtoItemSocket_Spectator)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_socket()->::CProtoItemSocket::MergeFrom(from.socket());
    }
    if (cached_has_bits & 0x00000002u) {
      games_viewed_ = from.games_viewed_;
    }
    if (cached_has_bits & 0x00000004u) {
      corporation_id_ = from.corporation_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      league_id_ = from.league_id_;
    }
    if (cached_has_bits & 0x00000010u) {
      team_id_ = from.team_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CProtoItemSocket_Spectator::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CProtoItemSocket_Spectator)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_Spectator::CopyFrom(const CProtoItemSocket_Spectator& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CProtoItemSocket_Spectator)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_AssetModifier::Clear() {
// @@protoc_insertion_point(message_clear_start:CProtoItemSocket_AssetModifier)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(socket_ != NULL);
    socket_->Clear();
  }
  asset_modifier_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CProtoItemSocket_AssetModifier::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CProtoItemSocket_AssetModifier)
  GOOGLE_DCHECK_NE(&from, this);
  const CProtoItemSocket_AssetModifier* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CProtoItemSocket_AssetModifier>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CProtoItemSocket_AssetModifier)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CProtoItemSocket_AssetModifier)
    MergeFrom(*source);
  }
}

void CProtoItemSocket_AssetModifier::MergeFrom(const CProtoItemSocket_AssetModifier& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CProtoItemSocket_AssetModifier)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_socket()->::CProtoItemSocket::MergeFrom(from.socket());
    }
    if (cached_has_bits & 0x00000002u) {
      asset_modifier_ = from.asset_modifier_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CProtoItemSocket_AssetModifier::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CProtoItemSocket_AssetModifier)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_AssetModifier::CopyFrom(const CProtoItemSocket_AssetModifier& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CProtoItemSocket_AssetModifier)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY::Clear() {
// @@protoc_insertion_point(message_clear_start:CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(socket_ != NULL);
    socket_->Clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&asset_modifier_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&ability_effect_) -
        reinterpret_cast<char*>(&asset_modifier_)) + sizeof(ability_effect_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY)
  GOOGLE_DCHECK_NE(&from, this);
  const CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY)
    MergeFrom(*source);
  }
}

void CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY::MergeFrom(const CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_socket()->::CProtoItemSocket::MergeFrom(from.socket());
    }
    if (cached_has_bits & 0x00000002u) {
      asset_modifier_ = from.asset_modifier_;
    }
    if (cached_has_bits & 0x00000004u) {
      anim_modifier_ = from.anim_modifier_;
    }
    if (cached_has_bits & 0x00000008u) {
      ability_effect_ = from.ability_effect_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY::CopyFrom(const CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_Autograph::Clear() {
// @@protoc_insertion_point(message_clear_start:CProtoItemSocket_Autograph)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!autograph_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*autograph_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(socket_ != NULL);
      socket_->Clear();
    }
  }
  if (cached_has_bits & 12u) {
    ::memset(&autograph_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&autograph_score_) -
        reinterpret_cast<char*>(&autograph_id_)) + sizeof(autograph_score_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CProtoItemSocket_Autograph::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CProtoItemSocket_Autograph)
  GOOGLE_DCHECK_NE(&from, this);
  const CProtoItemSocket_Autograph* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CProtoItemSocket_Autograph>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CProtoItemSocket_Autograph)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CProtoItemSocket_Autograph)
    MergeFrom(*source);
  }
}

void CProtoItemSocket_Autograph::MergeFrom(const CProtoItemSocket_Autograph& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CProtoItemSocket_Autograph)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_autograph();
      autograph_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.autograph_);
    }
    if (cached_has_bits & 0x00000002u) {
      mutable_socket()->::CProtoItemSocket::MergeFrom(from.socket());
    }
    if (cached_has_bits & 0x00000004u) {
      autograph_id_ = from.autograph_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      autograph_score_ = from.autograph_score_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CProtoItemSocket_Autograph::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CProtoItemSocket_Autograph)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_Autograph::CopyFrom(const CProtoItemSocket_Autograph& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CProtoItemSocket_Autograph)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_StaticVisuals::Clear() {
// @@protoc_insertion_point(message_clear_start:CProtoItemSocket_StaticVisuals)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(socket_ != NULL);
    socket_->Clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CProtoItemSocket_StaticVisuals::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CProtoItemSocket_StaticVisuals)
  GOOGLE_DCHECK_NE(&from, this);
  const CProtoItemSocket_StaticVisuals* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CProtoItemSocket_StaticVisuals>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CProtoItemSocket_StaticVisuals)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CProtoItemSocket_StaticVisuals)
    MergeFrom(*source);
  }
}

void CProtoItemSocket_StaticVisuals::MergeFrom(const CProtoItemSocket_StaticVisuals& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CProtoItemSocket_StaticVisuals)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_socket()) {
    mutable_socket()->::CProtoItemSocket::MergeFrom(from.socket());
  }
}

void CProtoItemSocket_StaticVisuals::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CProtoItemSocket_StaticVisuals)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CProtoItemSocket_StaticVisuals::CopyFrom(const CProtoItemSocket_StaticVisuals& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CProtoItemSocket_StaticVisuals)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CAttribute_String::Clear() {
// @@protoc_insertion_point(message_clear_start:CAttribute_String)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!value_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*value_.UnsafeRawStringPointer())->clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CAttribute_String::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CAttribute_String)
  GOOGLE_DCHECK_NE(&from, this);
  const CAttribute_String* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CAttribute_String>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CAttribute_String)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CAttribute_String)
    MergeFrom(*source);
  }
}

void CAttribute_String::MergeFrom(const CAttribute_String& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CAttribute_String)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_value()) {
    set_has_value();
    value_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.value_);
  }
}

void CAttribute_String::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CAttribute_String)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CAttribute_String::CopyFrom(const CAttribute_String& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CAttribute_String)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CWorkshop_GetItemDailyRevenue_Request::Clear() {
// @@protoc_insertion_point(message_clear_start:CWorkshop_GetItemDailyRevenue_Request)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&appid_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&date_end_) -
        reinterpret_cast<char*>(&appid_)) + sizeof(date_end_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CWorkshop_GetItemDailyRevenue_Request::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CWorkshop_GetItemDailyRevenue_Request)
  GOOGLE_DCHECK_NE(&from, this);
  const CWorkshop_GetItemDailyRevenue_Request* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CWorkshop_GetItemDailyRevenue_Request>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CWorkshop_GetItemDailyRevenue_Request)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CWorkshop_GetItemDailyRevenue_Request)
    MergeFrom(*source);
  }
}

void CWorkshop_GetItemDailyRevenue_Request::MergeFrom(const CWorkshop_GetItemDailyRevenue_Request& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CWorkshop_GetItemDailyRevenue_Request)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      appid_ = from.appid_;
    }
    if (cached_has_bits & 0x00000002u) {
      item_id_ = from.item_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      date_start_ = from.date_start_;
    }
    if (cached_has_bits & 0x00000008u) {
      date_end_ = from.date_end_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CWorkshop_GetItemDailyRevenue_Request::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CWorkshop_GetItemDailyRevenue_Request)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CWorkshop_GetItemDailyRevenue_Request::CopyFrom(const CWorkshop_GetItemDailyRevenue_Request& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CWorkshop_GetItemDailyRevenue_Request)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CWorkshop_GetItemDailyRevenue_Response_CountryDailyRevenue::Clear() {
// @@protoc_insertion_point(message_clear_start:CWorkshop_GetItemDailyRevenue_Response.CountryDailyRevenue)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!country_code_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*country_code_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&revenue_usd_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&units_) -
        reinterpret_cast<char*>(&revenue_usd_)) + sizeof(units_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CWorkshop_GetItemDailyRevenue_Response_CountryDailyRevenue::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CWorkshop_GetItemDailyRevenue_Response.CountryDailyRevenue)
  GOOGLE_DCHECK_NE(&from, this);
  const CWorkshop_GetItemDailyRevenue_Response_CountryDailyRevenue* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CWorkshop_GetItemDailyRevenue_Response_CountryDailyRevenue>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CWorkshop_GetItemDailyRevenue_Response.CountryDailyRevenue)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CWorkshop_GetItemDailyRevenue_Response.CountryDailyRevenue)
    MergeFrom(*source);
  }
}

void CWorkshop_GetItemDailyRevenue_Response_CountryDailyRevenue::MergeFrom(const CWorkshop_GetItemDailyRevenue_Response_CountryDailyRevenue& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CWorkshop_GetItemDailyRevenue_Response.CountryDailyRevenue)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_country_code();
      country_code_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.country_code_);
    }
    if (cached_has_bits & 0x00000002u) {
      revenue_usd_ = from.revenue_usd_;
    }
    if (cached_has_bits & 0x00000004u) {
      date_ = from.date_;
    }
    if (cached_has_bits & 0x00000008u) {
      units_ = from.units_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CWorkshop_GetItemDailyRevenue_Response_CountryDailyRevenue::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CWorkshop_GetItemDailyRevenue_Response.CountryDailyRevenue)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CWorkshop_GetItemDailyRevenue_Response_CountryDailyRevenue::CopyFrom(const CWorkshop_GetItemDailyRevenue_Response_CountryDailyRevenue& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CWorkshop_GetItemDailyRevenue_Response.CountryDailyRevenue)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CWorkshop_GetItemDailyRevenue_Response::Clear() {
// @@protoc_insertion_point(message_clear_start:CWorkshop_GetItemDailyRevenue_Response)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  country_revenue_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CWorkshop_GetItemDailyRevenue_Response::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CWorkshop_GetItemDailyRevenue_Response)
  GOOGLE_DCHECK_NE(&from, this);
  const CWorkshop_GetItemDailyRevenue_Response* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CWorkshop_GetItemDailyRevenue_Response>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CWorkshop_GetItemDailyRevenue_Response)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CWorkshop_GetItemDailyRevenue_Response)
    MergeFrom(*source);
  }
}

void CWorkshop_GetItemDailyRevenue_Response::MergeFrom(const CWorkshop_GetItemDailyRevenue_Response& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CWorkshop_GetItemDailyRevenue_Response)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  country_revenue_.MergeFrom(from.country_revenue_);
}

void CWorkshop_GetItemDailyRevenue_Response::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CWorkshop_GetItemDailyRevenue_Response)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CWorkshop_GetItemDailyRevenue_Response::CopyFrom(const CWorkshop_GetItemDailyRevenue_Response& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CWorkshop_GetItemDailyRevenue_Response)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CWorkshop_GetPackageDailyRevenue_Request::Clear() {
// @@protoc_insertion_point(message_clear_start:CWorkshop_GetPackageDailyRevenue_Request)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&packageid_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&date_end_) -
        reinterpret_cast<char*>(&packageid_)) + sizeof(date_end_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CWorkshop_GetPackageDailyRevenue_Request::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CWorkshop_GetPackageDailyRevenue_Request)
  GOOGLE_DCHECK_NE(&from, this);
  const CWorkshop_GetPackageDailyRevenue_Request* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CWorkshop_GetPackageDailyRevenue_Request>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CWorkshop_GetPackageDailyRevenue_Request)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CWorkshop_GetPackageDailyRevenue_Request)
    MergeFrom(*source);
  }
}

void CWorkshop_GetPackageDailyRevenue_Request::MergeFrom(const CWorkshop_GetPackageDailyRevenue_Request& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CWorkshop_GetPackageDailyRevenue_Request)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      packageid_ = from.packageid_;
    }
    if (cached_has_bits & 0x00000002u) {
      date_start_ = from.date_start_;
    }
    if (cached_has_bits & 0x00000004u) {
      date_end_ = from.date_end_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CWorkshop_GetPackageDailyRevenue_Request::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CWorkshop_GetPackageDailyRevenue_Request)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CWorkshop_GetPackageDailyRevenue_Request::CopyFrom(const CWorkshop_GetPackageDailyRevenue_Request& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CWorkshop_GetPackageDailyRevenue_Request)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CWorkshop_GetPackageDailyRevenue_Response_CountryDailyRevenue::Clear() {
// @@protoc_insertion_point(message_clear_start:CWorkshop_GetPackageDailyRevenue_Response.CountryDailyRevenue)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!country_code_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*country_code_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&revenue_usd_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&units_) -
        reinterpret_cast<char*>(&revenue_usd_)) + sizeof(units_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CWorkshop_GetPackageDailyRevenue_Response_CountryDailyRevenue::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CWorkshop_GetPackageDailyRevenue_Response.CountryDailyRevenue)
  GOOGLE_DCHECK_NE(&from, this);
  const CWorkshop_GetPackageDailyRevenue_Response_CountryDailyRevenue* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CWorkshop_GetPackageDailyRevenue_Response_CountryDailyRevenue>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CWorkshop_GetPackageDailyRevenue_Response.CountryDailyRevenue)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CWorkshop_GetPackageDailyRevenue_Response.CountryDailyRevenue)
    MergeFrom(*source);
  }
}

void CWorkshop_GetPackageDailyRevenue_Response_CountryDailyRevenue::MergeFrom(const CWorkshop_GetPackageDailyRevenue_Response_CountryDailyRevenue& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CWorkshop_GetPackageDailyRevenue_Response.CountryDailyRevenue)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_country_code();
      country_code_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.country_code_);
    }
    if (cached_has_bits & 0x00000002u) {
      revenue_usd_ = from.revenue_usd_;
    }
    if (cached_has_bits & 0x00000004u) {
      date_ = from.date_;
    }
    if (cached_has_bits & 0x00000008u) {
      units_ = from.units_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CWorkshop_GetPackageDailyRevenue_Response_CountryDailyRevenue::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CWorkshop_GetPackageDailyRevenue_Response.CountryDailyRevenue)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CWorkshop_GetPackageDailyRevenue_Response_CountryDailyRevenue::CopyFrom(const CWorkshop_GetPackageDailyRevenue_Response_CountryDailyRevenue& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CWorkshop_GetPackageDailyRevenue_Response.CountryDailyRevenue)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CWorkshop_GetPackageDailyRevenue_Response::Clear() {
// @@protoc_insertion_point(message_clear_start:CWorkshop_GetPackageDailyRevenue_Response)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  country_revenue_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CWorkshop_GetPackageDailyRevenue_Response::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CWorkshop_GetPackageDailyRevenue_Response)
  GOOGLE_DCHECK_NE(&from, this);
  const CWorkshop_GetPackageDailyRevenue_Response* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CWorkshop_GetPackageDailyRevenue_Response>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CWorkshop_GetPackageDailyRevenue_Response)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CWorkshop_GetPackageDailyRevenue_Response)
    MergeFrom(*source);
  }
}

void CWorkshop_GetPackageDailyRevenue_Response::MergeFrom(const CWorkshop_GetPackageDailyRevenue_Response& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CWorkshop_GetPackageDailyRevenue_Response)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  country_revenue_.MergeFrom(from.country_revenue_);
}

void CWorkshop_GetPackageDailyRevenue_Response::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CWorkshop_GetPackageDailyRevenue_Response)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CWorkshop_GetPackageDailyRevenue_Response::CopyFrom(const CWorkshop_GetPackageDailyRevenue_Response& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CWorkshop_GetPackageDailyRevenue_Response)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgSQLGCToGCGrantBackpackSlots::Clear() {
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

void CMsgSQLGCToGCGrantBackpackSlots::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgSQLGCToGCGrantBackpackSlots::MergeFrom(const CMsgSQLGCToGCGrantBackpackSlots& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgSQLGCToGCGrantBackpackSlots)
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
      add_slots_ = from.add_slots_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgSQLGCToGCGrantBackpackSlots::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgSQLGCToGCGrantBackpackSlots)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgSQLGCToGCGrantBackpackSlots::CopyFrom(const CMsgSQLGCToGCGrantBackpackSlots& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgSQLGCToGCGrantBackpackSlots)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
