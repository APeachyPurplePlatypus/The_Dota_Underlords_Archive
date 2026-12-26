// src: RTTI (protoc 3.5.1 econ_gcmessages.proto MergeFrom/CopyFrom batch 2)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/econ_gcmessages.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CMsgGCGetAccountSubscriptionItemResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCGetAccountSubscriptionItemResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  def_index_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCGetAccountSubscriptionItemResponse::MergeFrom(const CMsgGCGetAccountSubscriptionItemResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCGetAccountSubscriptionItemResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_def_index()) {
    set_def_index(from.def_index());
  }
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

inline void CMsgGCPartnerBalanceRequest::MergeFrom(const CMsgGCPartnerBalanceRequest& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCPartnerBalanceRequest)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgGCPartnerBalanceRequest::MergeFrom(const ::google::protobuf::Message& from) {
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

inline void CMsgGCPartnerBalanceResponse::MergeFrom(const CMsgGCPartnerBalanceResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCPartnerBalanceResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      balance_ = from.balance_;
    }
    if (cached_has_bits & 0x00000002u) {
      result_ = from.result_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCPartnerBalanceResponse::MergeFrom(const ::google::protobuf::Message& from) {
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

inline void CMsgGCPartnerRechargeRedirectURLRequest::MergeFrom(const CMsgGCPartnerRechargeRedirectURLRequest& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCPartnerRechargeRedirectURLRequest)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  line_items_.MergeFrom(from.line_items_);
}

void CMsgGCPartnerRechargeRedirectURLRequest::MergeFrom(const ::google::protobuf::Message& from) {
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

inline void CMsgGCPartnerRechargeRedirectURLResponse::MergeFrom(const CMsgGCPartnerRechargeRedirectURLResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCPartnerRechargeRedirectURLResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_url();
      url_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.url_);
    }
    if (cached_has_bits & 0x00000002u) {
      result_ = from.result_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCPartnerRechargeRedirectURLResponse::MergeFrom(const ::google::protobuf::Message& from) {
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

inline void CMsgGCRequestStoreSalesData::MergeFrom(const CMsgGCRequestStoreSalesData& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCRequestStoreSalesData)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      version_ = from.version_;
    }
    if (cached_has_bits & 0x00000002u) {
      currency_ = from.currency_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCRequestStoreSalesData::MergeFrom(const ::google::protobuf::Message& from) {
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

inline void CMsgGCRequestStoreSalesDataResponse::MergeFrom(const CMsgGCRequestStoreSalesDataResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCRequestStoreSalesDataResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  sale_price_.MergeFrom(from.sale_price_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      version_ = from.version_;
    }
    if (cached_has_bits & 0x00000002u) {
      expiration_time_ = from.expiration_time_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCRequestStoreSalesDataResponse::MergeFrom(const ::google::protobuf::Message& from) {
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

inline void CMsgGCRequestStoreSalesDataResponse_Price::MergeFrom(const CMsgGCRequestStoreSalesDataResponse_Price& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCRequestStoreSalesDataResponse.Price)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      item_def_ = from.item_def_;
    }
    if (cached_has_bits & 0x00000002u) {
      price_ = from.price_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCRequestStoreSalesDataResponse_Price::MergeFrom(const ::google::protobuf::Message& from) {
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

inline void CMsgGCRequestStoreSalesDataUpToDateResponse::MergeFrom(const CMsgGCRequestStoreSalesDataUpToDateResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCRequestStoreSalesDataUpToDateResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      version_ = from.version_;
    }
    if (cached_has_bits & 0x00000002u) {
      expiration_time_ = from.expiration_time_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCRequestStoreSalesDataUpToDateResponse::MergeFrom(const ::google::protobuf::Message& from) {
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

inline void CMsgGCSetItemPosition::MergeFrom(const CMsgGCSetItemPosition& from) {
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

void CMsgGCSetItemPosition::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCSetItemPosition)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToClientCurrencyPricePoints::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToClientCurrencyPricePoints)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  price_key_.Clear();
  currencies_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToClientCurrencyPricePoints::MergeFrom(const CMsgGCToClientCurrencyPricePoints& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToClientCurrencyPricePoints)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  price_key_.MergeFrom(from.price_key_);
  currencies_.MergeFrom(from.currencies_);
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

void CMsgGCToClientCurrencyPricePoints::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToClientCurrencyPricePoints)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToClientCurrencyPricePoints_Currency::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToClientCurrencyPricePoints.Currency)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  currency_price_.Clear();
  currency_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToClientCurrencyPricePoints_Currency::MergeFrom(const CMsgGCToClientCurrencyPricePoints_Currency& from) {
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

void CMsgGCToClientCurrencyPricePoints_Currency::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToClientCurrencyPricePoints.Currency)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToClientStoreTransactionCompleted::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToClientStoreTransactionCompleted)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  item_ids_.Clear();
  txn_id_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToClientStoreTransactionCompleted::MergeFrom(const CMsgGCToClientStoreTransactionCompleted& from) {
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

void CMsgGCToClientStoreTransactionCompleted::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToClientStoreTransactionCompleted)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCAddSubscriptionTime::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCAddSubscriptionTime)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  matching_subscription_def_indexes_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&additional_seconds_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(additional_seconds_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToGCAddSubscriptionTime::MergeFrom(const CMsgGCToGCAddSubscriptionTime& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCAddSubscriptionTime)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  matching_subscription_def_indexes_.MergeFrom(from.matching_subscription_def_indexes_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      additional_seconds_ = from.additional_seconds_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToGCAddSubscriptionTime::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCAddSubscriptionTime)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCAddSubscriptionTime* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCAddSubscriptionTime>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCAddSubscriptionTime)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCAddSubscriptionTime)
    MergeFrom(*source);
  }
}

void CMsgGCToGCAddSubscriptionTime::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCAddSubscriptionTime)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCBroadcastConsoleCommand::Clear() {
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

inline void CMsgGCToGCBroadcastConsoleCommand::MergeFrom(const CMsgGCToGCBroadcastConsoleCommand& from) {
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

void CMsgGCToGCBroadcastConsoleCommand::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCBroadcastConsoleCommand)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCBroadcastMessageFromSub::Clear() {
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

inline void CMsgGCToGCBroadcastMessageFromSub::MergeFrom(const CMsgGCToGCBroadcastMessageFromSub& from) {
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

void CMsgGCToGCBroadcastMessageFromSub::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCBroadcastMessageFromSub)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCCanUseDropRateBonus::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCCanUseDropRateBonus)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&allow_equal_rate_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(allow_equal_rate_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToGCCanUseDropRateBonus::MergeFrom(const CMsgGCToGCCanUseDropRateBonus& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCCanUseDropRateBonus)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      drop_rate_bonus_ = from.drop_rate_bonus_;
    }
    if (cached_has_bits & 0x00000004u) {
      booster_type_ = from.booster_type_;
    }
    if (cached_has_bits & 0x00000008u) {
      exclusive_item_def_ = from.exclusive_item_def_;
    }
    if (cached_has_bits & 0x00000010u) {
      allow_equal_rate_ = from.allow_equal_rate_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToGCCanUseDropRateBonus::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCCanUseDropRateBonus)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCCanUseDropRateBonus* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCCanUseDropRateBonus>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCCanUseDropRateBonus)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCCanUseDropRateBonus)
    MergeFrom(*source);
  }
}

void CMsgGCToGCCanUseDropRateBonus::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCCanUseDropRateBonus)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCCheckAccountTradeStatus::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCCheckAccountTradeStatus)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&initiator_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(initiator_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToGCCheckAccountTradeStatus::MergeFrom(const CMsgGCToGCCheckAccountTradeStatus& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCCheckAccountTradeStatus)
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
      initiator_ = from.initiator_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToGCCheckAccountTradeStatus::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCCheckAccountTradeStatus)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCCheckAccountTradeStatus* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCCheckAccountTradeStatus>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCCheckAccountTradeStatus)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCCheckAccountTradeStatus)
    MergeFrom(*source);
  }
}

void CMsgGCToGCCheckAccountTradeStatus::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCCheckAccountTradeStatus)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCCheckAccountTradeStatusResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCCheckAccountTradeStatusResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&can_trade_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&error_code_) -
        reinterpret_cast<char*>(&can_trade_)) + sizeof(error_code_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToGCCheckAccountTradeStatusResponse::MergeFrom(const CMsgGCToGCCheckAccountTradeStatusResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCCheckAccountTradeStatusResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      can_trade_ = from.can_trade_;
    }
    if (cached_has_bits & 0x00000002u) {
      error_code_ = from.error_code_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToGCCheckAccountTradeStatusResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToGCCheckAccountTradeStatusResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToGCCheckAccountTradeStatusResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToGCCheckAccountTradeStatusResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToGCCheckAccountTradeStatusResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToGCCheckAccountTradeStatusResponse)
    MergeFrom(*source);
  }
}

void CMsgGCToGCCheckAccountTradeStatusResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCCheckAccountTradeStatusResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCClientServerVersionsUpdated::Clear() {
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

inline void CMsgGCToGCClientServerVersionsUpdated::MergeFrom(const CMsgGCToGCClientServerVersionsUpdated& from) {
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

void CMsgGCToGCClientServerVersionsUpdated::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCClientServerVersionsUpdated)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCConsoleOutput::Clear() {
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

inline void CMsgGCToGCConsoleOutput::MergeFrom(const CMsgGCToGCConsoleOutput& from) {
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

void CMsgGCToGCConsoleOutput::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCConsoleOutput)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCConsoleOutput_OutputLine::Clear() {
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

inline void CMsgGCToGCConsoleOutput_OutputLine::MergeFrom(const CMsgGCToGCConsoleOutput_OutputLine& from) {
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

void CMsgGCToGCConsoleOutput_OutputLine::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCConsoleOutput.OutputLine)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCFlushSteamInventoryCache::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCFlushSteamInventoryCache)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  keys_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToGCFlushSteamInventoryCache::MergeFrom(const CMsgGCToGCFlushSteamInventoryCache& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCFlushSteamInventoryCache)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  keys_.MergeFrom(from.keys_);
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

void CMsgGCToGCFlushSteamInventoryCache::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCFlushSteamInventoryCache)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCFlushSteamInventoryCache_Key::Clear() {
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

inline void CMsgGCToGCFlushSteamInventoryCache_Key::MergeFrom(const CMsgGCToGCFlushSteamInventoryCache_Key& from) {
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

void CMsgGCToGCFlushSteamInventoryCache_Key::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCFlushSteamInventoryCache.Key)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CMsgGCToGCGetInfuxIntervalStats::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToGCGetInfuxIntervalStats)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgGCToGCGetInfuxIntervalStats::MergeFrom(const CMsgGCToGCGetInfuxIntervalStats& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToGCGetInfuxIntervalStats)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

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

void CMsgGCToGCGetInfuxIntervalStats::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToGCGetInfuxIntervalStats)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
