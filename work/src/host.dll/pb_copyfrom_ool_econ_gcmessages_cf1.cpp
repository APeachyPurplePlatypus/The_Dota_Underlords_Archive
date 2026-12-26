// src: RTTI (protoc 3.5.1 econ_gcmessages.proto CopyFrom with out-of-line typed MergeFrom)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/econ_gcmessages.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CMsgClientToGCUnlockCrateResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCUnlockCrateResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  granted_items_.Clear();
  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCUnlockCrateResponse::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgClientToGCUnlockCrateResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUnlockCrateResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCUnlockCrateResponse_Item::Clear() {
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

inline void CMsgClientToGCUnlockCrateResponse_Item::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgClientToGCUnlockCrateResponse_Item::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUnlockCrateResponse.Item)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCUnlockItemStyle::Clear() {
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

inline void CMsgClientToGCUnlockItemStyle::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgClientToGCUnlockItemStyle::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUnlockItemStyle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCUnlockItemStyleResponse::Clear() {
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

inline void CMsgClientToGCUnlockItemStyleResponse::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgClientToGCUnlockItemStyleResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUnlockItemStyleResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCUnpackBundle::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCUnpackBundle)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCUnpackBundle::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgClientToGCUnpackBundle::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUnpackBundle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCUnpackBundleResponse::Clear() {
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

inline void CMsgClientToGCUnpackBundleResponse::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgClientToGCUnpackBundleResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUnpackBundleResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCUnwrapGift::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCUnwrapGift)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCUnwrapGift::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgClientToGCUnwrapGift::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCUnwrapGift)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCWrapAndDeliverGift::Clear() {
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

inline void CMsgClientToGCWrapAndDeliverGift::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgClientToGCWrapAndDeliverGift::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCWrapAndDeliverGift)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCWrapAndDeliverGiftResponse::Clear() {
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

inline void CMsgClientToGCWrapAndDeliverGiftResponse::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgClientToGCWrapAndDeliverGiftResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCWrapAndDeliverGiftResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgCraftStatue::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCraftStatue)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!sequencename_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*sequencename_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!description_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*description_.UnsafeRawStringPointer())->clear();
    }
  }
  if (cached_has_bits & 60u) {
    ::memset(&heroid_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&pedestal_itemdef_) -
        reinterpret_cast<char*>(&heroid_)) + sizeof(pedestal_itemdef_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgCraftStatue::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCraftStatue)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCraftStatue* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCraftStatue>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCraftStatue)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCraftStatue)
    MergeFrom(*source);
  }
}

void CMsgCraftStatue::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCraftStatue)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgCraftingResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgCraftingResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_ids_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgCraftingResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgCraftingResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgCraftingResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgCraftingResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgCraftingResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgCraftingResponse)
    MergeFrom(*source);
  }
}

void CMsgCraftingResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgCraftingResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgDevNewItemRequest::Clear() {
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

inline void CMsgDevNewItemRequest::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgDevNewItemRequest::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgDevNewItemRequest)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgDevNewItemRequestResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgDevNewItemRequestResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  success_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgDevNewItemRequestResponse::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgDevNewItemRequestResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgDevNewItemRequestResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgDevUnlockAllItemStyles::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgDevUnlockAllItemStyles)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgDevUnlockAllItemStyles::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgDevUnlockAllItemStyles::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgDevUnlockAllItemStyles)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgDevUnlockAllItemStylesResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgDevUnlockAllItemStylesResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  success_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgDevUnlockAllItemStylesResponse::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgDevUnlockAllItemStylesResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgDevUnlockAllItemStylesResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgEconPlayerStrangeCountAdjustment::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgEconPlayerStrangeCountAdjustment)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  strange_count_adjustments_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&turbo_mode_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(turbo_mode_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgEconPlayerStrangeCountAdjustment::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgEconPlayerStrangeCountAdjustment)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgEconPlayerStrangeCountAdjustment* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgEconPlayerStrangeCountAdjustment>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgEconPlayerStrangeCountAdjustment)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgEconPlayerStrangeCountAdjustment)
    MergeFrom(*source);
  }
}

void CMsgEconPlayerStrangeCountAdjustment::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgEconPlayerStrangeCountAdjustment)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgEconPlayerStrangeCountAdjustment_CStrangeCountAdjustment::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgEconPlayerStrangeCountAdjustment.CStrangeCountAdjustment)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&adjustment_) -
        reinterpret_cast<char*>(&item_id_)) + sizeof(adjustment_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgEconPlayerStrangeCountAdjustment_CStrangeCountAdjustment::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgEconPlayerStrangeCountAdjustment.CStrangeCountAdjustment)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgEconPlayerStrangeCountAdjustment_CStrangeCountAdjustment* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgEconPlayerStrangeCountAdjustment_CStrangeCountAdjustment>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgEconPlayerStrangeCountAdjustment.CStrangeCountAdjustment)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgEconPlayerStrangeCountAdjustment.CStrangeCountAdjustment)
    MergeFrom(*source);
  }
}

void CMsgEconPlayerStrangeCountAdjustment_CStrangeCountAdjustment::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgEconPlayerStrangeCountAdjustment.CStrangeCountAdjustment)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCAddGiftItem::Clear() {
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

inline void CMsgGCAddGiftItem::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgGCAddGiftItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCAddGiftItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCEconSQLWorkItemEmbeddedRollbackData::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCEconSQLWorkItemEmbeddedRollbackData)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&deleted_item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&expected_audit_action_) -
        reinterpret_cast<char*>(&deleted_item_id_)) + sizeof(expected_audit_action_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCEconSQLWorkItemEmbeddedRollbackData::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCEconSQLWorkItemEmbeddedRollbackData)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCEconSQLWorkItemEmbeddedRollbackData* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCEconSQLWorkItemEmbeddedRollbackData>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCEconSQLWorkItemEmbeddedRollbackData)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCEconSQLWorkItemEmbeddedRollbackData)
    MergeFrom(*source);
  }
}

void CMsgGCEconSQLWorkItemEmbeddedRollbackData::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCEconSQLWorkItemEmbeddedRollbackData)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCGetAccountSubscriptionItem::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCGetAccountSubscriptionItem)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  account_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCGetAccountSubscriptionItem::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgGCGetAccountSubscriptionItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCGetAccountSubscriptionItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCGetAccountSubscriptionItemResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCGetAccountSubscriptionItemResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  def_index_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCGetAccountSubscriptionItemResponse::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgGCGetAccountSubscriptionItemResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCGetAccountSubscriptionItemResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCPartnerBalanceRequest::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCPartnerBalanceRequest)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCPartnerBalanceRequest::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCPartnerBalanceRequest)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCPartnerBalanceRequest* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCPartnerBalanceRequest>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCPartnerBalanceRequest)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCPartnerBalanceRequest)
    MergeFrom(*source);
  }
}

void CMsgGCPartnerBalanceRequest::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCPartnerBalanceRequest)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCPartnerBalanceResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCPartnerBalanceResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    balance_ = 0u;
    result_ = 1;
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCPartnerBalanceResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCPartnerBalanceResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCPartnerBalanceResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCPartnerBalanceResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCPartnerBalanceResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCPartnerBalanceResponse)
    MergeFrom(*source);
  }
}

void CMsgGCPartnerBalanceResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCPartnerBalanceResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCPartnerRechargeRedirectURLRequest::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCPartnerRechargeRedirectURLRequest)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  line_items_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCPartnerRechargeRedirectURLRequest::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCPartnerRechargeRedirectURLRequest)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCPartnerRechargeRedirectURLRequest* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCPartnerRechargeRedirectURLRequest>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCPartnerRechargeRedirectURLRequest)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCPartnerRechargeRedirectURLRequest)
    MergeFrom(*source);
  }
}

void CMsgGCPartnerRechargeRedirectURLRequest::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCPartnerRechargeRedirectURLRequest)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCPartnerRechargeRedirectURLResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCPartnerRechargeRedirectURLResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!url_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*url_.UnsafeRawStringPointer())->clear();
    }
    result_ = 1;
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCPartnerRechargeRedirectURLResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCPartnerRechargeRedirectURLResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCPartnerRechargeRedirectURLResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCPartnerRechargeRedirectURLResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCPartnerRechargeRedirectURLResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCPartnerRechargeRedirectURLResponse)
    MergeFrom(*source);
  }
}

void CMsgGCPartnerRechargeRedirectURLResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCPartnerRechargeRedirectURLResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCRequestStoreSalesData::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCRequestStoreSalesData)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&version_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&currency_) -
        reinterpret_cast<char*>(&version_)) + sizeof(currency_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCRequestStoreSalesData::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCRequestStoreSalesData)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCRequestStoreSalesData* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCRequestStoreSalesData>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCRequestStoreSalesData)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCRequestStoreSalesData)
    MergeFrom(*source);
  }
}

void CMsgGCRequestStoreSalesData::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCRequestStoreSalesData)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCRequestStoreSalesDataResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCRequestStoreSalesDataResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  sale_price_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&version_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&expiration_time_) -
        reinterpret_cast<char*>(&version_)) + sizeof(expiration_time_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCRequestStoreSalesDataResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCRequestStoreSalesDataResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCRequestStoreSalesDataResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCRequestStoreSalesDataResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCRequestStoreSalesDataResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCRequestStoreSalesDataResponse)
    MergeFrom(*source);
  }
}

void CMsgGCRequestStoreSalesDataResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCRequestStoreSalesDataResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCRequestStoreSalesDataResponse_Price::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCRequestStoreSalesDataResponse.Price)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&item_def_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&price_) -
        reinterpret_cast<char*>(&item_def_)) + sizeof(price_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCRequestStoreSalesDataResponse_Price::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCRequestStoreSalesDataResponse.Price)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCRequestStoreSalesDataResponse_Price* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCRequestStoreSalesDataResponse_Price>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCRequestStoreSalesDataResponse.Price)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCRequestStoreSalesDataResponse.Price)
    MergeFrom(*source);
  }
}

void CMsgGCRequestStoreSalesDataResponse_Price::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCRequestStoreSalesDataResponse.Price)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCRequestStoreSalesDataUpToDateResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCRequestStoreSalesDataUpToDateResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&version_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&expiration_time_) -
        reinterpret_cast<char*>(&version_)) + sizeof(expiration_time_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCRequestStoreSalesDataUpToDateResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCRequestStoreSalesDataUpToDateResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCRequestStoreSalesDataUpToDateResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCRequestStoreSalesDataUpToDateResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCRequestStoreSalesDataUpToDateResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCRequestStoreSalesDataUpToDateResponse)
    MergeFrom(*source);
  }
}

void CMsgGCRequestStoreSalesDataUpToDateResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCRequestStoreSalesDataUpToDateResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCSetItemPosition::Clear() {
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

inline void CMsgGCSetItemPosition::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgGCSetItemPosition::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCSetItemPosition)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
