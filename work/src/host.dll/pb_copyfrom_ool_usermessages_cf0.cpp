// src: RTTI (protoc 3.5.1 usermessages.proto CopyFrom with out-of-line typed MergeFrom)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/usermessages.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CEntityMessageDoSpark::Clear() {
// @@protoc_insertion_point(message_clear_start:CEntityMessageDoSpark)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(origin_ != NULL);
      origin_->Clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(entity_msg_ != NULL);
      entity_msg_->Clear();
    }
  }
  if (cached_has_bits & 252u) {
    ::memset(&entityindex_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&duration_) -
        reinterpret_cast<char*>(&entityindex_)) + sizeof(duration_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CEntityMessageDoSpark::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CEntityMessageDoSpark)
  GOOGLE_DCHECK_NE(&from, this);
  const CEntityMessageDoSpark* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CEntityMessageDoSpark>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CEntityMessageDoSpark)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CEntityMessageDoSpark)
    MergeFrom(*source);
  }
}

void CEntityMessageDoSpark::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CEntityMessageDoSpark)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CEntityMessageFixAngle::Clear() {
// @@protoc_insertion_point(message_clear_start:CEntityMessageFixAngle)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(angle_ != NULL);
      angle_->Clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(entity_msg_ != NULL);
      entity_msg_->Clear();
    }
  }
  relative_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CEntityMessageFixAngle::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CEntityMessageFixAngle)
  GOOGLE_DCHECK_NE(&from, this);
  const CEntityMessageFixAngle* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CEntityMessageFixAngle>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CEntityMessageFixAngle)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CEntityMessageFixAngle)
    MergeFrom(*source);
  }
}

void CEntityMessageFixAngle::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CEntityMessageFixAngle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CEntityMessagePlayJingle::Clear() {
// @@protoc_insertion_point(message_clear_start:CEntityMessagePlayJingle)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(entity_msg_ != NULL);
    entity_msg_->Clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CEntityMessagePlayJingle::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CEntityMessagePlayJingle)
  GOOGLE_DCHECK_NE(&from, this);
  const CEntityMessagePlayJingle* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CEntityMessagePlayJingle>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CEntityMessagePlayJingle)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CEntityMessagePlayJingle)
    MergeFrom(*source);
  }
}

void CEntityMessagePlayJingle::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CEntityMessagePlayJingle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CEntityMessagePropagateForce::Clear() {
// @@protoc_insertion_point(message_clear_start:CEntityMessagePropagateForce)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(impulse_ != NULL);
      impulse_->Clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(entity_msg_ != NULL);
      entity_msg_->Clear();
    }
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CEntityMessagePropagateForce::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CEntityMessagePropagateForce)
  GOOGLE_DCHECK_NE(&from, this);
  const CEntityMessagePropagateForce* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CEntityMessagePropagateForce>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CEntityMessagePropagateForce)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CEntityMessagePropagateForce)
    MergeFrom(*source);
  }
}

void CEntityMessagePropagateForce::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CEntityMessagePropagateForce)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CEntityMessageRemoveAllDecals::Clear() {
// @@protoc_insertion_point(message_clear_start:CEntityMessageRemoveAllDecals)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(entity_msg_ != NULL);
    entity_msg_->Clear();
  }
  remove_decals_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CEntityMessageRemoveAllDecals::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CEntityMessageRemoveAllDecals)
  GOOGLE_DCHECK_NE(&from, this);
  const CEntityMessageRemoveAllDecals* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CEntityMessageRemoveAllDecals>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CEntityMessageRemoveAllDecals)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CEntityMessageRemoveAllDecals)
    MergeFrom(*source);
  }
}

void CEntityMessageRemoveAllDecals::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CEntityMessageRemoveAllDecals)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CEntityMessageScreenOverlay::Clear() {
// @@protoc_insertion_point(message_clear_start:CEntityMessageScreenOverlay)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(entity_msg_ != NULL);
    entity_msg_->Clear();
  }
  start_effect_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CEntityMessageScreenOverlay::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CEntityMessageScreenOverlay)
  GOOGLE_DCHECK_NE(&from, this);
  const CEntityMessageScreenOverlay* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CEntityMessageScreenOverlay>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CEntityMessageScreenOverlay)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CEntityMessageScreenOverlay)
    MergeFrom(*source);
  }
}

void CEntityMessageScreenOverlay::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CEntityMessageScreenOverlay)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageAchievementEvent::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageAchievementEvent)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  achievement_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageAchievementEvent::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageAchievementEvent)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageAchievementEvent* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageAchievementEvent>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageAchievementEvent)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageAchievementEvent)
    MergeFrom(*source);
  }
}

void CUserMessageAchievementEvent::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageAchievementEvent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageAmmoDenied::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageAmmoDenied)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  ammo_id_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageAmmoDenied::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageAmmoDenied)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageAmmoDenied* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageAmmoDenied>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageAmmoDenied)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageAmmoDenied)
    MergeFrom(*source);
  }
}

void CUserMessageAmmoDenied::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageAmmoDenied)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageAnimStateGraphState::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageAnimStateGraphState)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!data_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*data_.UnsafeRawStringPointer())->clear();
  }
  entity_index_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageAnimStateGraphState::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageAnimStateGraphState)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageAnimStateGraphState* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageAnimStateGraphState>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageAnimStateGraphState)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageAnimStateGraphState)
    MergeFrom(*source);
  }
}

void CUserMessageAnimStateGraphState::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageAnimStateGraphState)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageAudioParameter::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageAudioParameter)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&parameter_type_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&int_value_) -
        reinterpret_cast<char*>(&parameter_type_)) + sizeof(int_value_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageAudioParameter::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageAudioParameter)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageAudioParameter* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageAudioParameter>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageAudioParameter)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageAudioParameter)
    MergeFrom(*source);
  }
}

void CUserMessageAudioParameter::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageAudioParameter)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageCameraTransition::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageCameraTransition)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(params_data_driven_ != NULL);
    params_data_driven_->Clear();
  }
  if (cached_has_bits & 6u) {
    ::memset(&camera_type_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&duration_) -
        reinterpret_cast<char*>(&camera_type_)) + sizeof(duration_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageCameraTransition::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageCameraTransition)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageCameraTransition* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageCameraTransition>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageCameraTransition)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageCameraTransition)
    MergeFrom(*source);
  }
}

void CUserMessageCameraTransition::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageCameraTransition)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageCameraTransition_Transition_DataDriven::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageCameraTransition.Transition_DataDriven)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!filename_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*filename_.UnsafeRawStringPointer())->clear();
  }
  attach_ent_index_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageCameraTransition_Transition_DataDriven::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageCameraTransition.Transition_DataDriven)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageCameraTransition_Transition_DataDriven* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageCameraTransition_Transition_DataDriven>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageCameraTransition.Transition_DataDriven)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageCameraTransition.Transition_DataDriven)
    MergeFrom(*source);
  }
}

void CUserMessageCameraTransition_Transition_DataDriven::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageCameraTransition.Transition_DataDriven)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageCloseCaption::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageCloseCaption)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&hash_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&ent_index_) -
        reinterpret_cast<char*>(&hash_)) + sizeof(ent_index_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageCloseCaption::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageCloseCaption)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageCloseCaption* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageCloseCaption>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageCloseCaption)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageCloseCaption)
    MergeFrom(*source);
  }
}

void CUserMessageCloseCaption::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageCloseCaption)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageCloseCaptionDirect::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageCloseCaptionDirect)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&hash_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&ent_index_) -
        reinterpret_cast<char*>(&hash_)) + sizeof(ent_index_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageCloseCaptionDirect::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageCloseCaptionDirect)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageCloseCaptionDirect* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageCloseCaptionDirect>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageCloseCaptionDirect)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageCloseCaptionDirect)
    MergeFrom(*source);
  }
}

void CUserMessageCloseCaptionDirect::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageCloseCaptionDirect)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageCloseCaptionPlaceholder::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageCloseCaptionPlaceholder)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!string_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*string_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&duration_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&ent_index_) -
        reinterpret_cast<char*>(&duration_)) + sizeof(ent_index_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageCloseCaptionPlaceholder::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageCloseCaptionPlaceholder)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageCloseCaptionPlaceholder* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageCloseCaptionPlaceholder>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageCloseCaptionPlaceholder)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageCloseCaptionPlaceholder)
    MergeFrom(*source);
  }
}

void CUserMessageCloseCaptionPlaceholder::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageCloseCaptionPlaceholder)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageColoredText::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageColoredText)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!text_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*text_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 62u) {
    ::memset(&color_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&context_team_id_) -
        reinterpret_cast<char*>(&color_)) + sizeof(context_team_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageColoredText::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageColoredText)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageColoredText* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageColoredText>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageColoredText)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageColoredText)
    MergeFrom(*source);
  }
}

void CUserMessageColoredText::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageColoredText)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageCreditsMsg::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageCreditsMsg)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    logo_length_ = 0;
    rolltype_ = -1;
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageCreditsMsg::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageCreditsMsg)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageCreditsMsg* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageCreditsMsg>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageCreditsMsg)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageCreditsMsg)
    MergeFrom(*source);
  }
}

void CUserMessageCreditsMsg::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageCreditsMsg)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageCrosshairAngle::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageCrosshairAngle)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(angcrosshair_ != NULL);
    angcrosshair_->Clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageCrosshairAngle::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageCrosshairAngle)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageCrosshairAngle* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageCrosshairAngle>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageCrosshairAngle)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageCrosshairAngle)
    MergeFrom(*source);
  }
}

void CUserMessageCrosshairAngle::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageCrosshairAngle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageCurrentTimescale::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageCurrentTimescale)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  current_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageCurrentTimescale::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageCurrentTimescale)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageCurrentTimescale* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageCurrentTimescale>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageCurrentTimescale)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageCurrentTimescale)
    MergeFrom(*source);
  }
}

void CUserMessageCurrentTimescale::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageCurrentTimescale)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageDesiredTimescale::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageDesiredTimescale)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&desired_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&blenddeltamultiplier_) -
        reinterpret_cast<char*>(&desired_)) + sizeof(blenddeltamultiplier_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageDesiredTimescale::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageDesiredTimescale)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageDesiredTimescale* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageDesiredTimescale>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageDesiredTimescale)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageDesiredTimescale)
    MergeFrom(*source);
  }
}

void CUserMessageDesiredTimescale::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageDesiredTimescale)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageFade::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageFade)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&duration_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&color_) -
        reinterpret_cast<char*>(&duration_)) + sizeof(color_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageFade::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageFade)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageFade* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageFade>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageFade)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageFade)
    MergeFrom(*source);
  }
}

void CUserMessageFade::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageFade)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageGameTitle::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageGameTitle)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageGameTitle::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageGameTitle)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageGameTitle* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageGameTitle>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageGameTitle)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageGameTitle)
    MergeFrom(*source);
  }
}

void CUserMessageGameTitle::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageGameTitle)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageHapticsManagerEffect::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageHapticsManagerEffect)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&hand_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&effect_scale_) -
        reinterpret_cast<char*>(&hand_id_)) + sizeof(effect_scale_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageHapticsManagerEffect::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageHapticsManagerEffect)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageHapticsManagerEffect* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageHapticsManagerEffect>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageHapticsManagerEffect)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageHapticsManagerEffect)
    MergeFrom(*source);
  }
}

void CUserMessageHapticsManagerEffect::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageHapticsManagerEffect)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageHapticsManagerPulse::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageHapticsManagerPulse)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 15u) {
    ::memset(&hand_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&effect_duration_) -
        reinterpret_cast<char*>(&hand_id_)) + sizeof(effect_duration_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageHapticsManagerPulse::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageHapticsManagerPulse)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageHapticsManagerPulse* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageHapticsManagerPulse>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageHapticsManagerPulse)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageHapticsManagerPulse)
    MergeFrom(*source);
  }
}

void CUserMessageHapticsManagerPulse::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageHapticsManagerPulse)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageHintText::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageHintText)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!message_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*message_.UnsafeRawStringPointer())->clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageHintText::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageHintText)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageHintText* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageHintText>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageHintText)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageHintText)
    MergeFrom(*source);
  }
}

void CUserMessageHintText::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageHintText)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageHudMsg::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageHudMsg)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!message_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*message_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 254u) {
    ::memset(&channel_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&fade_in_time_) -
        reinterpret_cast<char*>(&channel_)) + sizeof(fade_in_time_));
  }
  if (cached_has_bits & 1792u) {
    ::memset(&fade_out_time_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&fx_time_) -
        reinterpret_cast<char*>(&fade_out_time_)) + sizeof(fx_time_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageHudMsg::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageHudMsg)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageHudMsg* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageHudMsg>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageHudMsg)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageHudMsg)
    MergeFrom(*source);
  }
}

void CUserMessageHudMsg::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageHudMsg)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageHudText::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageHudText)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!message_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*message_.UnsafeRawStringPointer())->clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageHudText::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageHudText)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageHudText* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageHudText>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageHudText)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageHudText)
    MergeFrom(*source);
  }
}

void CUserMessageHudText::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageHudText)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageItemPickup::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageItemPickup)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!itemname_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*itemname_.UnsafeRawStringPointer())->clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageItemPickup::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageItemPickup)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageItemPickup* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageItemPickup>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageItemPickup)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageItemPickup)
    MergeFrom(*source);
  }
}

void CUserMessageItemPickup::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageItemPickup)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageKeyHintText::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageKeyHintText)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  messages_.Clear();
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageKeyHintText::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageKeyHintText)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageKeyHintText* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageKeyHintText>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageKeyHintText)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageKeyHintText)
    MergeFrom(*source);
  }
}

void CUserMessageKeyHintText::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageKeyHintText)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CUserMessageRequestState::Clear() {
// @@protoc_insertion_point(message_clear_start:CUserMessageRequestState)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageRequestState::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CUserMessageRequestState)
  GOOGLE_DCHECK_NE(&from, this);
  const CUserMessageRequestState* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CUserMessageRequestState>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CUserMessageRequestState)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CUserMessageRequestState)
    MergeFrom(*source);
  }
}

void CUserMessageRequestState::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CUserMessageRequestState)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
