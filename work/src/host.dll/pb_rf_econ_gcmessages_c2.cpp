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

void CMsgClientToGCLookupAccountName::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCLookupAccountName)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  account_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgClientToGCLookupAccountName::MergeFrom(const CMsgClientToGCLookupAccountName& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCLookupAccountName)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_account_id()) {
    set_account_id(from.account_id());
  }
}

void CMsgClientToGCLookupAccountName::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCLookupAccountName)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCLookupAccountName::CopyFrom(const CMsgClientToGCLookupAccountName& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCLookupAccountName)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCLookupAccountNameResponse::Clear() {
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

void CMsgClientToGCLookupAccountNameResponse::MergeFrom(const CMsgClientToGCLookupAccountNameResponse& from) {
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

void CMsgClientToGCLookupAccountNameResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCLookupAccountNameResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCLookupAccountNameResponse::CopyFrom(const CMsgClientToGCLookupAccountNameResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCLookupAccountNameResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateStaticRecipe_Item::Clear() {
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

void CMsgClientToGCCreateStaticRecipe_Item::MergeFrom(const CMsgClientToGCCreateStaticRecipe_Item& from) {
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

void CMsgClientToGCCreateStaticRecipe_Item::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateStaticRecipe.Item)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateStaticRecipe_Item::CopyFrom(const CMsgClientToGCCreateStaticRecipe_Item& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCCreateStaticRecipe.Item)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateStaticRecipe::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCreateStaticRecipe)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  items_.Clear();
  recipe_def_index_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgClientToGCCreateStaticRecipe::MergeFrom(const CMsgClientToGCCreateStaticRecipe& from) {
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

void CMsgClientToGCCreateStaticRecipe::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateStaticRecipe)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateStaticRecipe::CopyFrom(const CMsgClientToGCCreateStaticRecipe& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCCreateStaticRecipe)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateStaticRecipeResponse_OutputItem::Clear() {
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

void CMsgClientToGCCreateStaticRecipeResponse_OutputItem::MergeFrom(const CMsgClientToGCCreateStaticRecipeResponse_OutputItem& from) {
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

void CMsgClientToGCCreateStaticRecipeResponse_OutputItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateStaticRecipeResponse.OutputItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateStaticRecipeResponse_OutputItem::CopyFrom(const CMsgClientToGCCreateStaticRecipeResponse_OutputItem& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCCreateStaticRecipeResponse.OutputItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateStaticRecipeResponse_InputError::Clear() {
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

void CMsgClientToGCCreateStaticRecipeResponse_InputError::MergeFrom(const CMsgClientToGCCreateStaticRecipeResponse_InputError& from) {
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

void CMsgClientToGCCreateStaticRecipeResponse_InputError::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateStaticRecipeResponse.InputError)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateStaticRecipeResponse_InputError::CopyFrom(const CMsgClientToGCCreateStaticRecipeResponse_InputError& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCCreateStaticRecipeResponse.InputError)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateStaticRecipeResponse_AdditionalOutput::Clear() {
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

void CMsgClientToGCCreateStaticRecipeResponse_AdditionalOutput::MergeFrom(const CMsgClientToGCCreateStaticRecipeResponse_AdditionalOutput& from) {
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

void CMsgClientToGCCreateStaticRecipeResponse_AdditionalOutput::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateStaticRecipeResponse.AdditionalOutput)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateStaticRecipeResponse_AdditionalOutput::CopyFrom(const CMsgClientToGCCreateStaticRecipeResponse_AdditionalOutput& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCCreateStaticRecipeResponse.AdditionalOutput)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateStaticRecipeResponse::Clear() {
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

void CMsgClientToGCCreateStaticRecipeResponse::MergeFrom(const CMsgClientToGCCreateStaticRecipeResponse& from) {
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

void CMsgClientToGCCreateStaticRecipeResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateStaticRecipeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateStaticRecipeResponse::CopyFrom(const CMsgClientToGCCreateStaticRecipeResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCCreateStaticRecipeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgProcessTransactionOrder_Item::Clear() {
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

void CMsgProcessTransactionOrder_Item::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgProcessTransactionOrder_Item::MergeFrom(const CMsgProcessTransactionOrder_Item& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgProcessTransactionOrder.Item)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_category_desc();
      category_desc_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.category_desc_);
    }
    if (cached_has_bits & 0x00000002u) {
      item_def_index_ = from.item_def_index_;
    }
    if (cached_has_bits & 0x00000004u) {
      item_price_ = from.item_price_;
    }
    if (cached_has_bits & 0x00000008u) {
      quantity_ = from.quantity_;
    }
    if (cached_has_bits & 0x00000010u) {
      store_purchase_type_ = from.store_purchase_type_;
    }
    if (cached_has_bits & 0x00000020u) {
      source_reference_id_ = from.source_reference_id_;
    }
    if (cached_has_bits & 0x00000040u) {
      parent_stack_index_ = from.parent_stack_index_;
    }
    if (cached_has_bits & 0x00000080u) {
      default_price_ = from.default_price_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 0x00000100u) {
    set_is_user_facing(from.is_user_facing());
  }
}

void CMsgProcessTransactionOrder_Item::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgProcessTransactionOrder.Item)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgProcessTransactionOrder_Item::CopyFrom(const CMsgProcessTransactionOrder_Item& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgProcessTransactionOrder.Item)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgProcessTransactionOrder::Clear() {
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

void CMsgProcessTransactionOrder::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgProcessTransactionOrder::MergeFrom(const CMsgProcessTransactionOrder& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgProcessTransactionOrder)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  items_.MergeFrom(from.items_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      txn_id_ = from.txn_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      steam_txn_id_ = from.steam_txn_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      partner_txn_id_ = from.partner_txn_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      steam_id_ = from.steam_id_;
    }
    if (cached_has_bits & 0x00000010u) {
      watermark_ = from.watermark_;
    }
    if (cached_has_bits & 0x00000020u) {
      time_stamp_ = from.time_stamp_;
    }
    if (cached_has_bits & 0x00000040u) {
      purchase_report_status_ = from.purchase_report_status_;
    }
    if (cached_has_bits & 0x00000080u) {
      currency_ = from.currency_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgProcessTransactionOrder::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgProcessTransactionOrder)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgProcessTransactionOrder::CopyFrom(const CMsgProcessTransactionOrder& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgProcessTransactionOrder)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCStoreProcessCDKeyTransaction::Clear() {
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

void CMsgGCToGCStoreProcessCDKeyTransaction::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgGCToGCStoreProcessCDKeyTransaction::MergeFrom(const CMsgGCToGCStoreProcessCDKeyTransaction& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCStoreProcessCDKeyTransaction)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_order()->::CMsgProcessTransactionOrder::MergeFrom(from.order());
    }
    if (cached_has_bits & 0x00000002u) {
      reason_code_ = from.reason_code_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToGCStoreProcessCDKeyTransaction::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCStoreProcessCDKeyTransaction)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCStoreProcessCDKeyTransaction::CopyFrom(const CMsgGCToGCStoreProcessCDKeyTransaction& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCStoreProcessCDKeyTransaction)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCStoreProcessCDKeyTransactionResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCStoreProcessCDKeyTransactionResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  success_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToGCStoreProcessCDKeyTransactionResponse::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgGCToGCStoreProcessCDKeyTransactionResponse::MergeFrom(const CMsgGCToGCStoreProcessCDKeyTransactionResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCStoreProcessCDKeyTransactionResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_success()) {
    set_success(from.success());
  }
}

void CMsgGCToGCStoreProcessCDKeyTransactionResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCStoreProcessCDKeyTransactionResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCStoreProcessCDKeyTransactionResponse::CopyFrom(const CMsgGCToGCStoreProcessCDKeyTransactionResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCStoreProcessCDKeyTransactionResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCStoreProcessSettlement::Clear() {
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

void CMsgGCToGCStoreProcessSettlement::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgGCToGCStoreProcessSettlement::MergeFrom(const CMsgGCToGCStoreProcessSettlement& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCStoreProcessSettlement)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_order()->::CMsgProcessTransactionOrder::MergeFrom(from.order());
    }
    if (cached_has_bits & 0x00000002u) {
      partner_ = from.partner_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToGCStoreProcessSettlement::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCStoreProcessSettlement)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCStoreProcessSettlement::CopyFrom(const CMsgGCToGCStoreProcessSettlement& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCStoreProcessSettlement)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCStoreProcessSettlementResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCStoreProcessSettlementResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  success_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToGCStoreProcessSettlementResponse::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgGCToGCStoreProcessSettlementResponse::MergeFrom(const CMsgGCToGCStoreProcessSettlementResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCStoreProcessSettlementResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_success()) {
    set_success(from.success());
  }
}

void CMsgGCToGCStoreProcessSettlementResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCStoreProcessSettlementResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCStoreProcessSettlementResponse::CopyFrom(const CMsgGCToGCStoreProcessSettlementResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCStoreProcessSettlementResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCBroadcastConsoleCommand::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCBroadcastConsoleCommand)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!con_command_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*con_command_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!output_initiator_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*output_initiator_.UnsafeRawStringPointer())->clear();
    }
  }
  if (cached_has_bits & 12u) {
    ::memset(&report_output_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&sending_gc_) -
        reinterpret_cast<char*>(&report_output_)) + sizeof(sending_gc_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToGCBroadcastConsoleCommand::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCBroadcastConsoleCommand)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCBroadcastConsoleCommand* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCBroadcastConsoleCommand>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCBroadcastConsoleCommand)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCBroadcastConsoleCommand)
    MergeFrom(*source);
  }
}

void CMsgGCToGCBroadcastConsoleCommand::MergeFrom(const CMsgGCToGCBroadcastConsoleCommand& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCBroadcastConsoleCommand)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_con_command();
      con_command_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.con_command_);
    }
    if (cached_has_bits & 0x00000002u) {
      set_has_output_initiator();
      output_initiator_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.output_initiator_);
    }
    if (cached_has_bits & 0x00000004u) {
      report_output_ = from.report_output_;
    }
    if (cached_has_bits & 0x00000008u) {
      sending_gc_ = from.sending_gc_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToGCBroadcastConsoleCommand::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCBroadcastConsoleCommand)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCBroadcastConsoleCommand::CopyFrom(const CMsgGCToGCBroadcastConsoleCommand& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCBroadcastConsoleCommand)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCConsoleOutput_OutputLine::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCConsoleOutput.OutputLine)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!text_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*text_.UnsafeRawStringPointer())->clear();
  }
  spew_level_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToGCConsoleOutput_OutputLine::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCConsoleOutput.OutputLine)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCConsoleOutput_OutputLine* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCConsoleOutput_OutputLine>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCConsoleOutput.OutputLine)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCConsoleOutput.OutputLine)
    MergeFrom(*source);
  }
}

void CMsgGCToGCConsoleOutput_OutputLine::MergeFrom(const CMsgGCToGCConsoleOutput_OutputLine& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCConsoleOutput.OutputLine)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_text();
      text_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.text_);
    }
    if (cached_has_bits & 0x00000002u) {
      spew_level_ = from.spew_level_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToGCConsoleOutput_OutputLine::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCConsoleOutput.OutputLine)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCConsoleOutput_OutputLine::CopyFrom(const CMsgGCToGCConsoleOutput_OutputLine& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCConsoleOutput.OutputLine)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCConsoleOutput::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCConsoleOutput)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  msgs_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!initiator_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*initiator_.UnsafeRawStringPointer())->clear();
  }
  sending_gc_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToGCConsoleOutput::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCConsoleOutput)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCConsoleOutput* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCConsoleOutput>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCConsoleOutput)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCConsoleOutput)
    MergeFrom(*source);
  }
}

void CMsgGCToGCConsoleOutput::MergeFrom(const CMsgGCToGCConsoleOutput& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCConsoleOutput)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  msgs_.MergeFrom(from.msgs_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_initiator();
      initiator_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.initiator_);
    }
    if (cached_has_bits & 0x00000002u) {
      sending_gc_ = from.sending_gc_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToGCConsoleOutput::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCConsoleOutput)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCConsoleOutput::CopyFrom(const CMsgGCToGCConsoleOutput& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCConsoleOutput)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgItemAges_MaxItemIDTimestamp::Clear() {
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

void CMsgItemAges_MaxItemIDTimestamp::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgItemAges_MaxItemIDTimestamp::MergeFrom(const CMsgItemAges_MaxItemIDTimestamp& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgItemAges.MaxItemIDTimestamp)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      max_item_id_ = from.max_item_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      timestamp_ = from.timestamp_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgItemAges_MaxItemIDTimestamp::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgItemAges.MaxItemIDTimestamp)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgItemAges_MaxItemIDTimestamp::CopyFrom(const CMsgItemAges_MaxItemIDTimestamp& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgItemAges.MaxItemIDTimestamp)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgItemAges::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgItemAges)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  max_item_id_timestamps_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgItemAges::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgItemAges::MergeFrom(const CMsgItemAges& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgItemAges)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  max_item_id_timestamps_.MergeFrom(from.max_item_id_timestamps_);
}

void CMsgItemAges::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgItemAges)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgItemAges::CopyFrom(const CMsgItemAges& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgItemAges)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCInternalTestMsg::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCInternalTestMsg)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!message_body_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*message_body_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 126u) {
    ::memset(&sender_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&message_id_) -
        reinterpret_cast<char*>(&sender_id_)) + sizeof(message_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToGCInternalTestMsg::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCInternalTestMsg)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCInternalTestMsg* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCInternalTestMsg>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCInternalTestMsg)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCInternalTestMsg)
    MergeFrom(*source);
  }
}

void CMsgGCToGCInternalTestMsg::MergeFrom(const CMsgGCToGCInternalTestMsg& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCInternalTestMsg)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 127u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_message_body();
      message_body_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.message_body_);
    }
    if (cached_has_bits & 0x00000002u) {
      sender_id_ = from.sender_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      sending_gc_ = from.sending_gc_;
    }
    if (cached_has_bits & 0x00000008u) {
      context_ = from.context_;
    }
    if (cached_has_bits & 0x00000010u) {
      job_id_source_ = from.job_id_source_;
    }
    if (cached_has_bits & 0x00000020u) {
      job_id_target_ = from.job_id_target_;
    }
    if (cached_has_bits & 0x00000040u) {
      message_id_ = from.message_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToGCInternalTestMsg::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCInternalTestMsg)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCInternalTestMsg::CopyFrom(const CMsgGCToGCInternalTestMsg& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCInternalTestMsg)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCClientServerVersionsUpdated::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCClientServerVersionsUpdated)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&client_min_allowed_version_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&what_changed_) -
        reinterpret_cast<char*>(&client_min_allowed_version_)) + sizeof(what_changed_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToGCClientServerVersionsUpdated::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCClientServerVersionsUpdated)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCClientServerVersionsUpdated* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCClientServerVersionsUpdated>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCClientServerVersionsUpdated)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCClientServerVersionsUpdated)
    MergeFrom(*source);
  }
}

void CMsgGCToGCClientServerVersionsUpdated::MergeFrom(const CMsgGCToGCClientServerVersionsUpdated& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCClientServerVersionsUpdated)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      client_min_allowed_version_ = from.client_min_allowed_version_;
    }
    if (cached_has_bits & 0x00000002u) {
      client_active_version_ = from.client_active_version_;
    }
    if (cached_has_bits & 0x00000004u) {
      server_active_version_ = from.server_active_version_;
    }
    if (cached_has_bits & 0x00000008u) {
      server_deployed_version_ = from.server_deployed_version_;
    }
    if (cached_has_bits & 0x00000010u) {
      what_changed_ = from.what_changed_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToGCClientServerVersionsUpdated::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCClientServerVersionsUpdated)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCClientServerVersionsUpdated::CopyFrom(const CMsgGCToGCClientServerVersionsUpdated& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCClientServerVersionsUpdated)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCBroadcastMessageFromSub::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCBroadcastMessageFromSub)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  account_id_list_.Clear();
  steam_id_list_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!serialized_msg_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*serialized_msg_.UnsafeRawStringPointer())->clear();
  }
  msg_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToGCBroadcastMessageFromSub::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCBroadcastMessageFromSub)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCBroadcastMessageFromSub* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCBroadcastMessageFromSub>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCBroadcastMessageFromSub)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCBroadcastMessageFromSub)
    MergeFrom(*source);
  }
}

void CMsgGCToGCBroadcastMessageFromSub::MergeFrom(const CMsgGCToGCBroadcastMessageFromSub& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCBroadcastMessageFromSub)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  account_id_list_.MergeFrom(from.account_id_list_);
  steam_id_list_.MergeFrom(from.steam_id_list_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_serialized_msg();
      serialized_msg_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.serialized_msg_);
    }
    if (cached_has_bits & 0x00000002u) {
      msg_id_ = from.msg_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToGCBroadcastMessageFromSub::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCBroadcastMessageFromSub)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCBroadcastMessageFromSub::CopyFrom(const CMsgGCToGCBroadcastMessageFromSub& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCBroadcastMessageFromSub)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToClientCurrencyPricePoints_Currency::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToClientCurrencyPricePoints.Currency)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  currency_price_.Clear();
  currency_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToClientCurrencyPricePoints_Currency::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToClientCurrencyPricePoints.Currency)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToClientCurrencyPricePoints_Currency* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToClientCurrencyPricePoints_Currency>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToClientCurrencyPricePoints.Currency)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToClientCurrencyPricePoints.Currency)
    MergeFrom(*source);
  }
}

void CMsgGCToClientCurrencyPricePoints_Currency::MergeFrom(const CMsgGCToClientCurrencyPricePoints_Currency& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToClientCurrencyPricePoints.Currency)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  currency_price_.MergeFrom(from.currency_price_);
  if (from.has_currency_id()) {
    set_currency_id(from.currency_id());
  }
}

void CMsgGCToClientCurrencyPricePoints_Currency::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToClientCurrencyPricePoints.Currency)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToClientCurrencyPricePoints_Currency::CopyFrom(const CMsgGCToClientCurrencyPricePoints_Currency& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToClientCurrencyPricePoints.Currency)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToClientCurrencyPricePoints::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToClientCurrencyPricePoints)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  price_key_.Clear();
  currencies_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToClientCurrencyPricePoints::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToClientCurrencyPricePoints)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToClientCurrencyPricePoints* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToClientCurrencyPricePoints>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToClientCurrencyPricePoints)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToClientCurrencyPricePoints)
    MergeFrom(*source);
  }
}

void CMsgGCToClientCurrencyPricePoints::MergeFrom(const CMsgGCToClientCurrencyPricePoints& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToClientCurrencyPricePoints)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  price_key_.MergeFrom(from.price_key_);
  currencies_.MergeFrom(from.currencies_);
}

void CMsgGCToClientCurrencyPricePoints::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToClientCurrencyPricePoints)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToClientCurrencyPricePoints::CopyFrom(const CMsgGCToClientCurrencyPricePoints& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToClientCurrencyPricePoints)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgBannedWordList::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgBannedWordList)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  banned_words_.Clear();
  version_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgBannedWordList::MergeFrom(const CMsgBannedWordList& from) {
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

void CMsgBannedWordList::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgBannedWordList)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgBannedWordList::CopyFrom(const CMsgBannedWordList& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgBannedWordList)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CEcon_FlushInventoryCache_Request::Clear() {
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

void CEcon_FlushInventoryCache_Request::MergeFrom(const CEcon_FlushInventoryCache_Request& from) {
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

void CEcon_FlushInventoryCache_Request::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CEcon_FlushInventoryCache_Request)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CEcon_FlushInventoryCache_Request::CopyFrom(const CEcon_FlushInventoryCache_Request& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CEcon_FlushInventoryCache_Request)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CEcon_FlushInventoryCache_Response::Clear() {
// @@protoc_insertion_point(message_clear_start:CEcon_FlushInventoryCache_Response)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  success_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CEcon_FlushInventoryCache_Response::MergeFrom(const CEcon_FlushInventoryCache_Response& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CEcon_FlushInventoryCache_Response)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_success()) {
    set_success(from.success());
  }
}

void CEcon_FlushInventoryCache_Response::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CEcon_FlushInventoryCache_Response)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CEcon_FlushInventoryCache_Response::CopyFrom(const CEcon_FlushInventoryCache_Response& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CEcon_FlushInventoryCache_Response)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCFlushSteamInventoryCache_Key::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCFlushSteamInventoryCache.Key)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&steamid_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&contextid_) -
        reinterpret_cast<char*>(&steamid_)) + sizeof(contextid_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToGCFlushSteamInventoryCache_Key::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCFlushSteamInventoryCache.Key)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCFlushSteamInventoryCache_Key* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCFlushSteamInventoryCache_Key>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCFlushSteamInventoryCache.Key)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCFlushSteamInventoryCache.Key)
    MergeFrom(*source);
  }
}

void CMsgGCToGCFlushSteamInventoryCache_Key::MergeFrom(const CMsgGCToGCFlushSteamInventoryCache_Key& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCFlushSteamInventoryCache.Key)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      steamid_ = from.steamid_;
    }
    if (cached_has_bits & 0x00000002u) {
      contextid_ = from.contextid_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToGCFlushSteamInventoryCache_Key::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCFlushSteamInventoryCache.Key)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCFlushSteamInventoryCache_Key::CopyFrom(const CMsgGCToGCFlushSteamInventoryCache_Key& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCFlushSteamInventoryCache.Key)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCFlushSteamInventoryCache::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCFlushSteamInventoryCache)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  keys_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToGCFlushSteamInventoryCache::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCFlushSteamInventoryCache)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCFlushSteamInventoryCache* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCFlushSteamInventoryCache>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCFlushSteamInventoryCache)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCFlushSteamInventoryCache)
    MergeFrom(*source);
  }
}

void CMsgGCToGCFlushSteamInventoryCache::MergeFrom(const CMsgGCToGCFlushSteamInventoryCache& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCFlushSteamInventoryCache)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  keys_.MergeFrom(from.keys_);
}

void CMsgGCToGCFlushSteamInventoryCache::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCFlushSteamInventoryCache)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCFlushSteamInventoryCache::CopyFrom(const CMsgGCToGCFlushSteamInventoryCache& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCFlushSteamInventoryCache)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCUpdateSubscriptionItems::Clear() {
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

void CMsgGCToGCUpdateSubscriptionItems::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgGCToGCUpdateSubscriptionItems::MergeFrom(const CMsgGCToGCUpdateSubscriptionItems& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCUpdateSubscriptionItems)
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
      always_notify_ = from.always_notify_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToGCUpdateSubscriptionItems::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCUpdateSubscriptionItems)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCUpdateSubscriptionItems::CopyFrom(const CMsgGCToGCUpdateSubscriptionItems& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCUpdateSubscriptionItems)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCSelfPing::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCSelfPing)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  sample_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToGCSelfPing::MergeFrom(const ::google::protobuf::Message& from) {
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

void CMsgGCToGCSelfPing::MergeFrom(const CMsgGCToGCSelfPing& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCSelfPing)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_sample_id()) {
    set_sample_id(from.sample_id());
  }
}

void CMsgGCToGCSelfPing::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCSelfPing)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCSelfPing::CopyFrom(const CMsgGCToGCSelfPing& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCSelfPing)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCGetInfuxIntervalStats::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCGetInfuxIntervalStats)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToGCGetInfuxIntervalStats::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCGetInfuxIntervalStats)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCGetInfuxIntervalStats* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCGetInfuxIntervalStats>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCGetInfuxIntervalStats)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCGetInfuxIntervalStats)
    MergeFrom(*source);
  }
}

void CMsgGCToGCGetInfuxIntervalStats::MergeFrom(const CMsgGCToGCGetInfuxIntervalStats& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCGetInfuxIntervalStats)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgGCToGCGetInfuxIntervalStats::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCGetInfuxIntervalStats)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCGetInfuxIntervalStats::CopyFrom(const CMsgGCToGCGetInfuxIntervalStats& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCGetInfuxIntervalStats)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCGetInfuxIntervalStatsResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCGetInfuxIntervalStatsResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  stat_ids_.Clear();
  stat_total_.Clear();
  stat_samples_.Clear();
  stat_max_.Clear();
  sample_duration_ms_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToGCGetInfuxIntervalStatsResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCGetInfuxIntervalStatsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCGetInfuxIntervalStatsResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCGetInfuxIntervalStatsResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCGetInfuxIntervalStatsResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCGetInfuxIntervalStatsResponse)
    MergeFrom(*source);
  }
}

void CMsgGCToGCGetInfuxIntervalStatsResponse::MergeFrom(const CMsgGCToGCGetInfuxIntervalStatsResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCGetInfuxIntervalStatsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  stat_ids_.MergeFrom(from.stat_ids_);
  stat_total_.MergeFrom(from.stat_total_);
  stat_samples_.MergeFrom(from.stat_samples_);
  stat_max_.MergeFrom(from.stat_max_);
  if (from.has_sample_duration_ms()) {
    set_sample_duration_ms(from.sample_duration_ms());
  }
}

void CMsgGCToGCGetInfuxIntervalStatsResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCGetInfuxIntervalStatsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCGetInfuxIntervalStatsResponse::CopyFrom(const CMsgGCToGCGetInfuxIntervalStatsResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCGetInfuxIntervalStatsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCPurchaseSucceeded::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCPurchaseSucceeded)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToGCPurchaseSucceeded::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCPurchaseSucceeded)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCPurchaseSucceeded* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCPurchaseSucceeded>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCPurchaseSucceeded)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCPurchaseSucceeded)
    MergeFrom(*source);
  }
}

void CMsgGCToGCPurchaseSucceeded::MergeFrom(const CMsgGCToGCPurchaseSucceeded& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCPurchaseSucceeded)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgGCToGCPurchaseSucceeded::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCPurchaseSucceeded)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToGCPurchaseSucceeded::CopyFrom(const CMsgGCToGCPurchaseSucceeded& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToGCPurchaseSucceeded)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CExtraMsgBlock::Clear() {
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

void CExtraMsgBlock::MergeFrom(const CExtraMsgBlock& from) {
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

void CExtraMsgBlock::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CExtraMsgBlock)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CExtraMsgBlock::CopyFrom(const CExtraMsgBlock& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CExtraMsgBlock)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
