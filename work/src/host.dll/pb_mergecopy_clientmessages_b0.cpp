// src: RTTI (protoc 3.5.1 clientmessages.proto MergeFrom/CopyFrom batch 0)
#include "../../protos/tier0_new.h"
#include "../../protos/gen/clientmessages.pb.h"
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/reflection_ops.h>

inline void CClientMsg_ClientUIEvent::Clear() {
// @@protoc_insertion_point(message_clear_start:CClientMsg_ClientUIEvent)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!data1_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*data1_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!data2_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*data2_.UnsafeRawStringPointer())->clear();
    }
  }
  if (cached_has_bits & 28u) {
    ::memset(&event_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&client_ehandle_) -
        reinterpret_cast<char*>(&event_)) + sizeof(client_ehandle_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CClientMsg_ClientUIEvent::MergeFrom(const CClientMsg_ClientUIEvent& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CClientMsg_ClientUIEvent)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_data1();
      data1_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.data1_);
    }
    if (cached_has_bits & 0x00000002u) {
      set_has_data2();
      data2_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.data2_);
    }
    if (cached_has_bits & 0x00000004u) {
      event_ = from.event_;
    }
    if (cached_has_bits & 0x00000008u) {
      ent_ehandle_ = from.ent_ehandle_;
    }
    if (cached_has_bits & 0x00000010u) {
      client_ehandle_ = from.client_ehandle_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CClientMsg_ClientUIEvent::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CClientMsg_ClientUIEvent)
  GOOGLE_DCHECK_NE(&from, this);
  const CClientMsg_ClientUIEvent* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CClientMsg_ClientUIEvent>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CClientMsg_ClientUIEvent)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CClientMsg_ClientUIEvent)
    MergeFrom(*source);
  }
}

void CClientMsg_ClientUIEvent::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CClientMsg_ClientUIEvent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CClientMsg_CustomGameEvent::Clear() {
// @@protoc_insertion_point(message_clear_start:CClientMsg_CustomGameEvent)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!event_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*event_name_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!data_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*data_.UnsafeRawStringPointer())->clear();
    }
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CClientMsg_CustomGameEvent::MergeFrom(const CClientMsg_CustomGameEvent& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CClientMsg_CustomGameEvent)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_event_name();
      event_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.event_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      set_has_data();
      data_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.data_);
    }
  }
}

void CClientMsg_CustomGameEvent::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CClientMsg_CustomGameEvent)
  GOOGLE_DCHECK_NE(&from, this);
  const CClientMsg_CustomGameEvent* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CClientMsg_CustomGameEvent>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CClientMsg_CustomGameEvent)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CClientMsg_CustomGameEvent)
    MergeFrom(*source);
  }
}

void CClientMsg_CustomGameEvent::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CClientMsg_CustomGameEvent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CClientMsg_CustomGameEventBounce::Clear() {
// @@protoc_insertion_point(message_clear_start:CClientMsg_CustomGameEventBounce)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!event_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*event_name_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!data_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*data_.UnsafeRawStringPointer())->clear();
    }
  }
  player_index_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CClientMsg_CustomGameEventBounce::MergeFrom(const CClientMsg_CustomGameEventBounce& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CClientMsg_CustomGameEventBounce)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      set_has_event_name();
      event_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.event_name_);
    }
    if (cached_has_bits & 0x00000002u) {
      set_has_data();
      data_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.data_);
    }
    if (cached_has_bits & 0x00000004u) {
      player_index_ = from.player_index_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CClientMsg_CustomGameEventBounce::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CClientMsg_CustomGameEventBounce)
  GOOGLE_DCHECK_NE(&from, this);
  const CClientMsg_CustomGameEventBounce* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CClientMsg_CustomGameEventBounce>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CClientMsg_CustomGameEventBounce)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CClientMsg_CustomGameEventBounce)
    MergeFrom(*source);
  }
}

void CClientMsg_CustomGameEventBounce::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CClientMsg_CustomGameEventBounce)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CClientMsg_DevPaletteVisibilityChangedEvent::Clear() {
// @@protoc_insertion_point(message_clear_start:CClientMsg_DevPaletteVisibilityChangedEvent)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  visible_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CClientMsg_DevPaletteVisibilityChangedEvent::MergeFrom(const CClientMsg_DevPaletteVisibilityChangedEvent& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CClientMsg_DevPaletteVisibilityChangedEvent)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_visible()) {
    set_visible(from.visible());
  }
}

void CClientMsg_DevPaletteVisibilityChangedEvent::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CClientMsg_DevPaletteVisibilityChangedEvent)
  GOOGLE_DCHECK_NE(&from, this);
  const CClientMsg_DevPaletteVisibilityChangedEvent* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CClientMsg_DevPaletteVisibilityChangedEvent>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CClientMsg_DevPaletteVisibilityChangedEvent)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CClientMsg_DevPaletteVisibilityChangedEvent)
    MergeFrom(*source);
  }
}

void CClientMsg_DevPaletteVisibilityChangedEvent::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CClientMsg_DevPaletteVisibilityChangedEvent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CClientMsg_RotateAnchor::Clear() {
// @@protoc_insertion_point(message_clear_start:CClientMsg_RotateAnchor)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  angle_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CClientMsg_RotateAnchor::MergeFrom(const CClientMsg_RotateAnchor& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CClientMsg_RotateAnchor)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  if (from.has_angle()) {
    set_angle(from.angle());
  }
}

void CClientMsg_RotateAnchor::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CClientMsg_RotateAnchor)
  GOOGLE_DCHECK_NE(&from, this);
  const CClientMsg_RotateAnchor* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CClientMsg_RotateAnchor>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CClientMsg_RotateAnchor)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CClientMsg_RotateAnchor)
    MergeFrom(*source);
  }
}

void CClientMsg_RotateAnchor::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CClientMsg_RotateAnchor)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}

inline void CClientMsg_WorldUIControllerHasPanelChangedEvent::Clear() {
// @@protoc_insertion_point(message_clear_start:CClientMsg_WorldUIControllerHasPanelChangedEvent)
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 7u) {
    ::memset(&has_panel_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&literal_hand_type_) -
        reinterpret_cast<char*>(&has_panel_)) + sizeof(literal_hand_type_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CClientMsg_WorldUIControllerHasPanelChangedEvent::MergeFrom(const CClientMsg_WorldUIControllerHasPanelChangedEvent& from) {
// @@protoc_insertion_point(class_specific_merge_from_start:CClientMsg_WorldUIControllerHasPanelChangedEvent)
  GOOGLE_DCHECK_NE(&from, this);
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::google::protobuf::uint32 cached_has_bits = 0;
  (void) cached_has_bits;

  cached_has_bits = from._has_bits_[0];
  if (cached_has_bits & 7u) {
    if (cached_has_bits & 0x00000001u) {
      has_panel_ = from.has_panel_;
    }
    if (cached_has_bits & 0x00000002u) {
      client_ehandle_ = from.client_ehandle_;
    }
    if (cached_has_bits & 0x00000004u) {
      literal_hand_type_ = from.literal_hand_type_;
    }
    _has_bits_[0] |= cached_has_bits;
  }
}

void CClientMsg_WorldUIControllerHasPanelChangedEvent::MergeFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_merge_from_start:CClientMsg_WorldUIControllerHasPanelChangedEvent)
  GOOGLE_DCHECK_NE(&from, this);
  const CClientMsg_WorldUIControllerHasPanelChangedEvent* source =
      ::google::protobuf::internal::DynamicCastToGenerated<const CClientMsg_WorldUIControllerHasPanelChangedEvent>(
          &from);
  if (source == NULL) {
  // @@protoc_insertion_point(generalized_merge_from_cast_fail:CClientMsg_WorldUIControllerHasPanelChangedEvent)
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
  // @@protoc_insertion_point(generalized_merge_from_cast_success:CClientMsg_WorldUIControllerHasPanelChangedEvent)
    MergeFrom(*source);
  }
}

void CClientMsg_WorldUIControllerHasPanelChangedEvent::CopyFrom(const ::google::protobuf::Message& from) {
// @@protoc_insertion_point(generalized_copy_from_start:CClientMsg_WorldUIControllerHasPanelChangedEvent)
  if (&from == this) return;
  Clear();
  MergeFrom(from);
}
