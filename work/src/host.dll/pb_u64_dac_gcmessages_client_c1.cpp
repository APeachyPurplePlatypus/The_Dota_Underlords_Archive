// src: verbatim protoc 3.5.1 dac_gcmessages_client.pb.cc Clear/MergeFrom/CopyFrom (extern template RepeatedField<uint64>::MergeFrom)

#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>
#include <google/protobuf/wire_format.h>
#include "dac_gcmessages_client.pb.h"

namespace google { namespace protobuf {
extern template void RepeatedField< ::google::protobuf::uint64>::MergeFrom(const RepeatedField< ::google::protobuf::uint64>& other);
}}

void CMsgGCToClientEventInfo::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToClientEventInfo)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  currencies_.Clear();
  claims_.Clear();
  challenges_.Clear();
  virtual_items_.Clear();
  virtual_item_equips_.Clear();
  virtual_item_revokes_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(event_state_ != NULL);
    event_state_->Clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&merge_contents_) -
        reinterpret_cast<char*>(&account_id_)) + sizeof(merge_contents_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToClientEventInfo::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToClientEventInfo)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToClientEventInfo* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToClientEventInfo>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToClientEventInfo)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToClientEventInfo)
    MergeFrom(*source);
  }
}

void CMsgGCToClientEventInfo::MergeFrom(const CMsgGCToClientEventInfo& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToClientEventInfo)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  currencies_.MergeFrom(from.currencies_);
  claims_.MergeFrom(from.claims_);
  challenges_.MergeFrom(from.challenges_);
  virtual_items_.MergeFrom(from.virtual_items_);
  virtual_item_equips_.MergeFrom(from.virtual_item_equips_);
  virtual_item_revokes_.MergeFrom(from.virtual_item_revokes_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_event_state()->::CMsgGCToClientEventInfo_EventState::MergeFrom(from.event_state());
    }
    if (cached_has_bits & 0x00000002u) {
      account_id_ = from.account_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      event_id_ = from.event_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      merge_contents_ = from.merge_contents_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToClientEventInfo::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToClientEventInfo)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToClientEventInfo::CopyFrom(const CMsgGCToClientEventInfo& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToClientEventInfo)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEventRequestInfoSync::Clear() {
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

void CMsgClientToGCEventRequestInfoSync::MergeFrom(const CMsgClientToGCEventRequestInfoSync& from) {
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

void CMsgClientToGCEventRequestInfoSync::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventRequestInfoSync)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEventRequestInfoSync::CopyFrom(const CMsgClientToGCEventRequestInfoSync& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCEventRequestInfoSync)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEventRequestInfoSyncResponse::Clear() {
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

void CMsgClientToGCEventRequestInfoSyncResponse::MergeFrom(const CMsgClientToGCEventRequestInfoSyncResponse& from) {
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

void CMsgClientToGCEventRequestInfoSyncResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventRequestInfoSyncResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEventRequestInfoSyncResponse::CopyFrom(const CMsgClientToGCEventRequestInfoSyncResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCEventRequestInfoSyncResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToClientEventInfoSerialize::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToClientEventInfoSerialize)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(event_info_ != NULL);
    event_info_->Clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&time_stamp_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&account_id_) -
        reinterpret_cast<char*>(&time_stamp_)) + sizeof(account_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToClientEventInfoSerialize::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToClientEventInfoSerialize)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToClientEventInfoSerialize* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToClientEventInfoSerialize>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToClientEventInfoSerialize)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToClientEventInfoSerialize)
    MergeFrom(*source);
  }
}

void CMsgGCToClientEventInfoSerialize::MergeFrom(const CMsgGCToClientEventInfoSerialize& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToClientEventInfoSerialize)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_event_info()->::CMsgGCToClientEventInfo::MergeFrom(from.event_info());
    }
    if (cached_has_bits & 0x00000002u) {
      time_stamp_ = from.time_stamp_;
    }
    if (cached_has_bits & 0x00000004u) {
      version_ = from.version_;
    }
    if (cached_has_bits & 0x00000008u) {
      account_id_ = from.account_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgGCToClientEventInfoSerialize::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToClientEventInfoSerialize)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToClientEventInfoSerialize::CopyFrom(const CMsgGCToClientEventInfoSerialize& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToClientEventInfoSerialize)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEventClaim::Clear() {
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

void CMsgClientToGCEventClaim::MergeFrom(const CMsgClientToGCEventClaim& from) {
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

void CMsgClientToGCEventClaim::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventClaim)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEventClaim::CopyFrom(const CMsgClientToGCEventClaim& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCEventClaim)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgEventClaimRewards_Item::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgEventClaimRewards.Item)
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

void CMsgEventClaimRewards_Item::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgEventClaimRewards.Item)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgEventClaimRewards_Item* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgEventClaimRewards_Item>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgEventClaimRewards.Item)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgEventClaimRewards.Item)
    MergeFrom(*source);
  }
}

void CMsgEventClaimRewards_Item::MergeFrom(const CMsgEventClaimRewards_Item& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgEventClaimRewards.Item)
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

void CMsgEventClaimRewards_Item::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgEventClaimRewards.Item)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgEventClaimRewards_Item::CopyFrom(const CMsgEventClaimRewards_Item& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgEventClaimRewards.Item)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgEventClaimRewards_Achievement::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgEventClaimRewards.Achievement)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&achievement_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&progress_) -
        reinterpret_cast<char*>(&achievement_id_)) + sizeof(progress_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgEventClaimRewards_Achievement::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgEventClaimRewards.Achievement)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgEventClaimRewards_Achievement* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgEventClaimRewards_Achievement>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgEventClaimRewards.Achievement)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgEventClaimRewards.Achievement)
    MergeFrom(*source);
  }
}

void CMsgEventClaimRewards_Achievement::MergeFrom(const CMsgEventClaimRewards_Achievement& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgEventClaimRewards.Achievement)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      achievement_id_ = from.achievement_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      progress_ = from.progress_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgEventClaimRewards_Achievement::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgEventClaimRewards.Achievement)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgEventClaimRewards_Achievement::CopyFrom(const CMsgEventClaimRewards_Achievement& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgEventClaimRewards.Achievement)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgEventClaimRewards_Currency::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgEventClaimRewards.Currency)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&currency_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&grant_) -
        reinterpret_cast<char*>(&currency_id_)) + sizeof(grant_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgEventClaimRewards_Currency::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgEventClaimRewards.Currency)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgEventClaimRewards_Currency* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgEventClaimRewards_Currency>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgEventClaimRewards.Currency)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgEventClaimRewards.Currency)
    MergeFrom(*source);
  }
}

void CMsgEventClaimRewards_Currency::MergeFrom(const CMsgEventClaimRewards_Currency& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgEventClaimRewards.Currency)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      currency_id_ = from.currency_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      grant_ = from.grant_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgEventClaimRewards_Currency::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgEventClaimRewards.Currency)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgEventClaimRewards_Currency::CopyFrom(const CMsgEventClaimRewards_Currency& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgEventClaimRewards.Currency)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgEventClaimRewards_Challenge::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgEventClaimRewards.Challenge)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&challenge_slot_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&rolled_) -
        reinterpret_cast<char*>(&challenge_slot_)) + sizeof(rolled_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgEventClaimRewards_Challenge::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgEventClaimRewards.Challenge)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgEventClaimRewards_Challenge* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgEventClaimRewards_Challenge>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgEventClaimRewards.Challenge)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgEventClaimRewards.Challenge)
    MergeFrom(*source);
  }
}

void CMsgEventClaimRewards_Challenge::MergeFrom(const CMsgEventClaimRewards_Challenge& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgEventClaimRewards.Challenge)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      challenge_slot_ = from.challenge_slot_;
    }
    if (cached_has_bits & 0x00000002u) {
      progress_ = from.progress_;
    }
    if (cached_has_bits & 0x00000004u) {
      activated_ = from.activated_;
    }
    if (cached_has_bits & 0x00000008u) {
      rolled_ = from.rolled_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgEventClaimRewards_Challenge::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgEventClaimRewards.Challenge)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgEventClaimRewards_Challenge::CopyFrom(const CMsgEventClaimRewards_Challenge& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgEventClaimRewards.Challenge)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgEventClaimRewards::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgEventClaimRewards)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  items_.Clear();
  achievements_.Clear();
  currencies_.Clear();
  challenges_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgEventClaimRewards::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgEventClaimRewards)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgEventClaimRewards* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgEventClaimRewards>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgEventClaimRewards)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgEventClaimRewards)
    MergeFrom(*source);
  }
}

void CMsgEventClaimRewards::MergeFrom(const CMsgEventClaimRewards& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgEventClaimRewards)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  items_.MergeFrom(from.items_);
  achievements_.MergeFrom(from.achievements_);
  currencies_.MergeFrom(from.currencies_);
  challenges_.MergeFrom(from.challenges_);
}

void CMsgEventClaimRewards::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgEventClaimRewards)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgEventClaimRewards::CopyFrom(const CMsgEventClaimRewards& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgEventClaimRewards)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEventClaimResponse::Clear() {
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

void CMsgClientToGCEventClaimResponse::MergeFrom(const CMsgClientToGCEventClaimResponse& from) {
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

void CMsgClientToGCEventClaimResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventClaimResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEventClaimResponse::CopyFrom(const CMsgClientToGCEventClaimResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCEventClaimResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEquipLoadout::Clear() {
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

void CMsgClientToGCEquipLoadout::MergeFrom(const CMsgClientToGCEquipLoadout& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEquipLoadout)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  loadout_slot_.MergeFrom(from.loadout_slot_);
  item_id_.MergeFrom(from.item_id_);
  loadout_sub_slot_.MergeFrom(from.loadout_sub_slot_);
}

void CMsgClientToGCEquipLoadout::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEquipLoadout)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEquipLoadout::CopyFrom(const CMsgClientToGCEquipLoadout& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCEquipLoadout)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEquipLoadoutResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEquipLoadoutResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgClientToGCEquipLoadoutResponse::MergeFrom(const CMsgClientToGCEquipLoadoutResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEquipLoadoutResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCEquipLoadoutResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEquipLoadoutResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEquipLoadoutResponse::CopyFrom(const CMsgClientToGCEquipLoadoutResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCEquipLoadoutResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCSpectateUser::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCSpectateUser)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&spectate_account_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&region_mode_) -
        reinterpret_cast<char*>(&spectate_account_id_)) + sizeof(region_mode_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCSpectateUser::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCSpectateUser)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCSpectateUser* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCSpectateUser>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCSpectateUser)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCSpectateUser)
    MergeFrom(*source);
  }
}

void CMsgClientToGCSpectateUser::MergeFrom(const CMsgClientToGCSpectateUser& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCSpectateUser)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      spectate_account_id_ = from.spectate_account_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      region_mode_ = from.region_mode_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCSpectateUser::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCSpectateUser)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCSpectateUser::CopyFrom(const CMsgClientToGCSpectateUser& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCSpectateUser)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCSpectateUserResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCSpectateUserResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!sdr_key_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*sdr_key_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 30u) {
    ::memset(&server_steam_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&udp_connect_port_) -
        reinterpret_cast<char*>(&server_steam_id_)) + sizeof(udp_connect_port_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCSpectateUserResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCSpectateUserResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCSpectateUserResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCSpectateUserResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCSpectateUserResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCSpectateUserResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCSpectateUserResponse::MergeFrom(const CMsgClientToGCSpectateUserResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCSpectateUserResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_sdr_key();
      sdr_key_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.sdr_key_);
    }
    if (cached_has_bits & 0x00000002u) {
      server_steam_id_ = from.server_steam_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      result_ = from.result_;
    }
    if (cached_has_bits & 0x00000008u) {
      udp_connect_ip_ = from.udp_connect_ip_;
    }
    if (cached_has_bits & 0x00000010u) {
      udp_connect_port_ = from.udp_connect_port_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCSpectateUserResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCSpectateUserResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCSpectateUserResponse::CopyFrom(const CMsgClientToGCSpectateUserResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCSpectateUserResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRecordLocalBotMatch::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCRecordLocalBotMatch)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 255u) {
    ::memset(&time_stamp_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&platform_) -
        reinterpret_cast<char*>(&time_stamp_)) + sizeof(platform_));
  }
  if (cached_has_bits & 768u) {
    ::memset(&is_tutorial_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&game_mode_) -
        reinterpret_cast<char*>(&is_tutorial_)) + sizeof(game_mode_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCRecordLocalBotMatch::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCRecordLocalBotMatch)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCRecordLocalBotMatch* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCRecordLocalBotMatch>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCRecordLocalBotMatch)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCRecordLocalBotMatch)
    MergeFrom(*source);
  }
}

void CMsgClientToGCRecordLocalBotMatch::MergeFrom(const CMsgClientToGCRecordLocalBotMatch& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCRecordLocalBotMatch)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 255u) {
    if (cached_has_bits & 0x00000001u) {
      time_stamp_ = from.time_stamp_;
    }
    if (cached_has_bits & 0x00000002u) {
      version_ = from.version_;
    }
    if (cached_has_bits & 0x00000004u) {
      duration_s_ = from.duration_s_;
    }
    if (cached_has_bits & 0x00000008u) {
      final_place_ = from.final_place_;
    }
    if (cached_has_bits & 0x00000010u) {
      difficulty_ = from.difficulty_;
    }
    if (cached_has_bits & 0x00000020u) {
      rounds_ = from.rounds_;
    }
    if (cached_has_bits & 0x00000040u) {
      remaining_players_ = from.remaining_players_;
    }
    if (cached_has_bits & 0x00000080u) {
      platform_ = from.platform_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
  if (cached_has_bits & 768u) {
    if (cached_has_bits & 0x00000100u) {
      is_tutorial_ = from.is_tutorial_;
    }
    if (cached_has_bits & 0x00000200u) {
      game_mode_ = from.game_mode_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCRecordLocalBotMatch::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCRecordLocalBotMatch)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRecordLocalBotMatch::CopyFrom(const CMsgClientToGCRecordLocalBotMatch& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCRecordLocalBotMatch)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRerollChallenge::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCRerollChallenge)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&event_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&sequence_id_) -
        reinterpret_cast<char*>(&event_id_)) + sizeof(sequence_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCRerollChallenge::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCRerollChallenge)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCRerollChallenge* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCRerollChallenge>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCRerollChallenge)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCRerollChallenge)
    MergeFrom(*source);
  }
}

void CMsgClientToGCRerollChallenge::MergeFrom(const CMsgClientToGCRerollChallenge& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCRerollChallenge)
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
      slot_id_ = from.slot_id_;
    }
    if (cached_has_bits & 0x00000004u) {
      sequence_id_ = from.sequence_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCRerollChallenge::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCRerollChallenge)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRerollChallenge::CopyFrom(const CMsgClientToGCRerollChallenge& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCRerollChallenge)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRerollChallengeResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCRerollChallengeResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCRerollChallengeResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCRerollChallengeResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCRerollChallengeResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCRerollChallengeResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCRerollChallengeResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCRerollChallengeResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCRerollChallengeResponse::MergeFrom(const CMsgClientToGCRerollChallengeResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCRerollChallengeResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCRerollChallengeResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCRerollChallengeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRerollChallengeResponse::CopyFrom(const CMsgClientToGCRerollChallengeResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCRerollChallengeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCClaimChallengeReward::Clear() {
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

void CMsgClientToGCClaimChallengeReward::MergeFrom(const CMsgClientToGCClaimChallengeReward& from) {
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

void CMsgClientToGCClaimChallengeReward::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCClaimChallengeReward)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCClaimChallengeReward::CopyFrom(const CMsgClientToGCClaimChallengeReward& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCClaimChallengeReward)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCClaimChallengeRewardResponse::Clear() {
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

void CMsgClientToGCClaimChallengeRewardResponse::MergeFrom(const CMsgClientToGCClaimChallengeRewardResponse& from) {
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

void CMsgClientToGCClaimChallengeRewardResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCClaimChallengeRewardResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCClaimChallengeRewardResponse::CopyFrom(const CMsgClientToGCClaimChallengeRewardResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCClaimChallengeRewardResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCGetFriendCodes::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetFriendCodes)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgClientToGCGetFriendCodes::MergeFrom(const CMsgClientToGCGetFriendCodes& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCGetFriendCodes)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgClientToGCGetFriendCodes::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetFriendCodes)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCGetFriendCodes::CopyFrom(const CMsgClientToGCGetFriendCodes& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCGetFriendCodes)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCGetFriendCodesResponse_Code::Clear() {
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

void CMsgClientToGCGetFriendCodesResponse_Code::MergeFrom(const CMsgClientToGCGetFriendCodesResponse_Code& from) {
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

void CMsgClientToGCGetFriendCodesResponse_Code::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetFriendCodesResponse.Code)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCGetFriendCodesResponse_Code::CopyFrom(const CMsgClientToGCGetFriendCodesResponse_Code& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCGetFriendCodesResponse.Code)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCGetFriendCodesResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCGetFriendCodesResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  code_list_.Clear();
  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgClientToGCGetFriendCodesResponse::MergeFrom(const CMsgClientToGCGetFriendCodesResponse& from) {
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

void CMsgClientToGCGetFriendCodesResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCGetFriendCodesResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCGetFriendCodesResponse::CopyFrom(const CMsgClientToGCGetFriendCodesResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCGetFriendCodesResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateFriendCode::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCreateFriendCode)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgClientToGCCreateFriendCode::MergeFrom(const CMsgClientToGCCreateFriendCode& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCCreateFriendCode)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgClientToGCCreateFriendCode::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateFriendCode)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateFriendCode::CopyFrom(const CMsgClientToGCCreateFriendCode& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCCreateFriendCode)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateFriendCodeResponse::Clear() {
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

void CMsgClientToGCCreateFriendCodeResponse::MergeFrom(const CMsgClientToGCCreateFriendCodeResponse& from) {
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

void CMsgClientToGCCreateFriendCodeResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCreateFriendCodeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCreateFriendCodeResponse::CopyFrom(const CMsgClientToGCCreateFriendCodeResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCCreateFriendCodeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCheckFriendCode::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCheckFriendCode)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  friend_code_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgClientToGCCheckFriendCode::MergeFrom(const CMsgClientToGCCheckFriendCode& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCCheckFriendCode)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_friend_code()) {
    set_friend_code(from.friend_code());
  }
}

void CMsgClientToGCCheckFriendCode::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCheckFriendCode)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCheckFriendCode::CopyFrom(const CMsgClientToGCCheckFriendCode& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCCheckFriendCode)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCheckFriendCodeResponse::Clear() {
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

void CMsgClientToGCCheckFriendCodeResponse::MergeFrom(const CMsgClientToGCCheckFriendCodeResponse& from) {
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

void CMsgClientToGCCheckFriendCodeResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCheckFriendCodeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCheckFriendCodeResponse::CopyFrom(const CMsgClientToGCCheckFriendCodeResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCCheckFriendCodeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRedeemFriendCode::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCRedeemFriendCode)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&friend_code_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&target_account_id_) -
        reinterpret_cast<char*>(&friend_code_)) + sizeof(target_account_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCRedeemFriendCode::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCRedeemFriendCode)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCRedeemFriendCode* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCRedeemFriendCode>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCRedeemFriendCode)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCRedeemFriendCode)
    MergeFrom(*source);
  }
}

void CMsgClientToGCRedeemFriendCode::MergeFrom(const CMsgClientToGCRedeemFriendCode& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCRedeemFriendCode)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      friend_code_ = from.friend_code_;
    }
    if (cached_has_bits & 0x00000002u) {
      target_account_id_ = from.target_account_id_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCRedeemFriendCode::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCRedeemFriendCode)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRedeemFriendCode::CopyFrom(const CMsgClientToGCRedeemFriendCode& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCRedeemFriendCode)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRedeemFriendCodeResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCRedeemFriendCodeResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCRedeemFriendCodeResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCRedeemFriendCodeResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCRedeemFriendCodeResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCRedeemFriendCodeResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCRedeemFriendCodeResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCRedeemFriendCodeResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCRedeemFriendCodeResponse::MergeFrom(const CMsgClientToGCRedeemFriendCodeResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCRedeemFriendCodeResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCRedeemFriendCodeResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCRedeemFriendCodeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRedeemFriendCodeResponse::CopyFrom(const CMsgClientToGCRedeemFriendCodeResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCRedeemFriendCodeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRevokeFriendCode::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCRevokeFriendCode)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  friend_code_ = GOOGLE_ULONGLONG(0);
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCRevokeFriendCode::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCRevokeFriendCode)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCRevokeFriendCode* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCRevokeFriendCode>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCRevokeFriendCode)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCRevokeFriendCode)
    MergeFrom(*source);
  }
}

void CMsgClientToGCRevokeFriendCode::MergeFrom(const CMsgClientToGCRevokeFriendCode& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCRevokeFriendCode)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_friend_code()) {
    set_friend_code(from.friend_code());
  }
}

void CMsgClientToGCRevokeFriendCode::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCRevokeFriendCode)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRevokeFriendCode::CopyFrom(const CMsgClientToGCRevokeFriendCode& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCRevokeFriendCode)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRevokeFriendCodeResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCRevokeFriendCodeResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCRevokeFriendCodeResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCRevokeFriendCodeResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCRevokeFriendCodeResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCRevokeFriendCodeResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCRevokeFriendCodeResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCRevokeFriendCodeResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCRevokeFriendCodeResponse::MergeFrom(const CMsgClientToGCRevokeFriendCodeResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCRevokeFriendCodeResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCRevokeFriendCodeResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCRevokeFriendCodeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCRevokeFriendCodeResponse::CopyFrom(const CMsgClientToGCRevokeFriendCodeResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCRevokeFriendCodeResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCDevEventOperation::Clear() {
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

void CMsgClientToGCDevEventOperation::MergeFrom(const CMsgClientToGCDevEventOperation& from) {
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

void CMsgClientToGCDevEventOperation::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCDevEventOperation)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCDevEventOperation::CopyFrom(const CMsgClientToGCDevEventOperation& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCDevEventOperation)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCDevEventOperationResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCDevEventOperationResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgClientToGCDevEventOperationResponse::MergeFrom(const CMsgClientToGCDevEventOperationResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCDevEventOperationResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

}

void CMsgClientToGCDevEventOperationResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCDevEventOperationResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCDevEventOperationResponse::CopyFrom(const CMsgClientToGCDevEventOperationResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCDevEventOperationResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToClientUpdateConsoleCommands::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgGCToClientUpdateConsoleCommands)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  console_commands_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgGCToClientUpdateConsoleCommands::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgGCToClientUpdateConsoleCommands)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgGCToClientUpdateConsoleCommands* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgGCToClientUpdateConsoleCommands>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgGCToClientUpdateConsoleCommands)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgGCToClientUpdateConsoleCommands)
    MergeFrom(*source);
  }
}

void CMsgGCToClientUpdateConsoleCommands::MergeFrom(const CMsgGCToClientUpdateConsoleCommands& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgGCToClientUpdateConsoleCommands)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  console_commands_.MergeFrom(from.console_commands_);
}

void CMsgGCToClientUpdateConsoleCommands::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgGCToClientUpdateConsoleCommands)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgGCToClientUpdateConsoleCommands::CopyFrom(const CMsgGCToClientUpdateConsoleCommands& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgGCToClientUpdateConsoleCommands)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCPerformAutoActions::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCPerformAutoActions)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  update_challenge_slots_.Clear();
  update_claims_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    ::memset(&event_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&client_version_) -
        reinterpret_cast<char*>(&event_id_)) + sizeof(client_version_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCPerformAutoActions::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCPerformAutoActions)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCPerformAutoActions* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCPerformAutoActions>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCPerformAutoActions)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCPerformAutoActions)
    MergeFrom(*source);
  }
}

void CMsgClientToGCPerformAutoActions::MergeFrom(const CMsgClientToGCPerformAutoActions& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCPerformAutoActions)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  update_challenge_slots_.MergeFrom(from.update_challenge_slots_);
  update_claims_.MergeFrom(from.update_claims_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      event_id_ = from.event_id_;
    }
    if (cached_has_bits & 0x00000002u) {
      client_version_ = from.client_version_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCPerformAutoActions::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCPerformAutoActions)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCPerformAutoActions::CopyFrom(const CMsgClientToGCPerformAutoActions& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCPerformAutoActions)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCPerformAutoActionsResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCPerformAutoActionsResponse)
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

void CMsgClientToGCPerformAutoActionsResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCPerformAutoActionsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCPerformAutoActionsResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCPerformAutoActionsResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCPerformAutoActionsResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCPerformAutoActionsResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCPerformAutoActionsResponse::MergeFrom(const CMsgClientToGCPerformAutoActionsResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCPerformAutoActionsResponse)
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

void CMsgClientToGCPerformAutoActionsResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCPerformAutoActionsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCPerformAutoActionsResponse::CopyFrom(const CMsgClientToGCPerformAutoActionsResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCPerformAutoActionsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCanPurchaseItem::Clear() {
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

void CMsgClientToGCCanPurchaseItem::MergeFrom(const CMsgClientToGCCanPurchaseItem& from) {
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

void CMsgClientToGCCanPurchaseItem::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCanPurchaseItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCanPurchaseItem::CopyFrom(const CMsgClientToGCCanPurchaseItem& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCCanPurchaseItem)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCanPurchaseItemResponse_Reservation::Clear() {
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

void CMsgClientToGCCanPurchaseItemResponse_Reservation::MergeFrom(const CMsgClientToGCCanPurchaseItemResponse_Reservation& from) {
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

void CMsgClientToGCCanPurchaseItemResponse_Reservation::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCanPurchaseItemResponse.Reservation)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCanPurchaseItemResponse_Reservation::CopyFrom(const CMsgClientToGCCanPurchaseItemResponse_Reservation& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCCanPurchaseItemResponse.Reservation)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCanPurchaseItemResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCCanPurchaseItemResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  reservations_.Clear();
  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgClientToGCCanPurchaseItemResponse::MergeFrom(const CMsgClientToGCCanPurchaseItemResponse& from) {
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

void CMsgClientToGCCanPurchaseItemResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCCanPurchaseItemResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCCanPurchaseItemResponse::CopyFrom(const CMsgClientToGCCanPurchaseItemResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCCanPurchaseItemResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_iOS::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCHandleItemPurchase.StoreInfo_iOS)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!receipt_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*receipt_.UnsafeRawStringPointer())->clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_iOS::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCHandleItemPurchase.StoreInfo_iOS)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCHandleItemPurchase_StoreInfo_iOS* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCHandleItemPurchase_StoreInfo_iOS>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCHandleItemPurchase.StoreInfo_iOS)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCHandleItemPurchase.StoreInfo_iOS)
    MergeFrom(*source);
  }
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_iOS::MergeFrom(const CMsgClientToGCHandleItemPurchase_StoreInfo_iOS& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCHandleItemPurchase.StoreInfo_iOS)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_receipt()) {
    set_has_receipt();
    receipt_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.receipt_);
  }
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_iOS::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCHandleItemPurchase.StoreInfo_iOS)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_iOS::CopyFrom(const CMsgClientToGCHandleItemPurchase_StoreInfo_iOS& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCHandleItemPurchase.StoreInfo_iOS)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_GooglePlay::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCHandleItemPurchase.StoreInfo_GooglePlay)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!token_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*token_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!store_sku_id_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*store_sku_id_.UnsafeRawStringPointer())->clear();
    }
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_GooglePlay::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCHandleItemPurchase.StoreInfo_GooglePlay)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCHandleItemPurchase_StoreInfo_GooglePlay* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCHandleItemPurchase_StoreInfo_GooglePlay>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCHandleItemPurchase.StoreInfo_GooglePlay)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCHandleItemPurchase.StoreInfo_GooglePlay)
    MergeFrom(*source);
  }
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_GooglePlay::MergeFrom(const CMsgClientToGCHandleItemPurchase_StoreInfo_GooglePlay& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCHandleItemPurchase.StoreInfo_GooglePlay)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_token();
      token_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.token_);
    }
    if (cached_has_bits & 0x00000002u) {
      set_has_store_sku_id();
      store_sku_id_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.store_sku_id_);
    }
  }
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_GooglePlay::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCHandleItemPurchase.StoreInfo_GooglePlay)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_GooglePlay::CopyFrom(const CMsgClientToGCHandleItemPurchase_StoreInfo_GooglePlay& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCHandleItemPurchase.StoreInfo_GooglePlay)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_Test::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCHandleItemPurchase.StoreInfo_Test)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!token_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*token_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 6u) {
    ::memset(&def_index_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&quantity_) -
        reinterpret_cast<char*>(&def_index_)) + sizeof(quantity_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_Test::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCHandleItemPurchase.StoreInfo_Test)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCHandleItemPurchase_StoreInfo_Test* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCHandleItemPurchase_StoreInfo_Test>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCHandleItemPurchase.StoreInfo_Test)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCHandleItemPurchase.StoreInfo_Test)
    MergeFrom(*source);
  }
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_Test::MergeFrom(const CMsgClientToGCHandleItemPurchase_StoreInfo_Test& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCHandleItemPurchase.StoreInfo_Test)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_token();
      token_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.token_);
    }
    if (cached_has_bits & 0x00000002u) {
      def_index_ = from.def_index_;
    }
    if (cached_has_bits & 0x00000004u) {
      quantity_ = from.quantity_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_Test::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCHandleItemPurchase.StoreInfo_Test)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCHandleItemPurchase_StoreInfo_Test::CopyFrom(const CMsgClientToGCHandleItemPurchase_StoreInfo_Test& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCHandleItemPurchase.StoreInfo_Test)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCHandleItemPurchase::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCHandleItemPurchase)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  store_info_test_.Clear();
  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(store_info_ios_ != NULL);
      store_info_ios_->Clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(store_info_google_play_ != NULL);
      store_info_google_play_->Clear();
    }
  }
  if (cached_has_bits & 60u) {
    ::memset(&store_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&platform_) -
        reinterpret_cast<char*>(&store_id_)) + sizeof(platform_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCHandleItemPurchase::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCHandleItemPurchase)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCHandleItemPurchase* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCHandleItemPurchase>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCHandleItemPurchase)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCHandleItemPurchase)
    MergeFrom(*source);
  }
}

void CMsgClientToGCHandleItemPurchase::MergeFrom(const CMsgClientToGCHandleItemPurchase& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCHandleItemPurchase)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  store_info_test_.MergeFrom(from.store_info_test_);
  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 63u) {
    if (cached_has_bits & 0x00000001u) {
      mutable_store_info_ios()->::CMsgClientToGCHandleItemPurchase_StoreInfo_iOS::MergeFrom(from.store_info_ios());
    }
    if (cached_has_bits & 0x00000002u) {
      mutable_store_info_google_play()->::CMsgClientToGCHandleItemPurchase_StoreInfo_GooglePlay::MergeFrom(from.store_info_google_play());
    }
    if (cached_has_bits & 0x00000004u) {
      store_id_ = from.store_id_;
    }
    if (cached_has_bits & 0x00000008u) {
      client_version_ = from.client_version_;
    }
    if (cached_has_bits & 0x00000010u) {
      device_id_ = from.device_id_;
    }
    if (cached_has_bits & 0x00000020u) {
      platform_ = from.platform_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCHandleItemPurchase::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCHandleItemPurchase)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCHandleItemPurchase::CopyFrom(const CMsgClientToGCHandleItemPurchase& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCHandleItemPurchase)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCHandleItemPurchaseResponse.PurchaseResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!store_sku_id_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*store_sku_id_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!token_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*token_.UnsafeRawStringPointer())->clear();
    }
  }
  if (cached_has_bits & 12u) {
    ::memset(&result_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&purchase_item_result_) -
        reinterpret_cast<char*>(&result_)) + sizeof(purchase_item_result_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCHandleItemPurchaseResponse.PurchaseResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCHandleItemPurchaseResponse.PurchaseResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCHandleItemPurchaseResponse.PurchaseResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse::MergeFrom(const CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCHandleItemPurchaseResponse.PurchaseResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 15u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_store_sku_id();
      store_sku_id_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.store_sku_id_);
    }
    if (cached_has_bits & 0x00000002u) {
      set_has_token();
      token_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.token_);
    }
    if (cached_has_bits & 0x00000004u) {
      result_ = from.result_;
    }
    if (cached_has_bits & 0x00000008u) {
      purchase_item_result_ = from.purchase_item_result_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCHandleItemPurchaseResponse.PurchaseResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse::CopyFrom(const CMsgClientToGCHandleItemPurchaseResponse_PurchaseResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCHandleItemPurchaseResponse.PurchaseResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCHandleItemPurchaseResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCHandleItemPurchaseResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  purchase_responses_.Clear();
  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

void CMsgClientToGCHandleItemPurchaseResponse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CMsgClientToGCHandleItemPurchaseResponse)
  GOOGLE_DCHECK_NE(&from, this);
  const CMsgClientToGCHandleItemPurchaseResponse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CMsgClientToGCHandleItemPurchaseResponse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CMsgClientToGCHandleItemPurchaseResponse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CMsgClientToGCHandleItemPurchaseResponse)
    MergeFrom(*source);
  }
}

void CMsgClientToGCHandleItemPurchaseResponse::MergeFrom(const CMsgClientToGCHandleItemPurchaseResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCHandleItemPurchaseResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  purchase_responses_.MergeFrom(from.purchase_responses_);
  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCHandleItemPurchaseResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCHandleItemPurchaseResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCHandleItemPurchaseResponse::CopyFrom(const CMsgClientToGCHandleItemPurchaseResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCHandleItemPurchaseResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEventEquipVirtualItems_Equip::Clear() {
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

void CMsgClientToGCEventEquipVirtualItems_Equip::MergeFrom(const CMsgClientToGCEventEquipVirtualItems_Equip& from) {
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

void CMsgClientToGCEventEquipVirtualItems_Equip::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventEquipVirtualItems.Equip)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEventEquipVirtualItems_Equip::CopyFrom(const CMsgClientToGCEventEquipVirtualItems_Equip& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCEventEquipVirtualItems.Equip)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEventEquipVirtualItems::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventEquipVirtualItems)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  equip_list_.Clear();
  event_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgClientToGCEventEquipVirtualItems::MergeFrom(const CMsgClientToGCEventEquipVirtualItems& from) {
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

void CMsgClientToGCEventEquipVirtualItems::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventEquipVirtualItems)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEventEquipVirtualItems::CopyFrom(const CMsgClientToGCEventEquipVirtualItems& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCEventEquipVirtualItems)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEventEquipVirtualItemsResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCEventEquipVirtualItemsResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgClientToGCEventEquipVirtualItemsResponse::MergeFrom(const CMsgClientToGCEventEquipVirtualItemsResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCEventEquipVirtualItemsResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCEventEquipVirtualItemsResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCEventEquipVirtualItemsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCEventEquipVirtualItemsResponse::CopyFrom(const CMsgClientToGCEventEquipVirtualItemsResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCEventEquipVirtualItemsResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCClearPurchaseReserve::Clear() {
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

void CMsgClientToGCClearPurchaseReserve::MergeFrom(const CMsgClientToGCClearPurchaseReserve& from) {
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

void CMsgClientToGCClearPurchaseReserve::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCClearPurchaseReserve)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCClearPurchaseReserve::CopyFrom(const CMsgClientToGCClearPurchaseReserve& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCClearPurchaseReserve)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCClearPurchaseReserveResponse::Clear() {
// @@protoc_insertion_point(message_clear_start:CMsgClientToGCClearPurchaseReserveResponse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  result_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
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

void CMsgClientToGCClearPurchaseReserveResponse::MergeFrom(const CMsgClientToGCClearPurchaseReserveResponse& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CMsgClientToGCClearPurchaseReserveResponse)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_result()) {
    set_result(from.result());
  }
}

void CMsgClientToGCClearPurchaseReserveResponse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CMsgClientToGCClearPurchaseReserveResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

void CMsgClientToGCClearPurchaseReserveResponse::CopyFrom(const CMsgClientToGCClearPurchaseReserveResponse& from) {
// @@protoc_insertion_point(class_specific_copy_from_start:CMsgClientToGCClearPurchaseReserveResponse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
