// src: RTTI (protoc 3.5.1 econ_gcmessages.proto MergeFrom/CopyFrom batch 0)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/econ_gcmessages.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CAttribute_ItemDynamicRecipeComponent::Clear() {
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

inline void CAttribute_ItemDynamicRecipeComponent::MergeFrom(const CAttribute_ItemDynamicRecipeComponent& from) {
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

void CAttribute_ItemDynamicRecipeComponent::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CAttribute_ItemDynamicRecipeComponent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CAttribute_String::Clear() {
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

inline void CAttribute_String::MergeFrom(const CAttribute_String& from) {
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

void CAttribute_String::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CAttribute_String)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CEcon_FlushInventoryCache_Request::Clear() {
// @@protoc_insertion_point(message_clear_start:CEcon_FlushInventoryCache_Request)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&steamid_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&appid_) -
        reinterpret_cast<char*>(&steamid_)) + sizeof(appid_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CEcon_FlushInventoryCache_Request::MergeFrom(const CEcon_FlushInventoryCache_Request& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CEcon_FlushInventoryCache_Request)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      steamid_ = from.steamid_;
    }
    if (cached_has_bits & 0x00000002u) {
      contextid_ = from.contextid_;
    }
    if (cached_has_bits & 0x00000004u) {
      appid_ = from.appid_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CEcon_FlushInventoryCache_Request::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CEcon_FlushInventoryCache_Request)
  GOOGLE_DCHECK_NE(&from, this);
  const CEcon_FlushInventoryCache_Request* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CEcon_FlushInventoryCache_Request>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CEcon_FlushInventoryCache_Request)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CEcon_FlushInventoryCache_Request)
    MergeFrom(*source);
  }
}

void CEcon_FlushInventoryCache_Request::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CEcon_FlushInventoryCache_Request)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CEcon_FlushInventoryCache_Response::Clear() {
// @@protoc_insertion_point(message_clear_start:CEcon_FlushInventoryCache_Response)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  success_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CEcon_FlushInventoryCache_Response::MergeFrom(const CEcon_FlushInventoryCache_Response& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CEcon_FlushInventoryCache_Response)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_success()) {
    set_success(from.success());
  }
}

void CEcon_FlushInventoryCache_Response::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CEcon_FlushInventoryCache_Response)
  GOOGLE_DCHECK_NE(&from, this);
  const CEcon_FlushInventoryCache_Response* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CEcon_FlushInventoryCache_Response>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CEcon_FlushInventoryCache_Response)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CEcon_FlushInventoryCache_Response)
    MergeFrom(*source);
  }
}

void CEcon_FlushInventoryCache_Response::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CEcon_FlushInventoryCache_Response)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CExtraMsgBlock::Clear() {
// @@protoc_insertion_point(message_clear_start:CExtraMsgBlock)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!contents_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*contents_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&msg_type_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&msg_key_) -
        reinterpret_cast<char*>(&msg_type_)) + sizeof(msg_key_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CExtraMsgBlock::MergeFrom(const CExtraMsgBlock& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CExtraMsgBlock)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_contents();
      contents_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.contents_);
    }
    if (cached_has_bits & 0x00000002u) {
      msg_type_ = from.msg_type_;
    }
    if (cached_has_bits & 0x00000004u) {
      is_compressed_ = from.is_compressed_;
    }
    if (cached_has_bits & 0x00000008u) {
      msg_key_ = from.msg_key_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CExtraMsgBlock::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CExtraMsgBlock)
  GOOGLE_DCHECK_NE(&from, this);
  const CExtraMsgBlock* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CExtraMsgBlock>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CExtraMsgBlock)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CExtraMsgBlock)
    MergeFrom(*source);
  }
}

void CExtraMsgBlock::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CExtraMsgBlock)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CGCStoreRechargeRedirect_LineItem::Clear() {
// @@protoc_insertion_point(message_clear_start:CGCStoreRechargeRedirect_LineItem)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&item_def_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&quantity_) -
        reinterpret_cast<char*>(&item_def_id_)) + sizeof(quantity_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CGCStoreRechargeRedirect_LineItem::MergeFrom(const CGCStoreRechargeRedirect_LineItem& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CGCStoreRechargeRedirect_LineItem)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      item_def_id_ = from.item_def_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      quantity_ = from.quantity_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CGCStoreRechargeRedirect_LineItem::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CGCStoreRechargeRedirect_LineItem)
  GOOGLE_DCHECK_NE(&from, this);
  const CGCStoreRechargeRedirect_LineItem* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CGCStoreRechargeRedirect_LineItem>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CGCStoreRechargeRedirect_LineItem)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CGCStoreRechargeRedirect_LineItem)
    MergeFrom(*source);
  }
}

void CGCStoreRechargeRedirect_LineItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CGCStoreRechargeRedirect_LineItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgAdjustItemEquippedState::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgAdjustItemEquippedState)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&style_index_) -
        reinterpret_cast<char*>(&item_id_)) + sizeof(style_index_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgAdjustItemEquippedState::MergeFrom(const CMsgAdjustItemEquippedState& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgAdjustItemEquippedState)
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
      new_class_ = from.new_class_;
    }
    if (cached_has_bits & 0x00000004u) {
      new_slot_ = from.new_slot_;
    }
    if (cached_has_bits & 0x00000008u) {
      style_index_ = from.style_index_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgAdjustItemEquippedState::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgAdjustItemEquippedState)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgAdjustItemEquippedState* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgAdjustItemEquippedState>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgAdjustItemEquippedState)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgAdjustItemEquippedState)
    MergeFrom(*source);
  }
}

void CMsgAdjustItemEquippedState::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgAdjustItemEquippedState)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgApplyAutograph::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgApplyAutograph)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&autograph_item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&item_item_id_) -
        reinterpret_cast<char*>(&autograph_item_id_)) + sizeof(item_item_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgApplyAutograph::MergeFrom(const CMsgApplyAutograph& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgApplyAutograph)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      autograph_item_id_ = from.autograph_item_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      item_item_id_ = from.item_item_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgApplyAutograph::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgApplyAutograph)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgApplyAutograph* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgApplyAutograph>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgApplyAutograph)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgApplyAutograph)
    MergeFrom(*source);
  }
}

void CMsgApplyAutograph::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgApplyAutograph)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgBannedWordList::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgBannedWordList)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  banned_words_.Clear();
  version_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgBannedWordList::MergeFrom(const CMsgBannedWordList& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgBannedWordList)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  banned_words_.MergeFrom(from.banned_words_);
  if (from.has_version()) {
    set_version(from.version());
  }
}

void CMsgBannedWordList::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgBannedWordList)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgBannedWordList* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgBannedWordList>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgBannedWordList)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgBannedWordList)
    MergeFrom(*source);
  }
}

void CMsgBannedWordList::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgBannedWordList)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCCreateStaticRecipe::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCreateStaticRecipe)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  items_.Clear();
  recipe_def_index_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCCreateStaticRecipe::MergeFrom(const CMsgClientToGCCreateStaticRecipe& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCCreateStaticRecipe)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  items_.MergeFrom(from.items_);
  if (from.has_recipe_def_index()) {
    set_recipe_def_index(from.recipe_def_index());
  }
}

void CMsgClientToGCCreateStaticRecipe::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCCreateStaticRecipe)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCCreateStaticRecipe* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCCreateStaticRecipe>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCCreateStaticRecipe)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCCreateStaticRecipe)
    MergeFrom(*source);
  }
}

void CMsgClientToGCCreateStaticRecipe::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateStaticRecipe)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCCreateStaticRecipeResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCreateStaticRecipeResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  output_items_.Clear();
  input_errors_.Clear();
  additional_outputs_.Clear();
  response_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCCreateStaticRecipeResponse::MergeFrom(const CMsgClientToGCCreateStaticRecipeResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCCreateStaticRecipeResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  output_items_.MergeFrom(from.output_items_);
  input_errors_.MergeFrom(from.input_errors_);
  additional_outputs_.MergeFrom(from.additional_outputs_);
  if (from.has_response()) {
    set_response(from.response());
  }
}

void CMsgClientToGCCreateStaticRecipeResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCCreateStaticRecipeResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCCreateStaticRecipeResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCCreateStaticRecipeResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCCreateStaticRecipeResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCCreateStaticRecipeResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCCreateStaticRecipeResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateStaticRecipeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCCreateStaticRecipeResponse_AdditionalOutput::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCreateStaticRecipeResponse.AdditionalOutput)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&value_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&slot_id_) -
        reinterpret_cast<char*>(&value_)) + sizeof(slot_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCCreateStaticRecipeResponse_AdditionalOutput::MergeFrom(const CMsgClientToGCCreateStaticRecipeResponse_AdditionalOutput& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCCreateStaticRecipeResponse.AdditionalOutput)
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
      slot_id_ = from.slot_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCCreateStaticRecipeResponse_AdditionalOutput::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCCreateStaticRecipeResponse.AdditionalOutput)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCCreateStaticRecipeResponse_AdditionalOutput* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCCreateStaticRecipeResponse_AdditionalOutput>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCCreateStaticRecipeResponse.AdditionalOutput)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCCreateStaticRecipeResponse.AdditionalOutput)
    MergeFrom(*source);
  }
}

void CMsgClientToGCCreateStaticRecipeResponse_AdditionalOutput::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateStaticRecipeResponse.AdditionalOutput)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCCreateStaticRecipeResponse_InputError::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCreateStaticRecipeResponse.InputError)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&slot_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&error_) -
        reinterpret_cast<char*>(&slot_id_)) + sizeof(error_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCCreateStaticRecipeResponse_InputError::MergeFrom(const CMsgClientToGCCreateStaticRecipeResponse_InputError& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCCreateStaticRecipeResponse.InputError)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      slot_id_ = from.slot_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      error_ = from.error_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCCreateStaticRecipeResponse_InputError::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCCreateStaticRecipeResponse.InputError)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCCreateStaticRecipeResponse_InputError* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCCreateStaticRecipeResponse_InputError>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCCreateStaticRecipeResponse.InputError)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCCreateStaticRecipeResponse.InputError)
    MergeFrom(*source);
  }
}

void CMsgClientToGCCreateStaticRecipeResponse_InputError::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateStaticRecipeResponse.InputError)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCCreateStaticRecipeResponse_OutputItem::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCreateStaticRecipeResponse.OutputItem)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&slot_id_) -
        reinterpret_cast<char*>(&item_id_)) + sizeof(slot_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCCreateStaticRecipeResponse_OutputItem::MergeFrom(const CMsgClientToGCCreateStaticRecipeResponse_OutputItem& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCCreateStaticRecipeResponse.OutputItem)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      item_id_ = from.item_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      def_index_ = from.def_index_;
    }
    if (cached_has_bits & 0x00000004u) {
      slot_id_ = from.slot_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCCreateStaticRecipeResponse_OutputItem::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCCreateStaticRecipeResponse.OutputItem)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCCreateStaticRecipeResponse_OutputItem* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCCreateStaticRecipeResponse_OutputItem>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCCreateStaticRecipeResponse.OutputItem)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCCreateStaticRecipeResponse.OutputItem)
    MergeFrom(*source);
  }
}

void CMsgClientToGCCreateStaticRecipeResponse_OutputItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateStaticRecipeResponse.OutputItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCCreateStaticRecipe_Item::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCreateStaticRecipe.Item)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&item_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&slot_id_) -
        reinterpret_cast<char*>(&item_id_)) + sizeof(slot_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCCreateStaticRecipe_Item::MergeFrom(const CMsgClientToGCCreateStaticRecipe_Item& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCCreateStaticRecipe.Item)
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
      slot_id_ = from.slot_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCCreateStaticRecipe_Item::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCCreateStaticRecipe.Item)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCCreateStaticRecipe_Item* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCCreateStaticRecipe_Item>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCCreateStaticRecipe.Item)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCCreateStaticRecipe.Item)
    MergeFrom(*source);
  }
}

void CMsgClientToGCCreateStaticRecipe_Item::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateStaticRecipe.Item)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEquipItems::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEquipItems)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  equips_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEquipItems::MergeFrom(const CMsgClientToGCEquipItems& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEquipItems)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  equips_.MergeFrom(from.equips_);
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

void CMsgClientToGCEquipItems::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEquipItems)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCEquipItemsResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEquipItemsResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  so_cache_version_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCEquipItemsResponse::MergeFrom(const CMsgClientToGCEquipItemsResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEquipItemsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_so_cache_version_id()) {
    set_so_cache_version_id(from.so_cache_version_id());
  }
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

void CMsgClientToGCEquipItemsResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEquipItemsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetGiftPermissions::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetGiftPermissions)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCGetGiftPermissions::MergeFrom(const CMsgClientToGCGetGiftPermissions& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetGiftPermissions)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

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

void CMsgClientToGCGetGiftPermissions::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetGiftPermissions)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetGiftPermissionsResponse::Clear() {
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

inline void CMsgClientToGCGetGiftPermissionsResponse::MergeFrom(const CMsgClientToGCGetGiftPermissionsResponse& from) {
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

void CMsgClientToGCGetGiftPermissionsResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetGiftPermissionsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCGetGiftPermissionsResponse_FriendPermission::Clear() {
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

inline void CMsgClientToGCGetGiftPermissionsResponse_FriendPermission::MergeFrom(const CMsgClientToGCGetGiftPermissionsResponse_FriendPermission& from) {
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

void CMsgClientToGCGetGiftPermissionsResponse_FriendPermission::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetGiftPermissionsResponse.FriendPermission)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCLookupAccountName::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCLookupAccountName)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  account_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCLookupAccountName::MergeFrom(const CMsgClientToGCLookupAccountName& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCLookupAccountName)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_account_id()) {
    set_account_id(from.account_id());
  }
}

void CMsgClientToGCLookupAccountName::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCLookupAccountName)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCLookupAccountName* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCLookupAccountName>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCLookupAccountName)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCLookupAccountName)
    MergeFrom(*source);
  }
}

void CMsgClientToGCLookupAccountName::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCLookupAccountName)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCLookupAccountNameResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCLookupAccountNameResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!account_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*account_name_.UnsafeRawStringPointer())->clear();
  }
  account_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCLookupAccountNameResponse::MergeFrom(const CMsgClientToGCLookupAccountNameResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCLookupAccountNameResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_account_name();
      account_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.account_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      account_id_ = from.account_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCLookupAccountNameResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCLookupAccountNameResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCLookupAccountNameResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCLookupAccountNameResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCLookupAccountNameResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCLookupAccountNameResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCLookupAccountNameResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCLookupAccountNameResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCNameItem::Clear() {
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

inline void CMsgClientToGCNameItem::MergeFrom(const CMsgClientToGCNameItem& from) {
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

void CMsgClientToGCNameItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCNameItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCNameItemResponse::Clear() {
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

inline void CMsgClientToGCNameItemResponse::MergeFrom(const CMsgClientToGCNameItemResponse& from) {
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

void CMsgClientToGCNameItemResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCNameItemResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgClientToGCRemoveItemAttribute::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCRemoveItemAttribute)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgClientToGCRemoveItemAttribute::MergeFrom(const CMsgClientToGCRemoveItemAttribute& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCRemoveItemAttribute)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_item_id()) {
    set_item_id(from.item_id());
  }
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

void CMsgClientToGCRemoveItemAttribute::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCRemoveItemAttribute)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
